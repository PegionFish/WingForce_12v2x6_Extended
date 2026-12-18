#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "board.h"

enum AlarmFlagBits : uint16_t {
  AF_OVERCURRENT = 1u << 0,
  AF_OVERTEMP = 1u << 1,
  AF_WARNING_TEST = 1u << 2,
  AF_PROTECTION = 1u << 3,
  AF_SENSOR_FAULT = 1u << 4,
  AF_PROTECTION_TEST = 1u << 5,
};

enum SnapshotState : uint8_t {
  STATE_NORMAL = 0,
  STATE_WARNING = 1,
  STATE_PROTECTED = 2,
};

enum FaultMaskBits : uint8_t {
  FAULT_INA_0X40 = 1u << 0,
  FAULT_INA_0X41 = 1u << 1,
  FAULT_TMP_BOARD_0X48 = 1u << 2,
  FAULT_TMP_CABLE_0X49 = 1u << 3,
};

struct SensorSnapshot {
  uint32_t seq;
  uint32_t t_ms;
  int64_t uptime_ms;
  float v[6];
  float i[6];
  float p_total;
  float t_cable;
  float t_board;
  uint32_t t_temp_ms;
  uint16_t rate_hz;
  uint16_t alarm_flags;
  uint8_t ch_valid;
  uint8_t temp_valid;
  uint8_t state;
  uint8_t fan_on;
  uint32_t uptime_s;
  uint32_t dropped_events;
  uint8_t profile;
  uint8_t test_warning;
  uint8_t test_protection;
  uint8_t sense_cut;
  uint8_t fault_mask;
  uint16_t warning_count;
  uint16_t skew_ms;
  float avg_v;
  float avg_i;
};

struct ProfileSpec {
  uint8_t id;
  const char *name;
  uint8_t avg_code;
  uint8_t ct_code;
  uint8_t mode_code;
  uint16_t avg_samples;
  uint16_t target_hz;
  uint32_t sequence_us;
  uint16_t skew_ms;
  bool requires_400k;
};

enum SensorCmdType : uint8_t {
  SCMD_NONE = 0,
  SCMD_WARNING_TEST_ON,
  SCMD_WARNING_TEST_OFF,
  SCMD_PROTECTION_TEST_ON,
  SCMD_PROTECTION_TEST_OFF,
  SCMD_RELEASE_PROTECTION,
  SCMD_CONFIG_CHANGED,
  SCMD_I2C_STRESS_START,
  SCMD_I2C_STRESS_STOP,
};

struct SensorCommand {
  uint8_t type;
  uint16_t arg;
};

enum AppEventType : uint16_t {
  EVT_NONE = 0,
  EVT_WARNING_ON,
  EVT_WARNING_OFF,
  EVT_PROTECTION_ON,
  EVT_PROTECTION_OFF,
  EVT_SENSOR_FAULT,
  EVT_SENSOR_RECOVERED,
  EVT_FAN_ON,
  EVT_FAN_OFF,
  EVT_OTA_STATE,
  EVT_CONFIG_CHANGED,
  EVT_WIFI_STATE,
  EVT_PROTECTION_TEST_ON,
  EVT_PROTECTION_TEST_OFF,
};

struct AppEvent {
  uint32_t seq;
  uint32_t uptime_ms;
  uint16_t type;
  uint16_t detail;
  float value;
  uint32_t arg;
};

void app_state_init();
int64_t app_uptime_ms();

const ProfileSpec *profile_spec(uint8_t id);
const char *profile_name(uint8_t id);
int profile_from_name(const char *name);

void snapshot_publish(const SensorSnapshot &s);
SensorSnapshot snapshot_read();

bool sensor_cmd_send(uint8_t type, uint16_t arg = 0);
bool sensor_cmd_poll(SensorCommand *out);

void event_log_push(uint16_t type, uint16_t detail = 0, float value = 0.0f, uint32_t arg = 0);
uint32_t event_log_latest_seq();
uint32_t event_log_dropped_count();
bool event_log_read(uint32_t cursor, AppEvent *out, size_t max_items, size_t *count, uint32_t *new_cursor);

void reboot_schedule(uint32_t delay_ms);
bool reboot_due();
