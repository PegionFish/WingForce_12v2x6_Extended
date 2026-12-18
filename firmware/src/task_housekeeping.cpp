#include "tasks.h"
#include "board.h"
#include "config.h"
#include "housekeeping.h"
#include "app_state.h"
#include "sensors.h"
#include "ota_verify.h"

#include <Arduino.h>
#include <cstdio>
#include <cstring>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

struct ConfigSaveRequest {
  AppConfig cfg;
  uint16_t flags;
  SemaphoreHandle_t done;
  bool ok;
  char err[64];
  bool in_use;
  bool completed;
  bool abandoned;
};

static const size_t kRequestPoolSize = 4;
static const UBaseType_t kRequestQueueLen = 4;

static ConfigSaveRequest s_pool[kRequestPoolSize];
static SemaphoreHandle_t s_pool_mux = nullptr;
static QueueHandle_t s_req_queue = nullptr;
static bool s_started = false;

static void set_err_buf(char *err, size_t errlen, const char *msg) {
  if (!err || errlen == 0) return;
  if (msg && msg[0]) snprintf(err, errlen, "%s", msg);
  else err[0] = '\0';
}

static ConfigSaveRequest *pool_alloc(const AppConfig &cfg, uint16_t flags) {
  ConfigSaveRequest *found = nullptr;
  xSemaphoreTake(s_pool_mux, portMAX_DELAY);
  for (size_t i = 0; i < kRequestPoolSize; ++i) {
    if (!s_pool[i].in_use) {
      found = &s_pool[i];
      found->in_use = true;
      found->completed = false;
      found->abandoned = false;
      found->ok = false;
      found->err[0] = '\0';
      found->cfg = cfg;
      found->flags = flags;
      found->done = nullptr;
      break;
    }
  }
  xSemaphoreGive(s_pool_mux);
  return found;
}

static void finish_request(ConfigSaveRequest *req, bool ok, const char *err) {
  xSemaphoreTake(s_pool_mux, portMAX_DELAY);
  req->ok = ok;
  if (err && err[0]) snprintf(req->err, sizeof(req->err), "%s", err);
  else req->err[0] = '\0';
  req->completed = true;
  if (req->abandoned) {
    req->in_use = false;
  } else if (req->done) {
    xSemaphoreGive(req->done);
  }
  xSemaphoreGive(s_pool_mux);
}

static void process_request(ConfigSaveRequest *req) {
  bool ok = true;
  char err[64];
  err[0] = '\0';
  if (req->flags & CFG_SAVE_LEGACY) {
    if (!config_persist_legacy(req->cfg, err, sizeof(err))) ok = false;
  }
  if (ok && (req->flags & CFG_SAVE_EXT)) {
    if (!config_persist_ext(req->cfg, err, sizeof(err))) ok = false;
  }
  if (ok) {
    config_commit_ram(req->cfg);
    if (req->flags & CFG_NOTIFY_SENSOR) sensor_cmd_send(SCMD_CONFIG_CHANGED);
    event_log_push(EVT_CONFIG_CHANGED, req->flags, 0.0f, (uint32_t)app_uptime_ms());
  } else if (err[0] == '\0') {
    snprintf(err, sizeof(err), "config save failed");
  }
  finish_request(req, ok, err);
}

static void housekeeping_periodic() {
  if (reboot_due()) {
    Serial.flush();
    ESP.restart();
  }

  if (sensors_stress_take_passed()) {
    AppConfig c = config_snapshot();
    if (!c.i2c400_verified) {
      c.i2c400_verified = true;
      char err[64];
      err[0] = '\0';
      if (config_persist_ext(c, err, sizeof(err))) {
        config_commit_ram(c);
        sensor_cmd_send(SCMD_CONFIG_CHANGED);
        event_log_push(EVT_CONFIG_CHANGED, CFG_SAVE_EXT, 0.0f, (uint32_t)app_uptime_ms());
      }
    }
  }

  ota_verify_tick();
}

static void housekeeping_task_entry(void *arg) {
  (void)arg;
  for (;;) {
    ConfigSaveRequest *req = nullptr;
    if (xQueueReceive(s_req_queue, &req, pdMS_TO_TICKS(100)) == pdTRUE) {
      if (req) process_request(req);
    }
    housekeeping_periodic();
  }
}

bool housekeeping_request_config_save(const AppConfig &cfg, uint16_t flags, uint32_t timeout_ms,
                                      char *err, size_t errlen) {
  set_err_buf(err, errlen, nullptr);
  if (!s_started || !s_req_queue || !s_pool_mux) {
    set_err_buf(err, errlen, "housekeeping not started");
    return false;
  }
  SemaphoreHandle_t sem = xSemaphoreCreateBinary();
  if (!sem) {
    set_err_buf(err, errlen, "semaphore alloc failed");
    return false;
  }
  ConfigSaveRequest *req = pool_alloc(cfg, flags);
  if (!req) {
    vSemaphoreDelete(sem);
    set_err_buf(err, errlen, "housekeeping busy");
    return false;
  }
  req->done = sem;
  if (xQueueSend(s_req_queue, &req, pdMS_TO_TICKS(10)) != pdTRUE) {
    xSemaphoreTake(s_pool_mux, portMAX_DELAY);
    req->in_use = false;
    xSemaphoreGive(s_pool_mux);
    vSemaphoreDelete(sem);
    set_err_buf(err, errlen, "housekeeping queue full");
    return false;
  }

  uint32_t wait_ms = (timeout_ms == 0) ? 100u : timeout_ms;
  BaseType_t taken = xSemaphoreTake(sem, pdMS_TO_TICKS(wait_ms));
  if (taken == pdTRUE) {
    xSemaphoreTake(s_pool_mux, portMAX_DELAY);
    bool ok = req->ok;
    set_err_buf(err, errlen, req->err);
    req->in_use = false;
    xSemaphoreGive(s_pool_mux);
    vSemaphoreDelete(sem);
    return ok;
  }

  xSemaphoreTake(s_pool_mux, portMAX_DELAY);
  if (req->completed) {
    bool ok = req->ok;
    set_err_buf(err, errlen, req->err);
    req->in_use = false;
    xSemaphoreGive(s_pool_mux);
    vSemaphoreDelete(sem);
    return ok;
  }
  req->abandoned = true;
  xSemaphoreGive(s_pool_mux);
  vSemaphoreDelete(sem);
  set_err_buf(err, errlen, "config save timeout");
  return false;
}

void task_housekeeping_start() {
  if (s_started) return;
  s_req_queue = xQueueCreate(kRequestQueueLen, sizeof(ConfigSaveRequest *));
  s_pool_mux = xSemaphoreCreateMutex();
  memset(s_pool, 0, sizeof(s_pool));
  if (!s_req_queue || !s_pool_mux) return;
  s_started = true;
  if (xTaskCreatePinnedToCore(housekeeping_task_entry, "housekeeping", 6144, nullptr, 3, nullptr, 0) != pdPASS) {
    s_started = false;
    vQueueDelete(s_req_queue);
    s_req_queue = nullptr;
    vSemaphoreDelete(s_pool_mux);
    s_pool_mux = nullptr;
  }
}
