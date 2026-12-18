#include "tasks.h"
#include "board.h"
#include "config.h"
#include "app_state.h"
#include "housekeeping.h"
#include "network.h"
#include "sensors.h"

#include <Arduino.h>
#include <Update.h>
#include <esp_ota_ops.h>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const size_t kLineBufSize = 256;
static char s_line[kLineBufSize];
static size_t s_line_len = 0;
static bool s_line_overflow = false;
static uint32_t s_overflow_count = 0;

static bool is_trim_char(char c) {
  return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

static char *trim_ws(char *s) {
  while (*s && is_trim_char(*s)) ++s;
  size_t n = strlen(s);
  while (n > 0 && is_trim_char(s[n - 1])) s[--n] = '\0';
  return s;
}

static float finite_or_zero(float x) {
  return std::isfinite(x) ? x : 0.0f;
}

static float clamp_legacy(float x) {
  if (!std::isfinite(x)) return 0.0f;
  if (x < 0.0f) return 0.0f;
  if (x > 99.0f) return 99.0f;
  return x;
}

static void write_serial_buf(const char *buf, int n) {
  if (n <= 0) return;
  Serial.write(buf, (size_t)n);
}

static void send_idn() {
  static const char kIdnResp[] = WF_IDN "\n\r\n";
  Serial.write(kIdnResp, sizeof(kIdnResp) - 1);
}

static void send_sensor_data() {
  SensorSnapshot s = snapshot_read();
  float vv[6];
  float ii[6];
  float total = 0.0f;
  for (int ch = 0; ch < 6; ++ch) {
    bool ok = (s.ch_valid & (1u << ch)) != 0;
    vv[ch] = ok ? clamp_legacy(s.v[ch]) : 0.0f;
    ii[ch] = ok ? clamp_legacy(s.i[ch]) : 0.0f;
    if (ok) total += vv[ch] * ii[ch];
  }
  float t_cable = finite_or_zero(s.t_cable);
  float t_board = finite_or_zero(s.t_board);
  char buf[200];
  int n = snprintf(buf, sizeof(buf),
                   "%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",
                   vv[0], ii[0], vv[1], ii[1], vv[2], ii[2],
                   vv[3], ii[3], vv[4], ii[4], vv[5], ii[5],
                   total, t_cable, t_board);
  if (n >= (int)sizeof(buf)) n = (int)sizeof(buf) - 1;
  write_serial_buf(buf, n);
}

static void send_read_config() {
  AppConfig c = config_snapshot();
  char buf[200];
  int n = snprintf(buf, sizeof(buf), "%d,%.2f,%.2f,%d,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",
                   (int)c.screen_rotation,
                   c.shunt_resistance_mohm,
                   c.curr_correct_rate,
                   (int)c.fan_control_type,
                   c.fan_on_tmp,
                   c.alarm_tmp,
                   c.alarm_current,
                   c.alarm_timeout_s,
                   c.protection_curr,
                   c.protection_tmp);
  if (n >= (int)sizeof(buf)) n = (int)sizeof(buf) - 1;
  write_serial_buf(buf, n);
}

static bool parse_int_token(const char *s, long *out) {
  char *end = nullptr;
  long v = strtol(s, &end, 10);
  if (end == s) return false;
  *out = v;
  return true;
}

static bool parse_float_token(const char *s, float *out) {
  char *end = nullptr;
  float v = strtof(s, &end);
  if (end == s) return false;
  if (!std::isfinite(v)) return false;
  *out = v;
  return true;
}

static void handle_legacy_config(char *args) {
  args = trim_ws(args);
  char *vals[10];
  int count = 0;
  char *cur = args;
  for (;;) {
    char *comma = strchr(cur, ',');
    if (comma) *comma = '\0';
    char *tok = trim_ws(cur);
    if (count >= 10) return;
    if (*tok == '\0') return;
    vals[count++] = tok;
    if (!comma) break;
    cur = comma + 1;
  }
  if (count != 10) return;

  long rotation = 0;
  long fan_type = 0;
  float shunt = 0.0f;
  float corr = 0.0f;
  float fan_tmp = 0.0f;
  float alarm_tmp = 0.0f;
  float alarm_cur = 0.0f;
  float alarm_timeout = 0.0f;
  float prot_cur = 0.0f;
  float prot_tmp = 0.0f;
  if (!parse_int_token(vals[0], &rotation)) return;
  if (!parse_float_token(vals[1], &shunt)) return;
  if (!parse_float_token(vals[2], &corr)) return;
  if (!parse_int_token(vals[3], &fan_type)) return;
  if (!parse_float_token(vals[4], &fan_tmp)) return;
  if (!parse_float_token(vals[5], &alarm_tmp)) return;
  if (!parse_float_token(vals[6], &alarm_cur)) return;
  if (!parse_float_token(vals[7], &alarm_timeout)) return;
  if (!parse_float_token(vals[8], &prot_cur)) return;
  if (!parse_float_token(vals[9], &prot_tmp)) return;

  AppConfig c = config_snapshot();
  c.screen_rotation = (int32_t)rotation;
  c.shunt_resistance_mohm = shunt;
  c.curr_correct_rate = corr;
  c.fan_control_type = (int32_t)fan_type;
  c.fan_on_tmp = fan_tmp;
  c.alarm_tmp = alarm_tmp;
  c.alarm_current = alarm_cur;
  c.alarm_timeout_s = alarm_timeout;
  c.protection_curr = prot_cur;
  c.protection_tmp = prot_tmp;
  housekeeping_request_config_save(c, CFG_SAVE_LEGACY | CFG_NOTIFY_SENSOR, 1000, nullptr, 0);
}

static const char *wifi_mode_name(uint8_t mode) {
  switch (mode) {
    case WF_WIFI_STA: return "STA";
    case WF_WIFI_AP: return "AP";
    case WF_WIFI_AP_STA: return "AP_STA";
    case WF_WIFI_OFF:
    default: return "OFF";
  }
}

static void send_wf_status() {
  NetworkStatus st = network_status();
  char buf[256];
  int n;
  if (st.rssi_valid) {
    n = snprintf(buf, sizeof(buf), "WF:STATUS mode=%s,ssid=%.32s,ip=%.15s,rssi=%d,mdns=%.23s\n",
                 wifi_mode_name(st.mode), st.ssid, st.ip, (int)st.rssi_dbm, st.mdns);
  } else {
    n = snprintf(buf, sizeof(buf), "WF:STATUS mode=%s,ssid=%.32s,ip=%.15s,rssi=,mdns=%.23s\n",
                 wifi_mode_name(st.mode), st.ssid, st.ip, st.mdns);
  }
  if (n >= (int)sizeof(buf)) n = (int)sizeof(buf) - 1;
  write_serial_buf(buf, n);
}

static void send_wf_scan() {
  static WifiScanResult aps[20];
  size_t count = 0;
  char err[32];
  err[0] = '\0';
  bool ok = network_wifi_scan_blocking(aps, 20, &count, err, sizeof(err), 12000);
  if (!ok) {
    char buf[96];
    int n = snprintf(buf, sizeof(buf), "WF:ERR %s\nWF:END\n", err[0] ? err : "WIFI_INTERNAL");
    if (n >= (int)sizeof(buf)) n = (int)sizeof(buf) - 1;
    write_serial_buf(buf, n);
    return;
  }
  if (count > 20) count = 20;
  for (size_t i = 0; i < count; ++i) {
    const char *auth = network_auth_name(aps[i].auth_code);
    if (!auth) auth = "UNKNOWN";
    char buf[128];
    int n = snprintf(buf, sizeof(buf), "WF:SCAN %u,%.32s,%d,%s\n",
                     (unsigned)i, aps[i].ssid, (int)aps[i].rssi, auth);
    if (n >= (int)sizeof(buf)) n = (int)sizeof(buf) - 1;
    write_serial_buf(buf, n);
  }
  Serial.write("WF:END\n");
}

static void send_wf_diag() {
  SensorSnapshot s = snapshot_read();
  I2cStats st;
  sensors_get_stats(&st);
  const ProfileSpec *spec = profile_spec(s.profile);
  char buf[640];
  int n = snprintf(buf, sizeof(buf),
                   "WF:DIAG seq=%lu,rate=%u,target=%u,profile=%s,valid=0x%02X,temp_valid=%u,"
                   "fault=%u,alarm=0x%04X,state=%u,test_warning=%u,test_protection=%u,"
                   "sense_cut=%u,warning_count=%u,t_cable=%.2f,t_board=%.2f,"
                   "i2c_clk=%lu,i2c_tx=%lu,i2c_err=%lu,i2c_nack=%lu,i2c_to=%lu,"
                   "i2c_max_us=%lu,stress_active=%d,stress_s=%lu,stress_err=%lu,"
                   "free_heap=%lu,stack_serial=%lu\n",
                   (unsigned long)s.seq,
                   (unsigned)s.rate_hz,
                   (unsigned)spec->target_hz,
                   spec->name,
                   (unsigned)s.ch_valid,
                   (unsigned)s.temp_valid,
                   (unsigned)s.fault_mask,
                   (unsigned)s.alarm_flags,
                   (unsigned)s.state,
                   (unsigned)s.test_warning,
                   (unsigned)s.test_protection,
                   (unsigned)s.sense_cut,
                   (unsigned)s.warning_count,
                   (double)s.t_cable,
                   (double)s.t_board,
                   (unsigned long)sensors_bus_clock(),
                   (unsigned long)st.transactions,
                   (unsigned long)st.errors,
                   (unsigned long)st.nacks,
                   (unsigned long)st.timeouts,
                   (unsigned long)st.max_tx_us,
                   sensors_stress_active() ? 1 : 0,
                   (unsigned long)sensors_stress_elapsed_s(),
                   (unsigned long)sensors_stress_errors(),
                   (unsigned long)ESP.getFreeHeap(),
                   (unsigned long)uxTaskGetStackHighWaterMark(NULL));
  if (n >= (int)sizeof(buf)) n = (int)sizeof(buf) - 1;
  write_serial_buf(buf, n);
}

static void send_wf_ota() {
  const esp_partition_t *run = esp_ota_get_running_partition();
  esp_ota_img_states_t st = ESP_OTA_IMG_UNDEFINED;
  if (run) esp_ota_get_state_partition(run, &st);
  char buf[128];
  int n = snprintf(buf, sizeof(buf), "WF:OTA partition=%s,state=%d,can_rollback=%d\n",
                   run && run->label[0] ? run->label : "unknown", (int)st,
                   Update.canRollBack() ? 1 : 0);
  if (n >= (int)sizeof(buf)) n = (int)sizeof(buf) - 1;
  write_serial_buf(buf, n);
}

static void handle_wf_line(const char *line) {
  if (strcmp(line, "WF:OTA?") == 0) {
    send_wf_ota();
    return;
  }
  if (strcmp(line, "WF:STATUS?") == 0) {
    send_wf_status();
    return;
  }
  if (strcmp(line, "WF:SCAN?") == 0) {
    send_wf_scan();
    return;
  }
  if (strcmp(line, "WF:PROVISION") == 0) {
    network_cmd_provision();
    Serial.write("WF:OK\n");
    return;
  }
  if (strcmp(line, "WF:WIFICLEAR") == 0) {
    network_cmd_wifi_clear();
    Serial.write("WF:OK\n");
    return;
  }
  if (strcmp(line, "WF:DIAG?") == 0) {
    send_wf_diag();
    return;
  }
  if (strcmp(line, "WF:I2CSTRESSSTOP") == 0) {
    sensor_cmd_send(SCMD_I2C_STRESS_STOP);
    Serial.write("WF:OK\n");
    return;
  }
  if (strncmp(line, "WF:I2CSTRESS,", 13) == 0) {
    const char *p = line + 13;
    while (*p == ' ' || *p == '\t') ++p;
    unsigned long secs = 600;
    if (*p != '\0') {
      char *end = nullptr;
      unsigned long v = strtoul(p, &end, 10);
      if (end != p) secs = v;
    }
    if (secs < 1) secs = 1;
    if (secs > 3600) secs = 3600;
    sensor_cmd_send(SCMD_I2C_STRESS_START, (uint16_t)secs);
    Serial.write("WF:OK\n");
    return;
  }
  if (strcmp(line, "WF:I2CSTRESS") == 0) {
    sensor_cmd_send(SCMD_I2C_STRESS_START, 600);
    Serial.write("WF:OK\n");
    return;
  }
  Serial.write("WF:ERR UNKNOWN\n");
}

static void handle_line(char *line) {
  line = trim_ws(line);
  if (*line == '\0') return;

  // WF: prefix is matched case-sensitively on the raw line (before uppercasing).
  if (strncmp(line, "WF:", 3) == 0) {
    handle_wf_line(line);
    return;
  }

  char upper[kLineBufSize];
  size_t len = strlen(line);
  if (len >= sizeof(upper)) len = sizeof(upper) - 1;
  for (size_t i = 0; i < len; ++i) {
    upper[i] = (char)toupper((unsigned char)line[i]);
  }
  upper[len] = '\0';

  if (strcmp(upper, "*IDN?") == 0) {
    send_idn();
    return;
  }
  if (strcmp(upper, "SENSORDATA?") == 0) {
    send_sensor_data();
    return;
  }
  if (strcmp(upper, "READCONFIG?") == 0) {
    send_read_config();
    return;
  }
  char *cfg = strstr(upper, "CONFIG:");
  if (cfg) {
    handle_legacy_config(cfg + 7);
    return;
  }
  if (strcmp(upper, "WARNINGON") == 0) {
    sensor_cmd_send(SCMD_WARNING_TEST_ON);
    return;
  }
  if (strcmp(upper, "WARNINGOFF") == 0) {
    sensor_cmd_send(SCMD_WARNING_TEST_OFF);
    return;
  }
  if (strcmp(upper, "PROTECTIONON") == 0) {
    sensor_cmd_send(SCMD_PROTECTION_TEST_ON);
    return;
  }
  if (strcmp(upper, "PROTECTIONOFF") == 0) {
    sensor_cmd_send(SCMD_PROTECTION_TEST_OFF);
    return;
  }
  if (strcmp(upper, "RESET") == 0) {
    Serial.print("ESP32 Restarting...\r\n");
    Serial.flush();
    ESP.restart();
    return;
  }
  // Unknown legacy commands produce no response (matches upstream).
}

static void feed_char(char c) {
  if (c == '\r') return;
  if (c == '\n') {
    if (!s_line_overflow && s_line_len > 0) {
      s_line[s_line_len] = '\0';
      handle_line(s_line);
    }
    s_line_len = 0;
    s_line_overflow = false;
    return;
  }
  if (s_line_overflow) return;
  if (s_line_len < sizeof(s_line) - 1) {
    s_line[s_line_len++] = c;
  } else {
    s_overflow_count++;
    s_line_overflow = true;
    s_line_len = 0;
  }
}

static void serial_task_entry(void *arg) {
  (void)arg;
  for (;;) {
    bool did_work = false;
    while (Serial.available() > 0) {
      int c = Serial.read();
      if (c < 0) break;
      feed_char((char)c);
      did_work = true;
    }
    if (did_work) {
      vTaskDelay(pdMS_TO_TICKS(1));
    } else {
      vTaskDelay(pdMS_TO_TICKS(5));
    }
  }
}

void task_serial_start() {
  static bool started = false;
  if (started) return;
  started = true;
  xTaskCreatePinnedToCore(serial_task_entry, "serial_task", 6144, nullptr, 5, nullptr, 0);
}
