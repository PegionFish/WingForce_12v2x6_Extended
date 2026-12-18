#include "ota_verify.h"
#include "app_state.h"
#include "config.h"

#include <Arduino.h>
#include <esp_ota_ops.h>
#include <esp_err.h>

static bool s_ota_checked = false;
static int64_t s_wait_start_ms = 0;

bool verifyOta() {
#ifdef WF_FORCE_VERIFY_FAIL
  return false;
#else
  AppConfig cfg = config_snapshot();
  if (cfg.config_fault) return false;
  SensorSnapshot snap = snapshot_read();
  if (snap.seq < 3) return false;
  return true;
#endif
}

bool verifyRollbackLater() {
  return true;
}

// Arduino-ESP32's weak hooks live in esp32-hal-misc.c. Depending on how that
// translation unit is compiled the weak symbol is either C or C++ linkage;
// export both names so the strong definitions above always win.
__asm__(
    ".global verifyOta\n"
    ".set verifyOta, _Z9verifyOtav\n"
    ".global verifyRollbackLater\n"
    ".set verifyRollbackLater, _Z19verifyRollbackLaterv\n");

void ota_verify_tick() {
  if (s_ota_checked) return;
  const esp_partition_t *running = esp_ota_get_running_partition();
  if (!running) return;
  esp_ota_img_states_t state = ESP_OTA_IMG_UNDEFINED;
  if (esp_ota_get_state_partition(running, &state) != ESP_OK) return;
  if (state != ESP_OTA_IMG_PENDING_VERIFY) {
    s_ota_checked = true;
    return;
  }

  int64_t up_ms = app_uptime_ms();
  if (up_ms - s_wait_start_ms < 2000) return;
  SensorSnapshot snap = snapshot_read();
  if (snap.seq < 3) return;

  if (verifyOta()) {
    (void)esp_ota_mark_app_valid_cancel_rollback();
    event_log_push(EVT_OTA_STATE, 1, 0.0f, (uint32_t)up_ms);
    s_ota_checked = true;
  } else {
    event_log_push(EVT_OTA_STATE, 2, 0.0f, (uint32_t)up_ms);
    s_ota_checked = true;
    esp_ota_mark_app_invalid_rollback_and_reboot();
  }
}
