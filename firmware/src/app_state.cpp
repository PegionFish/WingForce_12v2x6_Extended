#include "app_state.h"

#include <cstring>
#include <cmath>
#include <esp_timer.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

static const ProfileSpec kProfiles[PROFILE_COUNT] = {
    {PROFILE_COMPAT, "compat", 3, 5, 7, 64, 1, 812500, 813, false},
    {PROFILE_BALANCED, "balanced", 1, 2, 7, 4, 100, 7970, 8, false},
    {PROFILE_PERFORMANCE, "performance", 0, 2, 7, 1, 200, 1990, 2, true},
    {PROFILE_EXPERIMENTAL, "experimental", 0, 1, 7, 1, 400, 1220, 1, true},
};

static portMUX_TYPE s_state_mux = portMUX_INITIALIZER_UNLOCKED;
static SensorSnapshot s_snapshot;
static QueueHandle_t s_cmd_queue = nullptr;

static const size_t kEventLogSize = 32;
static AppEvent s_events[kEventLogSize];
static uint32_t s_event_next_seq = 1;
static uint32_t s_event_count = 0;
static uint32_t s_event_dropped = 0;

static int64_t s_reboot_at_us = 0;

void app_state_init() {
  memset(&s_snapshot, 0, sizeof(s_snapshot));
  s_cmd_queue = xQueueCreate(8, sizeof(SensorCommand));
  s_event_next_seq = 1;
  s_event_count = 0;
  s_event_dropped = 0;
  s_reboot_at_us = 0;
}

int64_t app_uptime_ms() { return esp_timer_get_time() / 1000; }

const ProfileSpec *profile_spec(uint8_t id) {
  if (id >= PROFILE_COUNT) id = PROFILE_BALANCED;
  return &kProfiles[id];
}

const char *profile_name(uint8_t id) { return profile_spec(id)->name; }

int profile_from_name(const char *name) {
  if (!name) return -1;
  for (uint8_t i = 0; i < PROFILE_COUNT; ++i) {
    if (!strcmp(name, kProfiles[i].name)) return (int)i;
  }
  return -1;
}

void snapshot_publish(const SensorSnapshot &s) {
  portENTER_CRITICAL(&s_state_mux);
  s_snapshot = s;
  portEXIT_CRITICAL(&s_state_mux);
}

SensorSnapshot snapshot_read() {
  SensorSnapshot out;
  portENTER_CRITICAL(&s_state_mux);
  out = s_snapshot;
  portEXIT_CRITICAL(&s_state_mux);
  return out;
}

bool sensor_cmd_send(uint8_t type, uint16_t arg) {
  if (!s_cmd_queue) return false;
  SensorCommand cmd{type, arg};
  return xQueueSend(s_cmd_queue, &cmd, 0) == pdTRUE;
}

bool sensor_cmd_poll(SensorCommand *out) {
  if (!s_cmd_queue || !out) return false;
  return xQueueReceive(s_cmd_queue, out, 0) == pdTRUE;
}

void event_log_push(uint16_t type, uint16_t detail, float value, uint32_t arg) {
  portENTER_CRITICAL(&s_state_mux);
  uint32_t slot = (s_event_next_seq - 1) % kEventLogSize;
  AppEvent &e = s_events[slot];
  e.seq = s_event_next_seq++;
  e.uptime_ms = (uint32_t)(esp_timer_get_time() / 1000);
  e.type = type;
  e.detail = detail;
  e.value = value;
  e.arg = arg;
  if (s_event_count < kEventLogSize) s_event_count++;
  else s_event_dropped++;
  portEXIT_CRITICAL(&s_state_mux);
}

uint32_t event_log_latest_seq() {
  portENTER_CRITICAL(&s_state_mux);
  uint32_t v = s_event_next_seq - 1;
  portEXIT_CRITICAL(&s_state_mux);
  return v;
}

uint32_t event_log_dropped_count() {
  portENTER_CRITICAL(&s_state_mux);
  uint32_t v = s_event_dropped;
  portEXIT_CRITICAL(&s_state_mux);
  return v;
}

bool event_log_read(uint32_t cursor, AppEvent *out, size_t max_items, size_t *count, uint32_t *new_cursor) {
  if (!out || !count || !new_cursor) return false;
  size_t n = 0;
  portENTER_CRITICAL(&s_state_mux);
  uint32_t newest = s_event_next_seq - 1;
  uint32_t oldest = (s_event_count == 0) ? 1 : (newest >= s_event_count ? newest - s_event_count + 1 : 1);
  uint32_t start = cursor + 1;
  if (s_event_count == 0 || newest <= cursor) {
    *new_cursor = cursor;
  } else {
    if (start < oldest) start = oldest;
    for (uint32_t seq = start; seq <= newest && n < max_items; ++seq) {
      out[n++] = s_events[(seq - 1) % kEventLogSize];
      *new_cursor = seq;
    }
    if (n == 0) *new_cursor = newest;
  }
  portEXIT_CRITICAL(&s_state_mux);
  *count = n;
  return n > 0;
}

void reboot_schedule(uint32_t delay_ms) {
  portENTER_CRITICAL(&s_state_mux);
  s_reboot_at_us = esp_timer_get_time() + (int64_t)delay_ms * 1000;
  portEXIT_CRITICAL(&s_state_mux);
}

bool reboot_due() {
  portENTER_CRITICAL(&s_state_mux);
  bool due = s_reboot_at_us != 0 && esp_timer_get_time() >= s_reboot_at_us;
  portEXIT_CRITICAL(&s_state_mux);
  return due;
}
