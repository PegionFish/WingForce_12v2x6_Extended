#include <Arduino.h>
#include <esp_http_server.h>
#include <Update.h>
#include <esp_ota_ops.h>
#include <esp_chip_info.h>
#include <esp_arduino_version.h>
#include <esp_idf_version.h>
#include <WiFi.h>
#include <esp_log.h>

#include <cerrno>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

#include "cJSON.h"

#include "board.h"
#include "app_state.h"
#include "config.h"
#include "ring_buffer.h"
#include "network.h"
#include "housekeeping.h"
#include "sensors.h"
#include "http_api.h"
#include "display_capture.h"
#include "display_theme.h"
#include "web_assets.h"

static const char kJsonType[] = "application/json; charset=utf-8";
static const uint32_t kOtaMaxImageBytes = 0x330000u;
static const size_t kConfigBodyLimit = 4096;
static const size_t kActionsBodyLimit = 1024;
static const size_t kWifiBodyLimit = 1024;
static const size_t kHistoryMaxSamples = 500;
static const size_t kHistoryBodyBudget = 250u * 1024u;
static const size_t kWsMaxIncomingPayload = 512;
static const size_t kWsMaxClients = 4;
static const int kWsMaxSlots = 8;
static const int64_t kWsPingIntervalMs = 10000;

static httpd_handle_t s_server = nullptr;
static char s_build_id[32] = "00000000-000000";

/* ---------------- rate limiting ---------------- */

struct RateBucket {
  double tokens;
  double capacity;
  double rate_per_s;
  int64_t last_ms;
};

static RateBucket s_rl_telemetry;
static RateBucket s_rl_history;
static RateBucket s_rl_config_put;
static RateBucket s_rl_actions;
static RateBucket s_rl_wifi_scan;

static void bucket_init(RateBucket *b, double capacity, double rate_per_s) {
  b->tokens = capacity;
  b->capacity = capacity;
  b->rate_per_s = rate_per_s;
  b->last_ms = app_uptime_ms();
}

static bool bucket_allow(RateBucket *b) {
  int64_t now = app_uptime_ms();
  double dt = (double)(now - b->last_ms) / 1000.0;
  if (dt > 0.0) {
    b->tokens += dt * b->rate_per_s;
    if (b->tokens > b->capacity) b->tokens = b->capacity;
    b->last_ms = now;
  } else if (dt < 0.0) {
    b->last_ms = now;
  }
  if (b->tokens >= 1.0) {
    b->tokens -= 1.0;
    return true;
  }
  return false;
}

/* ---------------- OTA state ---------------- */

enum OtaState : uint8_t {
  OTA_STATE_IDLE = 0,
  OTA_STATE_RECEIVING = 1,
  OTA_STATE_VERIFYING = 2,
  OTA_STATE_PENDING_VERIFY = 3,
  OTA_STATE_DONE = 4,
  OTA_STATE_FAILED = 5,
  OTA_STATE_ROLLED_BACK = 6,
};

struct OtaRuntime {
  uint8_t state;
  uint32_t received_bytes;
  uint32_t total_bytes;
  char target_partition[8];
  char last_error[64];
};

static portMUX_TYPE s_ota_mux = portMUX_INITIALIZER_UNLOCKED;
static OtaRuntime s_ota;

static const char *ota_state_name(uint8_t st) {
  static const char *const kNames[] = {"idle", "receiving", "verifying", "pending_verify",
                                      "done", "failed", "rolled_back"};
  if (st >= (uint8_t)(sizeof(kNames) / sizeof(kNames[0]))) return "idle";
  return kNames[st];
}

static void ota_next_target_label(char *out, size_t outn) {
  const esp_partition_t *p = esp_ota_get_next_update_partition(NULL);
  if (p && p->label[0]) {
    snprintf(out, outn, "%s", p->label);
  } else {
    snprintf(out, outn, "app1");
  }
}

static void ota_snapshot(OtaRuntime *out) {
  portENTER_CRITICAL(&s_ota_mux);
  *out = s_ota;
  portEXIT_CRITICAL(&s_ota_mux);
}

static void ota_apply_state(uint8_t state, uint32_t received, uint32_t total,
                            const char *target, const char *err) {
  portENTER_CRITICAL(&s_ota_mux);
  s_ota.state = state;
  s_ota.received_bytes = received;
  s_ota.total_bytes = total;
  if (target) snprintf(s_ota.target_partition, sizeof(s_ota.target_partition), "%s", target);
  if (err && err[0]) snprintf(s_ota.last_error, sizeof(s_ota.last_error), "%s", err);
  else s_ota.last_error[0] = '\0';
  portEXIT_CRITICAL(&s_ota_mux);
}

static void ota_set_received(uint32_t received) {
  portENTER_CRITICAL(&s_ota_mux);
  s_ota.received_bytes = received;
  portEXIT_CRITICAL(&s_ota_mux);
}

static void ota_emit_state(uint8_t state) {
  event_log_push(EVT_OTA_STATE, (uint16_t)state, 0.0f, 0);
}

/* ---------------- WebSocket state ---------------- */

struct WsClientSlot {
  int fd;
  bool rejected;
  bool hello_sent;
  int64_t last_ping_ms;
  int64_t last_pong_ms;
  uint8_t missed_pings;
};

static portMUX_TYPE s_ws_slot_mux = portMUX_INITIALIZER_UNLOCKED;
static WsClientSlot s_ws_slots[kWsMaxSlots];
static SemaphoreHandle_t s_ws_send_mux = nullptr;
static TaskHandle_t s_ws_task = nullptr;
static volatile uint16_t s_ws_rate_hz = 10;
static volatile bool s_ws_events_enabled = true;
static uint32_t s_ws_event_cursor = 0;

static WsClientSlot *ws_slot_find_locked(int fd) {
  for (int i = 0; i < kWsMaxSlots; ++i) {
    if (s_ws_slots[i].fd == fd) return &s_ws_slots[i];
  }
  return nullptr;
}

static void ws_slot_register(int fd, bool rejected) {
  int64_t now = app_uptime_ms();
  portENTER_CRITICAL(&s_ws_slot_mux);
  WsClientSlot *s = ws_slot_find_locked(fd);
  if (!s) {
    for (int i = 0; i < kWsMaxSlots; ++i) {
      if (s_ws_slots[i].fd < 0) {
        s = &s_ws_slots[i];
        break;
      }
    }
    if (s) memset(s, 0, sizeof(*s));
  }
  if (s) {
    s->fd = fd;
    s->rejected = rejected;
    s->hello_sent = false;
    s->last_ping_ms = now;
    s->last_pong_ms = now;
    s->missed_pings = 0;
  }
  portEXIT_CRITICAL(&s_ws_slot_mux);
}

static void ws_slot_mark_rejected(int fd) {
  portENTER_CRITICAL(&s_ws_slot_mux);
  WsClientSlot *s = ws_slot_find_locked(fd);
  if (s) s->rejected = true;
  portEXIT_CRITICAL(&s_ws_slot_mux);
}

static void ws_slot_mark_pong(int fd) {
  int64_t now = app_uptime_ms();
  portENTER_CRITICAL(&s_ws_slot_mux);
  WsClientSlot *s = ws_slot_find_locked(fd);
  if (s) {
    s->missed_pings = 0;
    s->last_pong_ms = now;
  }
  portEXIT_CRITICAL(&s_ws_slot_mux);
}

static bool ws_send_frame_fd(int fd, httpd_ws_frame_t *frame, TickType_t wait_ticks) {
  if (!s_server || !s_ws_send_mux) return false;
  if (xSemaphoreTake(s_ws_send_mux, wait_ticks) != pdTRUE) return false;
  esp_err_t err = httpd_ws_send_frame_async(s_server, fd, frame);
  xSemaphoreGive(s_ws_send_mux);
  return err == ESP_OK;
}

static bool ws_send_text_fd(int fd, const char *json) {
  httpd_ws_frame_t frame;
  memset(&frame, 0, sizeof(frame));
  frame.type = HTTPD_WS_TYPE_TEXT;
  frame.payload = (uint8_t *)json;
  frame.len = strlen(json);
  frame.final = true;
  return ws_send_frame_fd(fd, &frame, pdMS_TO_TICKS(200));
}

static void ws_drop_client(int fd) {
  ws_slot_mark_rejected(fd);
  if (s_server) httpd_sess_trigger_close(s_server, fd);
}

/* ---------------- small helpers ---------------- */

static double round_to(double v, double scale) {
  if (!std::isfinite(v)) return 0.0;
  return std::round(v * scale) / scale;
}

static unsigned ct_us_from_code(uint8_t code) {
  static const unsigned kCtUs[8] = {140u, 204u, 332u, 588u, 1100u, 2116u, 4156u, 8244u};
  return code < 8 ? kCtUs[code] : 0u;
}

static const char *chip_model_name(esp_chip_model_t model) {
  switch (model) {
    case CHIP_ESP32: return "ESP32";
    case CHIP_ESP32S2: return "ESP32-S2";
    case CHIP_ESP32S3: return "ESP32-S3";
    case CHIP_ESP32C3: return "ESP32-C3";
    case CHIP_ESP32H2: return "ESP32-H2";
    default: return "UNKNOWN";
  }
}

static void make_build_id(char *out, size_t outn) {
  static const char *const kMonths[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                          "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  char mon[4] = {0};
  int day = 0, year = 0, hh = 0, mm = 0, ss = 0;
  if (sscanf(__DATE__, "%3s %d %d", mon, &day, &year) == 3 &&
      sscanf(__TIME__, "%d:%d:%d", &hh, &mm, &ss) == 3) {
    int m = 0;
    for (int i = 0; i < 12; ++i) {
      if (strcmp(mon, kMonths[i]) == 0) {
        m = i + 1;
        break;
      }
    }
    if (m > 0) {
      snprintf(out, outn, "%04d%02d%02d-%02d%02d%02d", year, m, day, hh, mm, ss);
      return;
    }
  }
  snprintf(out, outn, "%s %s", __DATE__, __TIME__);
}

static bool parse_i64_value(const char *s, int64_t *out) {
  if (!s || !s[0] || !out) return false;
  char *end = nullptr;
  errno = 0;
  long long v = strtoll(s, &end, 10);
  if (errno == ERANGE || end == s || !end || *end != '\0') return false;
  *out = (int64_t)v;
  return true;
}

static bool ci_match_at(const char *s, const char *lit) {
  while (*lit) {
    if (tolower((unsigned char)*s) != tolower((unsigned char)*lit)) return false;
    ++s;
    ++lit;
  }
  return true;
}

static bool ci_starts_with(const char *s, const char *prefix) {
  if (!s || !prefix) return false;
  if (!ci_match_at(s, prefix)) return false;
  return true;
}

static bool ci_token_match(const char *s, const char *token) {
  if (!ci_match_at(s, token)) return false;
  char c = s[strlen(token)];
  return c == '\0' || c == ';' || c == ' ' || c == '\t';
}

static bool mem_contains_ci(const uint8_t *hay, size_t hlen, const char *needle) {
  size_t nlen = strlen(needle);
  if (nlen == 0 || hlen < nlen) return false;
  for (size_t i = 0; i + nlen <= hlen; ++i) {
    size_t j = 0;
    for (; j < nlen; ++j) {
      if (tolower((unsigned char)hay[i + j]) != tolower((unsigned char)needle[j])) break;
    }
    if (j == nlen) return true;
  }
  return false;
}

static int mem_find(const uint8_t *h, size_t hlen, const char *needle, size_t nlen, size_t from) {
  if (nlen == 0 || hlen < nlen || from > hlen) return -1;
  for (size_t i = from; i + nlen <= hlen; ++i) {
    if (memcmp(h + i, needle, nlen) == 0) return (int)i;
  }
  return -1;
}

/* ---------------- JSON responses ---------------- */

static esp_err_t json_send_fallback_500(httpd_req_t *req) {
  static const char kFallback[] =
      "{\"error\":{\"code\":\"INTERNAL_ERROR\",\"message\":\"Out of memory\"}}";
  httpd_resp_set_status(req, "500 Internal Server Error");
  httpd_resp_set_type(req, kJsonType);
  return httpd_resp_send(req, kFallback, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t json_respond(httpd_req_t *req, const char *status, cJSON *root) {
  if (!root) return json_send_fallback_500(req);
  char *out = cJSON_PrintUnformatted(root);
  cJSON_Delete(root);
  if (!out) return json_send_fallback_500(req);
  httpd_resp_set_status(req, status);
  httpd_resp_set_type(req, kJsonType);
  esp_err_t ret = httpd_resp_send(req, out, HTTPD_RESP_USE_STRLEN);
  cJSON_free(out);
  return ret;
}

static esp_err_t send_error(httpd_req_t *req, const char *status, const char *code,
                            const char *message, const char *field = nullptr,
                            const char *detail = nullptr) {
  cJSON *root = cJSON_CreateObject();
  cJSON *err = root ? cJSON_CreateObject() : nullptr;
  if (!root || !err) {
    cJSON_Delete(root);
    cJSON_Delete(err);
    return json_send_fallback_500(req);
  }
  cJSON_AddStringToObject(err, "code", code ? code : "INTERNAL_ERROR");
  cJSON_AddStringToObject(err, "message", message ? message : "");
  if (field && field[0]) cJSON_AddStringToObject(err, "field", field);
  if (detail && detail[0]) cJSON_AddStringToObject(err, "detail", detail);
  cJSON_AddItemToObject(root, "error", err);
  return json_respond(req, status, root);
}

static void add_nullable_string(cJSON *obj, const char *key, const char *val) {
  if (val && val[0]) cJSON_AddStringToObject(obj, key, val);
  else cJSON_AddNullToObject(obj, key);
}

/* ---------------- request body ---------------- */

static bool read_body_limited(httpd_req_t *req, size_t limit, char **out) {
  *out = nullptr;
  size_t len = req->content_len;
  if (len > limit) {
    send_error(req, "413 Payload Too Large", "PAYLOAD_TOO_LARGE", "Request body exceeds limit");
    return false;
  }
  char *buf = (char *)malloc(len + 1);
  if (!buf) {
    send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
    return false;
  }
  size_t got = 0;
  int timeouts = 0;
  while (got < len) {
    int r = httpd_req_recv(req, buf + got, len - got);
    if (r == HTTPD_SOCK_ERR_TIMEOUT) {
      if (++timeouts <= 2) continue;
      free(buf);
      send_error(req, "400 Bad Request", "BAD_REQUEST", "Timed out reading request body");
      return false;
    }
    if (r <= 0) {
      free(buf);
      send_error(req, "400 Bad Request", "BAD_REQUEST", "Failed to read request body");
      return false;
    }
    got += (size_t)r;
    timeouts = 0;
  }
  buf[len] = '\0';
  *out = buf;
  return true;
}

/* ---------------- builders ---------------- */

static bool alarm_warning(const SensorSnapshot &sn) {
  if (sn.state == STATE_WARNING) return true;
  return (sn.alarm_flags & (AF_OVERCURRENT | AF_OVERTEMP | AF_WARNING_TEST | AF_SENSOR_FAULT)) != 0;
}

static void add_alarm_fields(cJSON *obj, const SensorSnapshot &sn) {
  cJSON_AddBoolToObject(obj, "warning", alarm_warning(sn));
  cJSON_AddNumberToObject(obj, "warning_count", (double)sn.warning_count);
  cJSON_AddBoolToObject(obj, "protection", sn.state == STATE_PROTECTED);
  cJSON_AddBoolToObject(obj, "sense_cut", sn.sense_cut != 0);
  cJSON_AddBoolToObject(obj, "test_warning", sn.test_warning != 0);
  cJSON_AddBoolToObject(obj, "test_protection", sn.test_protection != 0);
}

static cJSON *build_config_obj(const AppConfig &cfg) {
  cJSON *o = cJSON_CreateObject();
  if (!o) return nullptr;
  cJSON_AddNumberToObject(o, "ScreenRotation", (double)cfg.screen_rotation);
  cJSON_AddNumberToObject(o, "ShuntResistance", round_to((double)cfg.shunt_resistance_mohm, 1e6));
  cJSON_AddNumberToObject(o, "CurrCorrectRate", round_to((double)cfg.curr_correct_rate, 1e6));
  cJSON_AddNumberToObject(o, "FanControlType", (double)cfg.fan_control_type);
  cJSON_AddNumberToObject(o, "FanOnTMP", round_to((double)cfg.fan_on_tmp, 1e6));
  cJSON_AddNumberToObject(o, "AlarmTMP", round_to((double)cfg.alarm_tmp, 1e6));
  cJSON_AddNumberToObject(o, "AlarmCurrent", round_to((double)cfg.alarm_current, 1e6));
  cJSON_AddNumberToObject(o, "AlarmTimeOut", round_to((double)cfg.alarm_timeout_s, 1e6));
  cJSON_AddNumberToObject(o, "ProtectionCurr", round_to((double)cfg.protection_curr, 1e6));
  cJSON_AddNumberToObject(o, "ProtectionTMP", round_to((double)cfg.protection_tmp, 1e6));
  cJSON_AddStringToObject(o, "sampling_profile", profile_name(cfg.sample_profile));
  cJSON_AddNumberToObject(o, "tft_theme", (double)tft_theme_normalize((int32_t)cfg.tft_theme));
  cJSON_AddNumberToObject(o, "tft_lang", (double)tft_lang_normalize((int32_t)cfg.tft_lang));
  cJSON_AddStringToObject(o, "wifi_ssid", cfg.wifi_ssid);
  cJSON_AddBoolToObject(o, "wifi_configured", cfg.wifi_configured);
  cJSON_AddBoolToObject(o, "ap_always", cfg.ap_always);
  cJSON_AddBoolToObject(o, "ntp_enabled", cfg.ntp_enabled);
  cJSON_AddBoolToObject(o, "mqtt_enabled", cfg.mqtt_enabled);
  return o;
}

static cJSON *build_telemetry_json(const SensorSnapshot &sn, const AppConfig &cfg, bool with_type) {
  cJSON *root = cJSON_CreateObject();
  if (!root) return nullptr;
  if (with_type) cJSON_AddStringToObject(root, "type", "telemetry");
  cJSON_AddNumberToObject(root, "seq", (double)sn.seq);
  cJSON_AddNumberToObject(root, "uptime_ms", (double)sn.uptime_ms);
  cJSON_AddStringToObject(root, "profile", profile_name(sn.profile));
  cJSON *channels = cJSON_AddArrayToObject(root, "channels");
  double total = 0.0;
  double r_mohm = (double)cfg.shunt_resistance_mohm;
  if (!std::isfinite(r_mohm) || !(r_mohm > 0.01)) r_mohm = 2.0;
  double corr = (double)cfg.curr_correct_rate;
  if (!std::isfinite(corr) || !(corr > 0.001)) corr = 1.0;
  for (int ch = 0; ch < 6; ++ch) {
    bool valid = (sn.ch_valid & (1u << ch)) != 0;
    double vraw = (valid && std::isfinite(sn.v[ch])) ? (double)sn.v[ch] : 0.0;
    double iraw = (valid && std::isfinite(sn.i[ch])) ? (double)sn.i[ch] : 0.0;
    if (valid) total += vraw * iraw;
    double shunt = 0.0;
    if (valid) {
      shunt = iraw / corr * r_mohm * 1000.0;
      if (!std::isfinite(shunt)) shunt = 0.0;
    }
    cJSON *co = cJSON_CreateObject();
    if (!co) {
      cJSON_Delete(root);
      return nullptr;
    }
    cJSON_AddNumberToObject(co, "ch", ch + 1);
    cJSON_AddNumberToObject(co, "v", round_to(vraw, 1000.0));
    cJSON_AddNumberToObject(co, "i", round_to(iraw, 1000.0));
    cJSON_AddNumberToObject(co, "p", round_to(vraw * iraw, 100.0));
    cJSON_AddNumberToObject(co, "shunt_uv", valid ? (double)std::llround(shunt) : 0.0);
    cJSON_AddBoolToObject(co, "valid", valid);
    cJSON_AddItemToArray(channels, co);
  }
  cJSON_AddNumberToObject(root, "total_power_w", round_to(total, 100.0));
  cJSON_AddNumberToObject(root, "cable_temp_c", round_to((double)sn.t_cable, 1000.0));
  cJSON_AddNumberToObject(root, "board_temp_c", round_to((double)sn.t_board, 1000.0));
  int64_t age = app_uptime_ms() - (int64_t)sn.t_temp_ms;
  if (age < 0) age = 0;
  if (age > 2147483647LL) age = 2147483647LL;
  cJSON_AddNumberToObject(root, "temp_age_ms", (double)age);
  cJSON_AddNumberToObject(root, "skew_ms", (double)sn.skew_ms);
  cJSON_AddBoolToObject(root, "sense_cut", sn.sense_cut != 0);
  return root;
}

static char *build_hello_string(uint16_t rate_hz) {
  SensorSnapshot sn = snapshot_read();
  const ProfileSpec *spec = profile_spec(sn.profile);
  cJSON *root = cJSON_CreateObject();
  if (!root) return nullptr;
  cJSON_AddStringToObject(root, "type", "hello");
  cJSON_AddStringToObject(root, "api_version", "v1");
  cJSON_AddStringToObject(root, "product", WF_PRODUCT);
  cJSON *fw = cJSON_AddObjectToObject(root, "firmware");
  if (fw) cJSON_AddStringToObject(fw, "version", WF_FIRMWARE_VERSION);
  cJSON *sm = cJSON_AddObjectToObject(root, "sampling");
  if (sm) {
    cJSON_AddStringToObject(sm, "profile", profile_name(sn.profile));
    cJSON_AddNumberToObject(sm, "target_hz", (double)spec->target_hz);
  }
  cJSON_AddNumberToObject(root, "rate_hz", (double)rate_hz);
  cJSON_AddNumberToObject(root, "uptime_ms", (double)app_uptime_ms());
  char *s = cJSON_PrintUnformatted(root);
  cJSON_Delete(root);
  return s;
}

static const char *event_type_name(uint16_t type) {
  switch (type) {
    case EVT_WARNING_ON: return "warning_on";
    case EVT_WARNING_OFF: return "warning_off";
    case EVT_PROTECTION_ON: return "protection_on";
    case EVT_PROTECTION_OFF: return "protection_off";
    case EVT_SENSOR_FAULT: return "sensor_fault";
    case EVT_SENSOR_RECOVERED: return "sensor_recovered";
    case EVT_FAN_ON: return "fan_on";
    case EVT_FAN_OFF: return "fan_off";
    case EVT_OTA_STATE: return "ota_state";
    case EVT_CONFIG_CHANGED: return "config_changed";
    case EVT_WIFI_STATE: return "wifi_state";
    case EVT_PROTECTION_TEST_ON: return "protection_test_on";
    case EVT_PROTECTION_TEST_OFF: return "protection_test_off";
    default: return "unknown";
  }
}

static const char *protection_reason_name(uint16_t reason) {
  switch (reason) {
    case 1: return "overcurrent";
    case 2: return "overtemp";
    case 3: return "alarm_timeout";
    case 4: return "test";
    default: return "unknown";
  }
}

static cJSON *event_to_json(const AppEvent &ev) {
  cJSON *root = cJSON_CreateObject();
  if (!root) return nullptr;
  cJSON_AddStringToObject(root, "type", "event");
  cJSON_AddStringToObject(root, "event", event_type_name(ev.type));
  cJSON_AddNumberToObject(root, "uptime_ms", (double)ev.uptime_ms);
  cJSON_AddNumberToObject(root, "seq", (double)ev.seq);
  cJSON *d = cJSON_AddObjectToObject(root, "detail");
  if (d) {
    switch (ev.type) {
      case EVT_PROTECTION_ON:
      case EVT_PROTECTION_TEST_ON:
        if (ev.detail >= 1 && ev.detail <= 4)
          cJSON_AddStringToObject(d, "reason", protection_reason_name(ev.detail));
        if (std::isfinite(ev.value)) cJSON_AddNumberToObject(d, "value", round_to((double)ev.value, 1000.0));
        break;
      case EVT_WARNING_ON:
      case EVT_WARNING_OFF:
        cJSON_AddNumberToObject(d, "alarm_flags", (double)ev.detail);
        break;
      case EVT_SENSOR_FAULT:
        cJSON_AddNumberToObject(d, "fault_mask", (double)ev.detail);
        break;
      case EVT_OTA_STATE: {
        const char *state = ota_state_name((uint8_t)ev.detail);
        if (ev.detail == 1) state = "verified";
        else if (ev.detail == 2) state = "rolled_back";
        cJSON_AddStringToObject(d, "state", state);
        break;
      }
      default:
        break;
    }
  }
  return root;
}

static cJSON *build_ota_json(const OtaRuntime &st, bool include_reboot, uint32_t reboot_ms) {
  cJSON *root = cJSON_CreateObject();
  if (!root) return nullptr;
  cJSON_AddStringToObject(root, "state", ota_state_name(st.state));
  cJSON_AddNumberToObject(root, "received_bytes", (double)st.received_bytes);
  cJSON_AddNumberToObject(root, "total_bytes", (double)st.total_bytes);
  cJSON_AddStringToObject(root, "target_partition",
                          st.target_partition[0] ? st.target_partition : "app1");
  add_nullable_string(root, "last_error", st.last_error);
  cJSON_AddBoolToObject(root, "can_rollback", Update.canRollBack());
  if (include_reboot) cJSON_AddNumberToObject(root, "reboot_in_ms", (double)reboot_ms);
  return root;
}

/* ---------------- OTA upload streaming ---------------- */

struct UploadReader {
  httpd_req_t *req;
  uint8_t *buf;
  size_t cap;
  size_t len;
  size_t sock_left;
  int timeouts;
};

static int ur_refill(UploadReader *ur) {
  if (ur->sock_left == 0) return 0;
  if (ur->len >= ur->cap) return -1;
  size_t want = ur->cap - ur->len;
  if (want > ur->sock_left) want = ur->sock_left;
  for (;;) {
    int r = httpd_req_recv(ur->req, (char *)(ur->buf + ur->len), want);
    if (r == HTTPD_SOCK_ERR_TIMEOUT) {
      if (++ur->timeouts <= 2) continue;
      return -1;
    }
    if (r <= 0) return -1;
    ur->timeouts = 0;
    ur->len += (size_t)r;
    ur->sock_left -= (size_t)r;
    return r;
  }
}

/* Locates opening boundary line, validates part name="firmware", and leaves any
 * already-read file bytes at the front of ur->buf. */
static bool multipart_parse_part_headers(UploadReader *ur, const char *boundary) {
  char marker[96];
  int mlen = snprintf(marker, sizeof(marker), "--%s", boundary);
  if (mlen <= 0 || (size_t)mlen >= sizeof(marker)) return false;
  size_t search_from = 0;
  size_t hdr_start = 0, hdr_end = 0;
  bool found = false;

  for (;;) {
    int bi = -1;
    for (;;) {
      bi = mem_find(ur->buf, ur->len, marker, (size_t)mlen, search_from);
      if (bi < 0) break;
      size_t after = (size_t)bi + (size_t)mlen;
      if (ur->len < after + 2) break;  // need more bytes to classify boundary line
      if (ur->buf[after] == '\r' && ur->buf[after + 1] == '\n') break;
      if (ur->buf[after] == '-' && ur->buf[after + 1] == '-') return false;
      search_from = (size_t)bi + 1;
      bi = -1;
    }
    if (bi >= 0) {
      size_t after = (size_t)bi + (size_t)mlen;
      if (ur->len >= after + 2 && ur->buf[after] == '\r' && ur->buf[after + 1] == '\n') {
        hdr_start = after + 2;
        int he = mem_find(ur->buf, ur->len, "\r\n\r\n", 4, hdr_start);
        if (he >= 0) {
          hdr_end = (size_t)he;
          found = true;
          break;
        }
        if (ur->len >= ur->cap) return false;
        if (ur_refill(ur) <= 0) return false;
        search_from = 0;
        continue;
      }
      if (ur->len >= ur->cap) return false;
      if (ur_refill(ur) <= 0) return false;
      continue;
    }
    if (ur->len >= ur->cap) return false;
    if (ur_refill(ur) <= 0) return false;
  }
  if (!found || hdr_end < hdr_start) return false;
  const uint8_t *hdr = ur->buf + hdr_start;
  size_t hlen = hdr_end - hdr_start;
  if (!mem_contains_ci(hdr, hlen, "name=\"firmware\"") &&
      !mem_contains_ci(hdr, hlen, "name=firmware")) {
    return false;
  }
  size_t data_start = hdr_end + 4;
  if (data_start > ur->len) return false;
  size_t leftover = ur->len - data_start;
  if (leftover > 0) memmove(ur->buf, ur->buf + data_start, leftover);
  ur->len = leftover;
  return true;
}

static esp_err_t ota_respond_json(httpd_req_t *req, const char *status, bool include_reboot,
                                  uint32_t reboot_ms) {
  OtaRuntime st;
  ota_snapshot(&st);
  cJSON *root = build_ota_json(st, include_reboot, reboot_ms);
  return json_respond(req, status, root);
}

static esp_err_t ota_handle_octet(httpd_req_t *req, uint32_t content_len) {
  uint8_t *buf = (uint8_t *)malloc(4096);
  if (!buf) return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  char target[8];
  ota_next_target_label(target, sizeof(target));

  if (!Update.begin((size_t)content_len, U_FLASH)) {
    char es[64];
    snprintf(es, sizeof(es), "%s", Update.errorString());
    Update.abort();
    ota_apply_state(OTA_STATE_FAILED, 0, content_len, target, es);
    ota_emit_state(OTA_STATE_FAILED);
    free(buf);
    return send_error(req, "503 Service Unavailable", "OTA_UNAVAILABLE", "Update.begin() failed",
                      nullptr, es);
  }
  ota_apply_state(OTA_STATE_RECEIVING, 0, content_len, target, nullptr);
  uint32_t received = 0;
  int timeouts = 0;
  while (received < content_len) {
    size_t want = (size_t)(content_len - received);
    if (want > 4096) want = 4096;
    int r = httpd_req_recv(req, (char *)buf, want);
    if (r == HTTPD_SOCK_ERR_TIMEOUT) {
      if (++timeouts <= 2) continue;
      r = -1;
    } else if (r > 0) {
      timeouts = 0;
    }
    if (r <= 0) {
      Update.abort();
      ota_apply_state(OTA_STATE_FAILED, received, content_len, target, "upload interrupted");
      ota_emit_state(OTA_STATE_FAILED);
      free(buf);
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Failed to read request body");
    }
    size_t wr = Update.write(buf, (size_t)r);
    if (wr != (size_t)r) {
      char es[64];
      snprintf(es, sizeof(es), "%s", Update.errorString());
      Update.abort();
      ota_apply_state(OTA_STATE_FAILED, received + (uint32_t)wr, content_len, target, es);
      ota_emit_state(OTA_STATE_FAILED);
      free(buf);
      return send_error(req, "500 Internal Server Error", "OTA_WRITE_FAILED", "Firmware write failed",
                        nullptr, es);
    }
    received += (uint32_t)r;
    ota_set_received(received);
  }
  free(buf);

  ota_apply_state(OTA_STATE_VERIFYING, received, content_len, target, nullptr);
  if (!Update.end(true)) {
    char es[64];
    snprintf(es, sizeof(es), "%s", Update.errorString());
    Update.abort();
    ota_apply_state(OTA_STATE_FAILED, received, content_len, target, es);
    ota_emit_state(OTA_STATE_FAILED);
    return send_error(req, "500 Internal Server Error", "OTA_WRITE_FAILED",
                      "Firmware verification failed", nullptr, es);
  }
  ota_apply_state(OTA_STATE_DONE, received, received, target, nullptr);
  ota_emit_state(OTA_STATE_DONE);
  reboot_schedule(1500);
  return ota_respond_json(req, "200 OK", true, 1500);
}

static esp_err_t ota_handle_multipart(httpd_req_t *req, const char *boundary) {
  uint8_t *buf = (uint8_t *)malloc(4096);
  if (!buf) return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  UploadReader ur;
  ur.req = req;
  ur.buf = buf;
  ur.cap = 4096;
  ur.len = 0;
  ur.sock_left = req->content_len;
  ur.timeouts = 0;

  if (!multipart_parse_part_headers(&ur, boundary)) {
    free(buf);
    return send_error(req, "400 Bad Request", "BAD_REQUEST", "Malformed multipart/form-data body");
  }
  char target[8];
  ota_next_target_label(target, sizeof(target));
  uint32_t total_hint = (uint32_t)req->content_len;
  if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)) {
    char es[64];
    snprintf(es, sizeof(es), "%s", Update.errorString());
    Update.abort();
    free(buf);
    ota_apply_state(OTA_STATE_FAILED, 0, total_hint, target, es);
    ota_emit_state(OTA_STATE_FAILED);
    return send_error(req, "503 Service Unavailable", "OTA_UNAVAILABLE", "Update.begin() failed",
                      nullptr, es);
  }
  ota_apply_state(OTA_STATE_RECEIVING, 0, total_hint, target, nullptr);

  char delim[96];
  int dn = snprintf(delim, sizeof(delim), "\r\n--%s", boundary);
  if (dn <= 0 || (size_t)dn >= sizeof(delim)) {
    Update.abort();
    free(buf);
    ota_apply_state(OTA_STATE_FAILED, 0, total_hint, target, "invalid boundary");
    ota_emit_state(OTA_STATE_FAILED);
    return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid multipart boundary");
  }
  size_t dlen = (size_t)dn;
  uint32_t received = 0;

  for (;;) {
    int di = mem_find(ur.buf, ur.len, delim, dlen, 0);
    size_t write_len;
    if (di >= 0) {
      write_len = (size_t)di;
    } else {
      size_t keep = dlen - 1;
      write_len = (ur.len > keep) ? (ur.len - keep) : 0;
    }
    if (write_len > 0) {
      if ((uint64_t)received + (uint64_t)write_len > (uint64_t)kOtaMaxImageBytes) {
        Update.abort();
        free(buf);
        ota_apply_state(OTA_STATE_FAILED, received, total_hint, target,
                        "image exceeds partition size");
        ota_emit_state(OTA_STATE_FAILED);
        return send_error(req, "413 Payload Too Large", "PAYLOAD_TOO_LARGE",
                          "Firmware exceeds maximum size");
      }
      size_t wr = Update.write(ur.buf, write_len);
      if (wr != write_len) {
        char es[64];
        snprintf(es, sizeof(es), "%s", Update.errorString());
        Update.abort();
        free(buf);
        ota_apply_state(OTA_STATE_FAILED, received + (uint32_t)wr, total_hint, target, es);
        ota_emit_state(OTA_STATE_FAILED);
        return send_error(req, "500 Internal Server Error", "OTA_WRITE_FAILED",
                          "Firmware write failed", nullptr, es);
      }
      received += (uint32_t)write_len;
      ota_set_received(received);
    }
    if (di >= 0) break;
    size_t keep = ur.len - write_len;
    if (keep > 0) memmove(ur.buf, ur.buf + write_len, keep);
    ur.len = keep;
    int rr = ur_refill(&ur);
    if (rr <= 0) {
      Update.abort();
      free(buf);
      ota_apply_state(OTA_STATE_FAILED, received, total_hint, target, "incomplete multipart body");
      ota_emit_state(OTA_STATE_FAILED);
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Incomplete multipart/form-data body");
    }
  }
  free(buf);

  if (received < 16) {
    Update.abort();
    ota_apply_state(OTA_STATE_FAILED, received, received, target, "firmware image too small");
    ota_emit_state(OTA_STATE_FAILED);
    return send_error(req, "400 Bad Request", "INVALID_IMAGE", "Firmware image is too small");
  }
  ota_apply_state(OTA_STATE_VERIFYING, received, received, target, nullptr);
  if (!Update.end(true)) {
    char es[64];
    snprintf(es, sizeof(es), "%s", Update.errorString());
    Update.abort();
    ota_apply_state(OTA_STATE_FAILED, received, received, target, es);
    ota_emit_state(OTA_STATE_FAILED);
    return send_error(req, "500 Internal Server Error", "OTA_WRITE_FAILED",
                      "Firmware verification failed", nullptr, es);
  }
  ota_apply_state(OTA_STATE_DONE, received, received, target, nullptr);
  ota_emit_state(OTA_STATE_DONE);
  reboot_schedule(1500);
  return ota_respond_json(req, "200 OK", true, 1500);
}

/* ---------------- WebSocket handlers ---------------- */

static void ws_handle_text_frame(const char *payload, size_t len) {
  cJSON *root = cJSON_ParseWithLength(payload, len);
  if (!root) return;
  if (cJSON_IsObject(root)) {
    cJSON *t = cJSON_GetObjectItemCaseSensitive(root, "type");
    if (cJSON_IsString(t) && strcmp(t->valuestring, "subscribe") == 0) {
      cJSON *rh = cJSON_GetObjectItemCaseSensitive(root, "rate_hz");
      if (cJSON_IsNumber(rh)) {
        double v = rh->valuedouble;
        if (v < 10.0) v = 10.0;
        if (v > 20.0) v = 20.0;
        long r = std::lround(v);
        if (r < 10) r = 10;
        if (r > 20) r = 20;
        s_ws_rate_hz = (uint16_t)r;
      }
      cJSON *ev = cJSON_GetObjectItemCaseSensitive(root, "events");
      if (cJSON_IsBool(ev)) s_ws_events_enabled = cJSON_IsTrue(ev);
    }
  }
  cJSON_Delete(root);
}

static esp_err_t ws_handler(httpd_req_t *req) {
  int fd = httpd_req_to_sockfd(req);
  bool is_ws = httpd_ws_get_fd_info(req->handle, fd) == HTTPD_WS_CLIENT_WEBSOCKET;
  if (req->method == HTTP_GET) {
    if (!is_ws) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "WebSocket upgrade required");
    }
    int fds[8];
    size_t nfds = 8;
    size_t ws_count = 0;
    if (httpd_get_client_list(req->handle, &nfds, fds) == ESP_OK) {
      for (size_t i = 0; i < nfds; ++i) {
        if (fds[i] >= 0 &&
            httpd_ws_get_fd_info(req->handle, fds[i]) == HTTPD_WS_CLIENT_WEBSOCKET) {
          ws_count++;
        }
      }
    }
    if (ws_count > kWsMaxClients) {
      ws_slot_register(fd, true);
      cJSON *root = cJSON_CreateObject();
      cJSON *err = root ? cJSON_CreateObject() : nullptr;
      if (root && err) {
        cJSON_AddStringToObject(err, "code", "WS_CLIENT_LIMIT");
        cJSON_AddStringToObject(err, "message", "Too many WebSocket clients");
        cJSON_AddItemToObject(root, "error", err);
      } else {
        cJSON_Delete(root);
        cJSON_Delete(err);
        root = nullptr;
      }
      // SDK already emitted 101 before invoking this handler; send an HTTP 503 body
      // best-effort and close the session so the client is rejected.
      json_respond(req, "503 Service Unavailable", root);
      httpd_sess_trigger_close(req->handle, fd);
      return ESP_OK;
    }
    ws_slot_register(fd, false);
    return ESP_OK;
  }

  httpd_ws_frame_t frame;
  memset(&frame, 0, sizeof(frame));
  esp_err_t r = httpd_ws_recv_frame(req, &frame, 0);
  if (r != ESP_OK) return ESP_FAIL;

  if (frame.type == HTTPD_WS_TYPE_PING) {
    uint8_t pbuf[128];
    if (frame.len > 125) {
      ws_slot_mark_rejected(fd);
      httpd_sess_trigger_close(req->handle, fd);
      return ESP_OK;
    }
    if (frame.len > 0) {
      frame.payload = pbuf;
      r = httpd_ws_recv_frame(req, &frame, sizeof(pbuf));
      if (r != ESP_OK) return ESP_FAIL;
    }
    frame.type = HTTPD_WS_TYPE_PONG;
    ws_send_frame_fd(fd, &frame, pdMS_TO_TICKS(1000));
    return ESP_OK;
  }

  if (frame.type == HTTPD_WS_TYPE_PONG) {
    if (frame.len > 0) {
      if (frame.len > 125) {
        ws_slot_mark_rejected(fd);
        httpd_sess_trigger_close(req->handle, fd);
        return ESP_OK;
      }
      uint8_t dummy[128];
      frame.payload = dummy;
      r = httpd_ws_recv_frame(req, &frame, sizeof(dummy));
      if (r != ESP_OK) return ESP_FAIL;
    }
    ws_slot_mark_pong(fd);
    return ESP_OK;
  }

  if (frame.type == HTTPD_WS_TYPE_CLOSE) {
    if (frame.len > 0 && frame.len <= 125) {
      uint8_t dummy[128];
      frame.payload = dummy;
      (void)httpd_ws_recv_frame(req, &frame, sizeof(dummy));
    }
    ws_slot_mark_rejected(fd);
    return ESP_OK;
  }

  if (frame.len > kWsMaxIncomingPayload) {
    ws_slot_mark_rejected(fd);
    httpd_sess_trigger_close(req->handle, fd);
    return ESP_OK;
  }
  if (frame.len == 0) return ESP_OK;

  uint8_t *payload = (uint8_t *)malloc(frame.len + 1);
  if (!payload) {
    ws_slot_mark_rejected(fd);
    httpd_sess_trigger_close(req->handle, fd);
    return ESP_OK;
  }
  frame.payload = payload;
  r = httpd_ws_recv_frame(req, &frame, frame.len);
  if (r != ESP_OK) {
    free(payload);
    return ESP_FAIL;
  }
  payload[frame.len] = 0;
  if (frame.type == HTTPD_WS_TYPE_TEXT) {
    ws_handle_text_frame((const char *)payload, frame.len);
  }
  free(payload);
  return ESP_OK;
}

static size_t ws_collect_fds(int *out, size_t max_out) {
  if (!s_server || !out || max_out == 0) return 0;
  int fds[8];
  size_t n = 8;
  if (httpd_get_client_list(s_server, &n, fds) != ESP_OK) return 0;
  size_t count = 0;
  for (size_t i = 0; i < n && count < max_out; ++i) {
    if (fds[i] >= 0 && httpd_ws_get_fd_info(s_server, fds[i]) == HTTPD_WS_CLIENT_WEBSOCKET) {
      out[count++] = fds[i];
    }
  }
  return count;
}

static void ws_broadcast_task(void *arg) {
  (void)arg;
  for (;;) {
    int64_t now = app_uptime_ms();
    uint16_t rate = s_ws_rate_hz;
    if (rate < 10) rate = 10;
    if (rate > 20) rate = 20;

    int fds[8];
    size_t nfds = ws_collect_fds(fds, 8);

    int cfds[8];
    bool chello[8];
    size_t cn = 0;
    portENTER_CRITICAL(&s_ws_slot_mux);
    for (int i = 0; i < kWsMaxSlots; ++i) {
      WsClientSlot &s = s_ws_slots[i];
      if (s.fd < 0) continue;
      bool present = false;
      for (size_t j = 0; j < nfds; ++j) {
        if (fds[j] == s.fd) {
          present = true;
          break;
        }
      }
      if (!present) s.fd = -1;
    }
    for (size_t j = 0; j < nfds; ++j) {
      int fd = fds[j];
      if (ws_slot_find_locked(fd)) continue;
      WsClientSlot *slot = nullptr;
      for (int i = 0; i < kWsMaxSlots; ++i) {
        if (s_ws_slots[i].fd < 0) {
          slot = &s_ws_slots[i];
          break;
        }
      }
      if (!slot) continue;
      memset(slot, 0, sizeof(*slot));
      slot->fd = fd;
      slot->rejected = false;
      slot->hello_sent = false;
      slot->last_ping_ms = now;
      slot->last_pong_ms = now;
      slot->missed_pings = 0;
    }
    for (int i = 0; i < kWsMaxSlots && cn < 8; ++i) {
      WsClientSlot &s = s_ws_slots[i];
      if (s.fd >= 0 && !s.rejected) {
        cfds[cn] = s.fd;
        chello[cn] = !s.hello_sent;
        cn++;
      }
    }
    portEXIT_CRITICAL(&s_ws_slot_mux);

    bool alive[8];
    for (size_t i = 0; i < cn; ++i) alive[i] = true;

    if (cn > 0) {
      bool any_hello = false;
      for (size_t i = 0; i < cn; ++i) {
        if (chello[i]) any_hello = true;
      }
      if (any_hello) {
        char *hello = build_hello_string(rate);
        if (hello) {
          for (size_t i = 0; i < cn; ++i) {
            if (!chello[i] || !alive[i]) continue;
            if (ws_send_text_fd(cfds[i], hello)) {
              portENTER_CRITICAL(&s_ws_slot_mux);
              WsClientSlot *s = ws_slot_find_locked(cfds[i]);
              if (s) s->hello_sent = true;
              portEXIT_CRITICAL(&s_ws_slot_mux);
            } else {
              alive[i] = false;
              ws_drop_client(cfds[i]);
            }
          }
          cJSON_free(hello);
        }
      }

      SensorSnapshot sn = snapshot_read();
      AppConfig cfg = config_snapshot();
      cJSON *tj = build_telemetry_json(sn, cfg, true);
      if (tj) {
        char *ts = cJSON_PrintUnformatted(tj);
        cJSON_Delete(tj);
        if (ts) {
          for (size_t i = 0; i < cn; ++i) {
            if (!alive[i]) continue;
            if (!ws_send_text_fd(cfds[i], ts)) {
              alive[i] = false;
              ws_drop_client(cfds[i]);
            }
          }
          cJSON_free(ts);
        }
      }
    }

    AppEvent evs[8];
    size_t cnt = 0;
    uint32_t newc = s_ws_event_cursor;
    event_log_read(s_ws_event_cursor, evs, 8, &cnt, &newc);
    s_ws_event_cursor = newc;
    if (cnt > 0 && s_ws_events_enabled && cn > 0) {
      for (size_t e = 0; e < cnt; ++e) {
        cJSON *ej = event_to_json(evs[e]);
        if (!ej) continue;
        char *es = cJSON_PrintUnformatted(ej);
        cJSON_Delete(ej);
        if (!es) continue;
        for (size_t i = 0; i < cn; ++i) {
          if (!alive[i]) continue;
          if (!ws_send_text_fd(cfds[i], es)) {
            alive[i] = false;
            ws_drop_client(cfds[i]);
          }
        }
        cJSON_free(es);
      }
    }

    for (size_t i = 0; i < cn; ++i) {
      if (!alive[i]) continue;
      int fd = cfds[i];
      bool skip = false, drop = false, send_ping = false;
      portENTER_CRITICAL(&s_ws_slot_mux);
      WsClientSlot *s = ws_slot_find_locked(fd);
      if (!s || s->rejected) {
        skip = true;
      } else if (now - s->last_ping_ms >= kWsPingIntervalMs) {
        if (s->missed_pings >= 3) {
          drop = true;
        } else {
          s->last_ping_ms = now;
          s->missed_pings++;
          send_ping = true;
        }
      }
      portEXIT_CRITICAL(&s_ws_slot_mux);
      if (skip) continue;
      if (drop) {
        alive[i] = false;
        ws_drop_client(fd);
        continue;
      }
      if (send_ping) {
        httpd_ws_frame_t pf;
        memset(&pf, 0, sizeof(pf));
        pf.type = HTTPD_WS_TYPE_PING;
        pf.final = true;
        pf.payload = nullptr;
        pf.len = 0;
        if (!ws_send_frame_fd(fd, &pf, pdMS_TO_TICKS(200))) {
          alive[i] = false;
          ws_drop_client(fd);
        }
      }
    }

    uint32_t period_ms = 1000u / rate;
    if (period_ms < 1) period_ms = 1;
    vTaskDelay(pdMS_TO_TICKS(period_ms));
  }
}

/* ---------------- /api/v1/status ---------------- */

static esp_err_t api_status_get(httpd_req_t *req) {
  SensorSnapshot sn = snapshot_read();
  AppConfig cfg = config_snapshot();
  NetworkStatus ns = network_status();
  OtaRuntime ota;
  ota_snapshot(&ota);
  const ProfileSpec *spec = profile_spec(sn.profile);

  cJSON *root = cJSON_CreateObject();
  if (!root) return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  cJSON_AddStringToObject(root, "api_version", "v1");
  cJSON_AddStringToObject(root, "product", WF_PRODUCT);
  cJSON_AddStringToObject(root, "idn", WF_IDN);
  cJSON_AddNumberToObject(root, "tft_theme", (double)tft_theme_normalize((int32_t)cfg.tft_theme));
  cJSON *themes = cJSON_AddArrayToObject(root, "tft_themes");
  if (themes) {
    for (uint8_t i = 0; i < TFT_THEME_COUNT; ++i) {
      cJSON_AddItemToArray(themes, cJSON_CreateString(tft_theme_name_zh(i)));
    }
  }
  cJSON_AddNumberToObject(root, "tft_lang", (double)tft_lang_normalize((int32_t)cfg.tft_lang));
  cJSON *langs = cJSON_AddArrayToObject(root, "tft_langs");
  if (langs) {
    static const char *const kLangNames[WF_TFT_LANG_COUNT] = {"中文", "English"};
    for (uint8_t i = 0; i < WF_TFT_LANG_COUNT; ++i) {
      cJSON_AddItemToArray(langs, cJSON_CreateString(kLangNames[i]));
    }
  }

  char ard[16], idf[16], chip[16];
  snprintf(ard, sizeof(ard), "%d.%d.%d", ESP_ARDUINO_VERSION_MAJOR, ESP_ARDUINO_VERSION_MINOR,
           ESP_ARDUINO_VERSION_PATCH);
  snprintf(idf, sizeof(idf), "%d.%d.%d", ESP_IDF_VERSION_MAJOR, ESP_IDF_VERSION_MINOR,
           ESP_IDF_VERSION_PATCH);
  esp_chip_info_t ci;
  memset(&ci, 0, sizeof(ci));
  esp_chip_info(&ci);
  snprintf(chip, sizeof(chip), "%s", chip_model_name(ci.model));

  cJSON *fw = cJSON_AddObjectToObject(root, "firmware");
  if (fw) {
    cJSON_AddStringToObject(fw, "version", WF_FIRMWARE_VERSION);
    cJSON_AddStringToObject(fw, "build", s_build_id);
    cJSON_AddStringToObject(fw, "arduino", ard);
    cJSON_AddStringToObject(fw, "idf", idf);
  }
  cJSON *dev = cJSON_AddObjectToObject(root, "device");
  if (dev) {
    cJSON_AddStringToObject(dev, "chip", chip);
    cJSON_AddNumberToObject(dev, "flash_bytes", (double)ESP.getFlashChipSize());
    cJSON_AddNumberToObject(dev, "psram_bytes", (double)ESP.getPsramSize());
    cJSON_AddNumberToObject(dev, "free_heap_bytes", (double)ESP.getFreeHeap());
    cJSON_AddNumberToObject(dev, "sketch_bytes", (double)ESP.getSketchSize());
  }

  cJSON *sm = cJSON_AddObjectToObject(root, "sampling");
  if (sm) {
    cJSON_AddStringToObject(sm, "profile", profile_name(sn.profile));
    cJSON_AddNumberToObject(sm, "target_hz", (double)spec->target_hz);
    cJSON_AddNumberToObject(sm, "measured_hz", (double)sn.rate_hz);
    cJSON_AddNumberToObject(sm, "i2c_hz", (double)sensors_bus_clock());
    cJSON_AddNumberToObject(sm, "avg", (double)spec->avg_samples);
    cJSON_AddNumberToObject(sm, "vshct_us", (double)ct_us_from_code(spec->ct_code));
    cJSON_AddNumberToObject(sm, "vbusct_us", (double)ct_us_from_code(spec->ct_code));
    cJSON_AddStringToObject(sm, "mode",
                            spec->mode_code == 5 ? "continuous_shunt" : "continuous_shunt_bus");
    cJSON *unlocked = cJSON_AddArrayToObject(sm, "unlocked_profiles");
    if (unlocked) {
      for (uint8_t i = 0; i < PROFILE_COUNT; ++i) {
        if (config_profile_unlocked(cfg, i)) {
          cJSON_AddItemToArray(unlocked, cJSON_CreateString(profile_name(i)));
        }
      }
    }
  }

  const char *mode_str = "OFF";
  if (ns.mode == WF_WIFI_STA) mode_str = "STA";
  else if (ns.mode == WF_WIFI_AP) mode_str = "AP";
  else if (ns.mode == WF_WIFI_AP_STA) mode_str = "AP_STA";
  const char *ssid = (ns.mode == WF_WIFI_AP) ? ns.ap_ssid : ns.ssid;
  if (ns.mode == WF_WIFI_OFF) ssid = "";
  cJSON *wj = cJSON_AddObjectToObject(root, "wifi");
  if (wj) {
    cJSON_AddStringToObject(wj, "mode", mode_str);
    cJSON_AddStringToObject(wj, "ssid", ssid);
    if (ns.rssi_valid) cJSON_AddNumberToObject(wj, "rssi_dbm", (double)ns.rssi_dbm);
    else cJSON_AddNullToObject(wj, "rssi_dbm");
    cJSON_AddStringToObject(wj, "ip", ns.ip);
    cJSON_AddStringToObject(wj, "mdns", ns.mdns);
    cJSON_AddBoolToObject(wj, "connected", ns.connected);
    add_nullable_string(wj, "auth", ns.auth);
    add_nullable_string(wj, "last_error", ns.last_error);
  }

  cJSON_AddNumberToObject(root, "uptime_ms", (double)app_uptime_ms());
  cJSON_AddNumberToObject(root, "millis_ms", (double)(uint32_t)millis());

  uint8_t fm = sn.fault_mask;
  cJSON *se = cJSON_AddObjectToObject(root, "sensors");
  if (se) {
    cJSON_AddBoolToObject(se, "ina3221_0x40", (fm & FAULT_INA_0X40) == 0);
    cJSON_AddBoolToObject(se, "ina3221_0x41", (fm & FAULT_INA_0X41) == 0);
    cJSON_AddBoolToObject(se, "tmp117_0x49", (fm & FAULT_TMP_CABLE_0X49) == 0);
    cJSON_AddBoolToObject(se, "tmp117_0x48", (fm & FAULT_TMP_BOARD_0X48) == 0);
    cJSON_AddBoolToObject(se, "fault", fm != 0);
  }
  cJSON *fan = cJSON_AddObjectToObject(root, "fan");
  if (fan) {
    cJSON_AddNumberToObject(fan, "mode", (double)cfg.fan_control_type);
    cJSON_AddBoolToObject(fan, "on", sn.fan_on != 0);
  }
  cJSON *alarm = cJSON_AddObjectToObject(root, "alarm");
  if (alarm) add_alarm_fields(alarm, sn);

  cJSON *oj = cJSON_AddObjectToObject(root, "ota");
  if (oj) {
    cJSON_AddStringToObject(oj, "state", ota_state_name(ota.state));
    cJSON_AddNumberToObject(oj, "received_bytes", (double)ota.received_bytes);
    cJSON_AddNumberToObject(oj, "total_bytes", (double)ota.total_bytes);
    add_nullable_string(oj, "last_error", ota.last_error);
  }

  cJSON *hj = cJSON_AddObjectToObject(root, "history");
  if (hj) {
    cJSON_AddNumberToObject(hj, "capacity_samples", (double)ring_capacity());
    cJSON_AddNumberToObject(hj, "retention_ms", (double)ring_retention_ms());
  }
  return json_respond(req, "200 OK", root);
}

/* ---------------- /api/v1/telemetry ---------------- */

static esp_err_t api_telemetry_get(httpd_req_t *req) {
  if (!bucket_allow(&s_rl_telemetry)) {
    return send_error(req, "429 Too Many Requests", "TOO_MANY_REQUESTS", "Rate limit exceeded");
  }
  SensorSnapshot sn = snapshot_read();
  if ((sn.fault_mask & 0x0F) == 0x0F) {
    return send_error(req, "503 Service Unavailable", "SENSOR_UNAVAILABLE",
                      "All sensors are unavailable");
  }
  AppConfig cfg = config_snapshot();
  cJSON *root = build_telemetry_json(sn, cfg, false);
  return json_respond(req, "200 OK", root);
}

/* ---------------- /api/v1/history ---------------- */

struct HistoryWriter {
  httpd_req_t *req;
  char *buf;
  size_t cap;
  size_t len;
  size_t total;
  bool ok;
};

static bool hs_flush(HistoryWriter *hw) {
  if (!hw->ok) return false;
  if (hw->len == 0) return true;
  esp_err_t r = httpd_resp_send_chunk(hw->req, hw->buf, (ssize_t)hw->len);
  hw->len = 0;
  if (r != ESP_OK) {
    hw->ok = false;
    return false;
  }
  return true;
}

static bool hs_append(HistoryWriter *hw, const char *s, size_t n) {
  if (!hw->ok || n == 0) return hw->ok;
  if (hw->len + n > hw->cap) {
    if (!hs_flush(hw)) return false;
  }
  if (n > hw->cap) {
    if (httpd_resp_send_chunk(hw->req, s, (ssize_t)n) != ESP_OK) {
      hw->ok = false;
      return false;
    }
    hw->total += n;
    return true;
  }
  memcpy(hw->buf + hw->len, s, n);
  hw->len += n;
  hw->total += n;
  return true;
}

static bool hs_append_str(HistoryWriter *hw, const char *s) {
  return hs_append(hw, s, strlen(s));
}

static cJSON *build_history_sample(const SensorSnapshot &sn, uint32_t seq,
                                   const SampleRecord &rec) {
  cJSON *o = cJSON_CreateObject();
  if (!o) return nullptr;
  cJSON_AddNumberToObject(o, "seq", (double)seq);
  cJSON_AddNumberToObject(o, "uptime_ms", (double)rec.t_ms);
  cJSON *arr = cJSON_AddArrayToObject(o, "channels");
  double total = 0.0;
  for (int ch = 0; ch < 6; ++ch) {
    bool valid = std::isfinite(rec.v[ch]) && std::isfinite(rec.i[ch]);
    double vraw = valid ? (double)rec.v[ch] : 0.0;
    double iraw = valid ? (double)rec.i[ch] : 0.0;
    if (valid) total += vraw * iraw;
    cJSON *co = cJSON_CreateObject();
    if (!co) {
      cJSON_Delete(o);
      return nullptr;
    }
    cJSON_AddNumberToObject(co, "ch", ch + 1);
    cJSON_AddNumberToObject(co, "v", round_to(vraw, 1000.0));
    cJSON_AddNumberToObject(co, "i", round_to(iraw, 1000.0));
    cJSON_AddNumberToObject(co, "p", round_to(vraw * iraw, 100.0));
    cJSON_AddBoolToObject(co, "valid", valid);
    cJSON_AddItemToArray(arr, co);
  }
  cJSON_AddNumberToObject(o, "total_power_w", round_to(total, 100.0));
  cJSON_AddNumberToObject(o, "cable_temp_c", round_to((double)sn.t_cable, 1000.0));
  cJSON_AddNumberToObject(o, "board_temp_c", round_to((double)sn.t_board, 1000.0));
  cJSON_AddBoolToObject(o, "sense_cut", sn.sense_cut != 0);
  return o;
}

/* 1 appended, 0 budget exceeded, -1 error. */
static int hs_append_sample(HistoryWriter *hw, uint32_t seq, const SampleRecord &rec,
                            const SensorSnapshot &snap, int count_so_far, uint32_t *out_t_ms) {
  cJSON *o = build_history_sample(snap, seq, rec);
  if (!o) return -1;
  char *s = cJSON_PrintUnformatted(o);
  cJSON_Delete(o);
  if (!s) return -1;
  size_t n = strlen(s);
  size_t extra = (count_so_far > 0) ? 1 : 0;
  int res = 0;
  if (hw->total + extra + n <= kHistoryBodyBudget) {
    if (extra) {
      if (!hs_append(hw, ",", 1)) {
        cJSON_free(s);
        return -1;
      }
    }
    if (!hs_append(hw, s, n)) {
      cJSON_free(s);
      return -1;
    }
    *out_t_ms = rec.t_ms;
    res = 1;
  }
  cJSON_free(s);
  return res;
}

static bool history_record_allowed(uint32_t seq, const SampleRecord &rec, bool has_from,
                                   int64_t from_ms, bool has_to, int64_t to_ms, bool has_since,
                                   uint32_t since_seq) {
  if (has_since && seq <= since_seq) return false;
  if (has_from && (int64_t)rec.t_ms < from_ms) return false;
  if (has_to && (int64_t)rec.t_ms > to_ms) return false;
  return true;
}

static esp_err_t api_history_get(httpd_req_t *req) {
  bool has_from = false, has_to = false, has_since = false;
  int64_t from_ms = 0, to_ms = 0, since_val = 0, limit = 1000;
  bool desc = false;

  size_t qlen = httpd_req_get_url_query_len(req);
  if (qlen > 0) {
    char qbuf[600];
    if (qlen >= sizeof(qbuf)) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Query string too long");
    }
    if (httpd_req_get_url_query_str(req, qbuf, sizeof(qbuf)) != ESP_OK) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid query string");
    }
    char val[48];
    esp_err_t qe = httpd_query_key_value(qbuf, "from_ms", val, sizeof(val));
    if (qe == ESP_OK) {
      if (!parse_i64_value(val, &from_ms)) {
        return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid from_ms");
      }
      has_from = true;
    } else if (qe != ESP_ERR_NOT_FOUND) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid query string");
    }
    qe = httpd_query_key_value(qbuf, "to_ms", val, sizeof(val));
    if (qe == ESP_OK) {
      if (!parse_i64_value(val, &to_ms)) {
        return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid to_ms");
      }
      has_to = true;
    } else if (qe != ESP_ERR_NOT_FOUND) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid query string");
    }
    qe = httpd_query_key_value(qbuf, "since_seq", val, sizeof(val));
    if (qe == ESP_OK) {
      if (!parse_i64_value(val, &since_val) || since_val < 0 || since_val > 4294967295LL) {
        return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid since_seq");
      }
      has_since = true;
    } else if (qe != ESP_ERR_NOT_FOUND) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid query string");
    }
    qe = httpd_query_key_value(qbuf, "limit", val, sizeof(val));
    if (qe == ESP_OK) {
      if (!parse_i64_value(val, &limit)) {
        return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid limit");
      }
      if (limit <= 0 || limit > 5000) {
        return send_error(req, "400 Bad Request", "LIMIT_EXCEEDED",
                          "limit must be between 1 and 5000");
      }
    } else if (qe != ESP_ERR_NOT_FOUND) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid query string");
    }
    qe = httpd_query_key_value(qbuf, "order", val, sizeof(val));
    if (qe == ESP_OK) {
      if (strcmp(val, "desc") == 0) desc = true;
      else if (strcmp(val, "asc") == 0) desc = false;
      else return send_error(req, "400 Bad Request", "BAD_REQUEST", "order must be asc or desc");
    } else if (qe != ESP_ERR_NOT_FOUND) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid query string");
    }
    qe = httpd_query_key_value(qbuf, "format", val, sizeof(val));
    if (qe == ESP_OK) {
      if (strcmp(val, "json") != 0) {
        return send_error(req, "400 Bad Request", "BAD_REQUEST", "Only format=json is supported");
      }
    } else if (qe != ESP_ERR_NOT_FOUND) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Invalid query string");
    }
  }

  if (has_from && has_to && from_ms > to_ms) {
    return send_error(req, "400 Bad Request", "INVALID_RANGE",
                      "from_ms must be less than or equal to to_ms");
  }
  if (!ring_available()) {
    return send_error(req, "503 Service Unavailable", "BUFFER_UNAVAILABLE",
                      "History buffer is unavailable");
  }
  if (!bucket_allow(&s_rl_history)) {
    return send_error(req, "429 Too Many Requests", "TOO_MANY_REQUESTS", "Rate limit exceeded");
  }

  SensorSnapshot snap = snapshot_read();
  uint32_t first = ring_first_seq();
  uint32_t newest = ring_newest_seq();
  bool ring_has = ring_count() > 0 && newest >= first;
  uint64_t range = ring_has ? ((uint64_t)newest - (uint64_t)first + 1ULL) : 0;
  uint32_t ring_oldest_t = 0, ring_newest_t = 0;
  if (ring_has) {
    SampleRecord r;
    if (ring_copy_by_seq(first, &r)) ring_oldest_t = r.t_ms;
    if (ring_copy_by_seq(newest, &r)) ring_newest_t = r.t_ms;
  }

  char *chunk = (char *)malloc(2048);
  if (!chunk) {
    return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  }
  httpd_resp_set_status(req, "200 OK");
  httpd_resp_set_type(req, kJsonType);
  HistoryWriter hw = {req, chunk, 2048, 0, 0, true};
  int count = 0;
  uint32_t min_t = 0, max_t = 0;
  bool truncated = false;
  uint32_t since_u = has_since ? (uint32_t)since_val : 0;
  size_t max_samples = kHistoryMaxSamples;
  if ((uint64_t)limit < (uint64_t)max_samples) max_samples = (size_t)limit;

  bool stream_ok = hs_append_str(&hw, "{\"samples\":[");
  uint32_t rec_t = 0;

  if (stream_ok && !desc && !has_from && !has_to && !has_since) {
    // No filters, ascending: return the most recent <= limit samples in ascending order.
    if (ring_has) {
      size_t desired = (range < (uint64_t)max_samples) ? (size_t)range : max_samples;
      uint32_t *seqs = desired ? (uint32_t *)malloc(desired * sizeof(uint32_t)) : nullptr;
      if (desired > 0 && !seqs) stream_ok = false;
      size_t collected = 0;
      if (stream_ok) {
        for (uint64_t i = 0; i < range && collected < desired; ++i) {
          uint32_t seq = (uint32_t)(newest - (uint32_t)i);
          SampleRecord rec;
          if (!ring_copy_by_seq(seq, &rec)) continue;
          seqs[collected++] = seq;
        }
      }
      if (stream_ok) {
        size_t fit = 0;
        size_t est = hw.total;
        for (size_t j = 0; j < collected; ++j) {
          SampleRecord rec;
          if (!ring_copy_by_seq(seqs[j], &rec)) break;
          cJSON *o = build_history_sample(snap, seqs[j], rec);
          if (!o) {
            stream_ok = false;
            break;
          }
          char *s = cJSON_PrintUnformatted(o);
          cJSON_Delete(o);
          if (!s) {
            stream_ok = false;
            break;
          }
          size_t n = strlen(s);
          cJSON_free(s);
          size_t extra = (j > 0) ? 1 : 0;
          if (est + extra + n > kHistoryBodyBudget) break;
          est += extra + n;
          fit = j + 1;
        }
        if (stream_ok) {
          if (fit < collected) truncated = true;
          if (range > (uint64_t)collected) truncated = true;
          for (size_t k = fit; k > 0; --k) {
            size_t idx = k - 1;
            SampleRecord rec;
            if (!ring_copy_by_seq(seqs[idx], &rec)) {
              stream_ok = false;
              break;
            }
            int res = hs_append_sample(&hw, seqs[idx], rec, snap, count, &rec_t);
            if (res != 1) {
              stream_ok = false;
              break;
            }
            if (count == 0) {
              min_t = max_t = rec_t;
            } else {
              if (rec_t < min_t) min_t = rec_t;
              if (rec_t > max_t) max_t = rec_t;
            }
            count++;
          }
        }
      }
      if (seqs) free(seqs);
    }
  } else if (stream_ok) {
    for (uint64_t i = 0; i < range; ++i) {
      uint32_t seq = desc ? (uint32_t)(newest - (uint32_t)i) : (uint32_t)(first + (uint32_t)i);
      SampleRecord rec;
      if (!ring_copy_by_seq(seq, &rec)) continue;
      if (!history_record_allowed(seq, rec, has_from, from_ms, has_to, to_ms, has_since, since_u)) {
        continue;
      }
      if ((size_t)count >= max_samples) {
        truncated = true;
        break;
      }
      int res = hs_append_sample(&hw, seq, rec, snap, count, &rec_t);
      if (res < 0) {
        stream_ok = false;
        break;
      }
      if (res == 0) {
        truncated = true;
        break;
      }
      if (count == 0) {
        min_t = max_t = rec_t;
      } else {
        if (rec_t < min_t) min_t = rec_t;
        if (rec_t > max_t) max_t = rec_t;
      }
      count++;
    }
  }

  if (stream_ok) {
    uint32_t out_oldest = (count > 0) ? min_t : (ring_has ? ring_oldest_t : 0);
    uint32_t out_newest = (count > 0) ? max_t : (ring_has ? ring_newest_t : 0);
    char tail[200];
    int tn = snprintf(tail, sizeof(tail),
                      "],\"count\":%d,\"truncated\":%s,\"oldest_uptime_ms\":%u,"
                      "\"newest_uptime_ms\":%u}",
                      count, truncated ? "true" : "false", (unsigned)out_oldest,
                      (unsigned)out_newest);
    if (tn <= 0 || (size_t)tn >= sizeof(tail)) stream_ok = false;
    else stream_ok = hs_append(&hw, tail, (size_t)tn);
  }
  if (stream_ok) stream_ok = hs_flush(&hw);
  if (stream_ok) {
    if (httpd_resp_send_chunk(req, nullptr, 0) != ESP_OK) stream_ok = false;
  }
  free(chunk);
  return stream_ok ? ESP_OK : ESP_FAIL;
}

/* ---------------- /api/v1/config ---------------- */

static bool is_legacy_numeric_key(const char *key) {
  for (size_t i = 0; i < WF_LEGACY_KEY_COUNT; ++i) {
    if (strcmp(key, config_legacy_key_name(i)) == 0) return true;
  }
  return false;
}

static void apply_legacy_value(AppConfig &c, const char *key, double v) {
  if (strcmp(key, "ScreenRotation") == 0) c.screen_rotation = (int32_t)std::lround(v);
  else if (strcmp(key, "ShuntResistance") == 0) c.shunt_resistance_mohm = (float)v;
  else if (strcmp(key, "CurrCorrectRate") == 0) c.curr_correct_rate = (float)v;
  else if (strcmp(key, "FanControlType") == 0) c.fan_control_type = (int32_t)std::lround(v);
  else if (strcmp(key, "FanOnTMP") == 0) c.fan_on_tmp = (float)v;
  else if (strcmp(key, "AlarmTMP") == 0) c.alarm_tmp = (float)v;
  else if (strcmp(key, "AlarmCurrent") == 0) c.alarm_current = (float)v;
  else if (strcmp(key, "AlarmTimeOut") == 0) c.alarm_timeout_s = (float)v;
  else if (strcmp(key, "ProtectionCurr") == 0) c.protection_curr = (float)v;
  else if (strcmp(key, "ProtectionTMP") == 0) c.protection_tmp = (float)v;
}

static esp_err_t send_validation_error(httpd_req_t *req, const char *field, const char *message) {
  return send_error(req, "422 Unprocessable Entity", "VALIDATION_FAILED", message, field, nullptr);
}

static esp_err_t send_wifi_error(httpd_req_t *req, const char *ec) {
  const char *detail = (ec && ec[0]) ? ec : nullptr;
  if (ec && strcmp(ec, "WIFI_AP_WINDOW_EXPIRED") == 0) {
    return send_error(req, "409 Conflict", "WIFI_AP_WINDOW_EXPIRED",
                      "Provisioning window is closed", nullptr, detail);
  }
  if (ec && strcmp(ec, "WIFI_STORAGE_FAILED") == 0) {
    return send_error(req, "503 Service Unavailable", "WIFI_STORAGE_FAILED",
                      "Failed to store WiFi credentials", nullptr, detail);
  }
  if (ec && strcmp(ec, "WIFI_SCAN_BUSY") == 0) {
    return send_error(req, "409 Conflict", "WIFI_SCAN_BUSY", "WiFi scan already in progress",
                      nullptr, detail);
  }
  if (ec && strcmp(ec, "VALIDATION_FAILED") == 0) {
    return send_error(req, "422 Unprocessable Entity", "VALIDATION_FAILED",
                      "WiFi credentials validation failed", nullptr, detail);
  }
  return send_error(req, "503 Service Unavailable", "WIFI_INTERNAL",
                    "WiFi credential submission failed", nullptr, detail);
}

static esp_err_t send_config_response(httpd_req_t *req, const char *status,
                                      const char *const *applied, size_t applied_n,
                                      bool pending_wifi) {
  AppConfig cur = config_snapshot();
  cJSON *root = cJSON_CreateObject();
  if (!root) return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  cJSON *co = build_config_obj(cur);
  if (!co) {
    cJSON_Delete(root);
    return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  }
  cJSON_AddItemToObject(root, "config", co);
  cJSON *arr = cJSON_AddArrayToObject(root, "applied");
  if (arr) {
    for (size_t i = 0; i < applied_n; ++i) {
      cJSON_AddItemToArray(arr, cJSON_CreateString(applied[i]));
    }
  }
  cJSON_AddArrayToObject(root, "rejected");
  if (pending_wifi) cJSON_AddStringToObject(root, "pending", "wifi_reconnect");
  return json_respond(req, status, root);
}

static esp_err_t api_config_get(httpd_req_t *req) {
  AppConfig cfg = config_snapshot();
  cJSON *root = cJSON_CreateObject();
  if (!root) return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  cJSON *co = build_config_obj(cfg);
  if (!co) {
    cJSON_Delete(root);
    return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  }
  cJSON_AddItemToObject(root, "config", co);
  return json_respond(req, "200 OK", root);
}

static esp_err_t api_config_put(httpd_req_t *req) {
  if (!bucket_allow(&s_rl_config_put)) {
    return send_error(req, "429 Too Many Requests", "TOO_MANY_REQUESTS", "Rate limit exceeded");
  }
  char *body = nullptr;
  if (!read_body_limited(req, kConfigBodyLimit, &body)) return ESP_OK;
  cJSON *root = cJSON_Parse(body);
  free(body);
  if (!root) {
    return send_error(req, "400 Bad Request", "INVALID_JSON", "Request body is not valid JSON");
  }
  if (!cJSON_IsObject(root)) {
    cJSON_Delete(root);
    return send_error(req, "400 Bad Request", "INVALID_JSON", "Request body must be a JSON object");
  }

  AppConfig cur = config_snapshot();
  AppConfig newcfg = cur;
  bool legacy_changed = false, ext_changed = false;
  bool has_wifi = false;
  char desired_ssid[33];
  char desired_pass[65];
  snprintf(desired_ssid, sizeof(desired_ssid), "%s", cur.wifi_ssid);
  snprintf(desired_pass, sizeof(desired_pass), "%s", cur.wifi_pass);
  const char *applied[32];
  size_t applied_n = 0;

  for (cJSON *it = root->child; it; it = it->next) {
    const char *key = it->string;
    if (!key) continue;
    if (is_legacy_numeric_key(key)) {
      if (!cJSON_IsNumber(it) || !config_valid_numeric_key(key, it->valuedouble)) {
        char field[24];
        char msg[96];
        snprintf(field, sizeof(field), "%s", key);
        snprintf(msg, sizeof(msg), "Invalid value for %s", field);
        cJSON_Delete(root);
        return send_validation_error(req, field, msg);
      }
      apply_legacy_value(newcfg, key, it->valuedouble);
      legacy_changed = true;
      if (applied_n < 32) applied[applied_n++] = it->string;
      continue;
    }
    if (strcmp(key, "tft_theme") == 0) {
      if (!cJSON_IsNumber(it) || !config_valid_numeric_key("tft_theme", it->valuedouble)) {
        cJSON_Delete(root);
        return send_validation_error(req, "tft_theme", "Invalid value for tft_theme");
      }
      newcfg.tft_theme = (uint8_t)std::lround(it->valuedouble);
      ext_changed = true;
      if (applied_n < 32) applied[applied_n++] = it->string;
      continue;
    }
    if (strcmp(key, "tft_lang") == 0) {
      if (!cJSON_IsNumber(it) || !config_valid_numeric_key("tft_lang", it->valuedouble)) {
        cJSON_Delete(root);
        return send_validation_error(req, "tft_lang", "Invalid value for tft_lang");
      }
      newcfg.tft_lang = (uint8_t)std::lround(it->valuedouble);
      ext_changed = true;
      if (applied_n < 32) applied[applied_n++] = it->string;
      continue;
    }
    if (strcmp(key, "sampling_profile") == 0) {
      if (!cJSON_IsString(it)) {
        cJSON_Delete(root);
        return send_validation_error(req, "sampling_profile",
                                     "sampling_profile must be a string");
      }
      int pid = profile_from_name(it->valuestring);
      if (pid < 0) {
        cJSON_Delete(root);
        return send_validation_error(req, "sampling_profile", "Unknown sampling_profile");
      }
      if (!config_profile_unlocked(newcfg, (uint8_t)pid)) {
        cJSON_Delete(root);
        return send_error(req, "409 Conflict", "PROFILE_LOCKED",
                          "Sampling profile is locked until 400 kHz I2C is verified");
      }
      newcfg.sample_profile = (uint8_t)pid;
      ext_changed = true;
      if (applied_n < 32) applied[applied_n++] = it->string;
      continue;
    }
    if (strcmp(key, "wifi_ssid") == 0) {
      if (!cJSON_IsString(it)) {
        cJSON_Delete(root);
        return send_validation_error(req, "wifi_ssid", "wifi_ssid must be a string");
      }
      size_t l = strlen(it->valuestring);
      if (l > 32) {
        cJSON_Delete(root);
        return send_validation_error(req, "wifi_ssid", "wifi_ssid exceeds 32 bytes");
      }
      snprintf(desired_ssid, sizeof(desired_ssid), "%s", it->valuestring);
      has_wifi = true;
      if (applied_n < 32) applied[applied_n++] = it->string;
      continue;
    }
    if (strcmp(key, "wifi_password") == 0) {
      if (!cJSON_IsString(it)) {
        cJSON_Delete(root);
        return send_validation_error(req, "wifi_password", "wifi_password must be a string");
      }
      size_t l = strlen(it->valuestring);
      if (!(l == 0 || (l >= 8 && l <= 63))) {
        cJSON_Delete(root);
        return send_validation_error(req, "wifi_password",
                                     "wifi_password must be empty or 8-63 bytes");
      }
      snprintf(desired_pass, sizeof(desired_pass), "%s", it->valuestring);
      has_wifi = true;
      if (applied_n < 32) applied[applied_n++] = it->string;
      continue;
    }
    if (strcmp(key, "ap_always") == 0 || strcmp(key, "ntp_enabled") == 0 ||
        strcmp(key, "mqtt_enabled") == 0) {
      if (!cJSON_IsBool(it)) {
        char field[24];
        char msg[96];
        snprintf(field, sizeof(field), "%s", key);
        snprintf(msg, sizeof(msg), "%s must be a boolean", field);
        cJSON_Delete(root);
        return send_validation_error(req, field, msg);
      }
      bool b = cJSON_IsTrue(it);
      if (strcmp(key, "ap_always") == 0) newcfg.ap_always = b;
      else if (strcmp(key, "ntp_enabled") == 0) newcfg.ntp_enabled = b;
      else newcfg.mqtt_enabled = b;
      ext_changed = true;
      if (applied_n < 32) applied[applied_n++] = it->string;
      continue;
    }
    // Unknown keys are ignored.
  }

  uint16_t flags = 0;
  if (legacy_changed) flags |= CFG_SAVE_LEGACY;
  if (ext_changed) flags |= CFG_SAVE_EXT;
  if (flags) flags |= CFG_NOTIFY_SENSOR;

  if (!has_wifi) {
    if (flags) {
      char err[96];
      err[0] = '\0';
      if (!housekeeping_request_config_save(newcfg, flags, 2000, err, sizeof(err))) {
        cJSON_Delete(root);
        return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR",
                          "Failed to save configuration", nullptr, err);
      }
    }
    esp_err_t r = send_config_response(req, "200 OK", applied, applied_n, false);
    cJSON_Delete(root);
    return r;
  }

  // Non-WiFi settings first (WiFi credentials are persisted by the network state machine).
  if (flags) {
    char err[96];
    err[0] = '\0';
    if (!housekeeping_request_config_save(newcfg, flags, 2000, err, sizeof(err))) {
      cJSON_Delete(root);
      return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR",
                        "Failed to save configuration", nullptr, err);
    }
  }
  char ec[32];
  ec[0] = '\0';
  bool ok = network_submit_credentials(desired_ssid, desired_pass, ec, sizeof(ec));
  if (!ok) {
    cJSON_Delete(root);
    return send_wifi_error(req, ec);
  }
  esp_err_t r = send_config_response(req, "202 Accepted", applied, applied_n, true);
  cJSON_Delete(root);
  return r;
}

/* ---------------- /api/v1/actions ---------------- */

static esp_err_t api_actions_post(httpd_req_t *req) {
  if (!bucket_allow(&s_rl_actions)) {
    return send_error(req, "429 Too Many Requests", "TOO_MANY_REQUESTS", "Rate limit exceeded");
  }
  char *body = nullptr;
  if (!read_body_limited(req, kActionsBodyLimit, &body)) return ESP_OK;
  cJSON *root = cJSON_Parse(body);
  free(body);
  if (!root) {
    return send_error(req, "400 Bad Request", "INVALID_JSON", "Request body is not valid JSON");
  }
  if (!cJSON_IsObject(root)) {
    cJSON_Delete(root);
    return send_error(req, "400 Bad Request", "BAD_REQUEST", "Request body must be a JSON object");
  }
  cJSON *aitem = cJSON_GetObjectItemCaseSensitive(root, "action");
  if (!cJSON_IsString(aitem) || strlen(aitem->valuestring) >= 48) {
    cJSON_Delete(root);
    return send_error(req, "400 Bad Request", "BAD_REQUEST", "action must be a string");
  }
  char action[48];
  snprintf(action, sizeof(action), "%s", aitem->valuestring);
  bool is_test_action = (strcmp(action, "warning_test") == 0 ||
                         strcmp(action, "protection_test") == 0);
  bool enable = false;
  if (is_test_action) {
    cJSON *eitem = cJSON_GetObjectItemCaseSensitive(root, "enable");
    if (!cJSON_IsBool(eitem)) {
      cJSON_Delete(root);
      return send_error(req, "400 Bad Request", "BAD_REQUEST",
                        "enable must be a boolean for test actions");
    }
    enable = cJSON_IsTrue(eitem);
  }
  cJSON_Delete(root);

  if (strcmp(action, "warning_test") == 0) {
    if (!sensor_cmd_send(enable ? SCMD_WARNING_TEST_ON : SCMD_WARNING_TEST_OFF)) {
      return send_error(req, "409 Conflict", "ACTION_BUSY", "Sensor command queue is busy");
    }
    vTaskDelay(pdMS_TO_TICKS(30));
  } else if (strcmp(action, "protection_test") == 0) {
    if (enable) {
      SensorSnapshot snap = snapshot_read();
      if (snap.state == STATE_PROTECTED) {
        return send_error(req, "409 Conflict", "PROTECTION_ACTIVE",
                          "Protection is already active");
      }
    }
    if (!sensor_cmd_send(enable ? SCMD_PROTECTION_TEST_ON : SCMD_PROTECTION_TEST_OFF)) {
      return send_error(req, "409 Conflict", "ACTION_BUSY", "Sensor command queue is busy");
    }
    vTaskDelay(pdMS_TO_TICKS(30));
  } else if (strcmp(action, "release_protection") == 0) {
    if (!sensor_cmd_send(SCMD_RELEASE_PROTECTION)) {
      return send_error(req, "409 Conflict", "ACTION_BUSY", "Sensor command queue is busy");
    }
    vTaskDelay(pdMS_TO_TICKS(30));
  } else if (strcmp(action, "reboot") == 0) {
    reboot_schedule(500);
  } else if (strcmp(action, "enter_provisioning") == 0) {
    network_cmd_provision();
  } else if (strcmp(action, "wifi_clear") == 0) {
    network_cmd_wifi_clear();
  } else {
    return send_error(req, "400 Bad Request", "UNKNOWN_ACTION", "Unknown action");
  }

  cJSON *resp = cJSON_CreateObject();
  if (!resp) return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  cJSON_AddStringToObject(resp, "action", action);
  if (is_test_action) cJSON_AddBoolToObject(resp, "enable", enable);
  cJSON_AddStringToObject(resp, "result", "ok");
  SensorSnapshot snap = snapshot_read();
  cJSON *al = cJSON_AddObjectToObject(resp, "alarm");
  if (al) add_alarm_fields(al, snap);
  return json_respond(req, "200 OK", resp);
}

/* ---------------- /api/v1/screenshot ---------------- */

static void put_u16le(uint8_t *p, uint16_t v) {
  p[0] = (uint8_t)(v & 0xFF);
  p[1] = (uint8_t)((v >> 8) & 0xFF);
}

static void put_u32le(uint8_t *p, uint32_t v) {
  p[0] = (uint8_t)(v & 0xFF);
  p[1] = (uint8_t)((v >> 8) & 0xFF);
  p[2] = (uint8_t)((v >> 16) & 0xFF);
  p[3] = (uint8_t)((v >> 24) & 0xFF);
}

static esp_err_t api_screenshot_get(httpd_req_t *req) {
  if (display_capture_is_busy()) {
    return send_error(req, "409 Conflict", "SCREENSHOT_BUSY",
                      "Screenshot capture already in progress");
  }
  uint16_t w = 0, h = 0;
  if (!display_capture_begin(&w, &h, 2000)) {
    return send_error(req, "503 Service Unavailable", "SCREENSHOT_FAILED",
                      "Display capture unavailable");
  }
  const uint32_t row_bytes = (uint32_t)w * 3u;
  const uint32_t stride = (row_bytes + 3u) & ~3u;
  if (stride != row_bytes || w == 0 || h == 0) {
    display_capture_end();
    return send_error(req, "503 Service Unavailable", "SCREENSHOT_FAILED",
                      "Unsupported display geometry");
  }
  const uint32_t img_size = stride * (uint32_t)h;
  uint8_t hdr[54];
  memset(hdr, 0, sizeof(hdr));
  hdr[0] = 'B';
  hdr[1] = 'M';
  put_u32le(hdr + 2, 54u + img_size);
  put_u32le(hdr + 10, 54u);
  put_u32le(hdr + 14, 40u);
  put_u32le(hdr + 18, (uint32_t)w);
  put_u32le(hdr + 22, (uint32_t)h);
  put_u16le(hdr + 26, 1u);
  put_u16le(hdr + 28, 24u);
  put_u32le(hdr + 30, 0u);
  put_u32le(hdr + 34, img_size);
  put_u32le(hdr + 38, 2835u);
  put_u32le(hdr + 42, 2835u);

  httpd_resp_set_type(req, "image/bmp");
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  httpd_resp_set_hdr(req, "Content-Disposition", "inline; filename=\"wingforce-tft.bmp\"");

  bool ok = (httpd_resp_send_chunk(req, (const char *)hdr, (ssize_t)sizeof(hdr)) == ESP_OK);
  if (ok) {
    for (;;) {
      const uint8_t *blk = nullptr;
      size_t len = 0;
      if (!display_capture_next(&blk, &len, 2500)) {
        ok = false;
        break;
      }
      if (len == 0) break;
      if ((len % row_bytes) != 0) {
        ok = false;
        break;
      }
      if (httpd_resp_send_chunk(req, (const char *)blk, (ssize_t)len) != ESP_OK) {
        ok = false;
        break;
      }
    }
  }
  display_capture_end();
  if (ok) {
    httpd_resp_send_chunk(req, nullptr, 0);
    return ESP_OK;
  }
  return ESP_FAIL;
}

/* ---------------- /api/v1/ota ---------------- */

static bool extract_multipart_boundary(const char *ct, char *out, size_t outn) {
  size_t clen = strlen(ct);
  const char *found = nullptr;
  for (size_t i = 0; i + 9 <= clen; ++i) {
    if (ci_match_at(ct + i, "boundary=")) {
      found = ct + i + 9;
      break;
    }
  }
  if (!found) return false;
  while (*found == ' ' || *found == '\t') ++found;
  bool quoted = false;
  if (*found == '"') {
    quoted = true;
    ++found;
  }
  size_t n = 0;
  while (*found) {
    char c = *found;
    if (quoted) {
      if (c == '"') break;
    } else {
      if (c == ';' || c == ' ' || c == '\t' || c == '\r' || c == '\n') break;
    }
    if ((unsigned char)c < 0x20 || (unsigned char)c == 0x7f) return false;
    if (n + 1 >= outn) return false;
    out[n++] = c;
    ++found;
  }
  out[n] = '\0';
  if (n == 0 || n > 70) return false;
  return true;
}

static esp_err_t api_ota_get(httpd_req_t *req) {
  return ota_respond_json(req, "200 OK", false, 0);
}

static esp_err_t api_ota_post(httpd_req_t *req) {
  char ct[192];
  size_t ctlen = httpd_req_get_hdr_value_len(req, "Content-Type");
  if (ctlen == 0 || ctlen >= sizeof(ct)) {
    return send_error(req, "415 Unsupported Media Type", "UNSUPPORTED_MEDIA_TYPE",
                      "Content-Type is required");
  }
  if (httpd_req_get_hdr_value_str(req, "Content-Type", ct, sizeof(ct)) != ESP_OK) {
    return send_error(req, "415 Unsupported Media Type", "UNSUPPORTED_MEDIA_TYPE",
                      "Content-Type is required");
  }
  bool is_octet = false, is_multipart = false;
  char boundary[80];
  boundary[0] = '\0';
  if (ci_token_match(ct, "application/octet-stream")) {
    is_octet = true;
  } else if (ci_token_match(ct, "multipart/form-data")) {
    is_multipart = true;
    if (!extract_multipart_boundary(ct, boundary, sizeof(boundary))) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST", "Missing multipart boundary");
    }
  } else {
    return send_error(req, "415 Unsupported Media Type", "UNSUPPORTED_MEDIA_TYPE",
                      "Unsupported Content-Type");
  }

  OtaRuntime st;
  ota_snapshot(&st);
  if (st.state == OTA_STATE_RECEIVING || st.state == OTA_STATE_VERIFYING ||
      st.state == OTA_STATE_DONE) {
    return send_error(req, "409 Conflict", "OTA_BUSY", "Another OTA upload is in progress");
  }

  if (is_octet) {
    if (req->content_len == 0) {
      return send_error(req, "400 Bad Request", "BAD_REQUEST",
                        "Content-Length is required for application/octet-stream");
    }
    if (req->content_len > kOtaMaxImageBytes) {
      return send_error(req, "413 Payload Too Large", "PAYLOAD_TOO_LARGE",
                        "Firmware exceeds maximum size");
    }
    if (req->content_len < 16) {
      return send_error(req, "400 Bad Request", "INVALID_IMAGE", "Firmware image is too small");
    }
    return ota_handle_octet(req, (uint32_t)req->content_len);
  }
  if (!is_multipart) {
    return send_error(req, "415 Unsupported Media Type", "UNSUPPORTED_MEDIA_TYPE",
                      "Unsupported Content-Type");
  }
  if (req->content_len == 0) {
    return send_error(req, "400 Bad Request", "BAD_REQUEST", "Request body is empty");
  }
  return ota_handle_multipart(req, boundary);
}

/* ---------------- /api/v1/wifi ---------------- */

static esp_err_t api_wifi_scan_get(httpd_req_t *req) {
  if (network_scan_busy()) {
    return send_error(req, "409 Conflict", "WIFI_SCAN_BUSY", "WiFi scan already in progress");
  }
  if (!bucket_allow(&s_rl_wifi_scan)) {
    return send_error(req, "429 Too Many Requests", "TOO_MANY_REQUESTS", "Rate limit exceeded");
  }
  WifiScanResult aps[20];
  memset(aps, 0, sizeof(aps));
  size_t count = 0;
  char ec[32];
  ec[0] = '\0';
  bool ok = network_wifi_scan_blocking(aps, 20, &count, ec, sizeof(ec), 12000);
  if (!ok) {
    if (strcmp(ec, "WIFI_SCAN_BUSY") == 0) {
      return send_error(req, "409 Conflict", "WIFI_SCAN_BUSY", "WiFi scan already in progress",
                        nullptr, ec);
    }
    return send_error(req, "503 Service Unavailable", "WIFI_SCAN_FAILED", "WiFi scan failed",
                      nullptr, ec[0] ? ec : nullptr);
  }
  if (count > 20) count = 20;
  cJSON *root = cJSON_CreateObject();
  if (!root) return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  cJSON *arr = cJSON_AddArrayToObject(root, "aps");
  if (arr) {
    for (size_t i = 0; i < count; ++i) {
      cJSON *ao = cJSON_CreateObject();
      if (!ao) continue;
      const char *auth = network_auth_name(aps[i].auth_code);
      if (!auth) auth = "OPEN";
      cJSON_AddStringToObject(ao, "ssid", aps[i].ssid);
      cJSON_AddNumberToObject(ao, "rssi_dbm", (double)aps[i].rssi);
      cJSON_AddStringToObject(ao, "auth", auth);
      cJSON_AddBoolToObject(ao, "hidden", aps[i].hidden);
      cJSON_AddNumberToObject(ao, "channel", (double)aps[i].channel);
      cJSON_AddItemToArray(arr, ao);
    }
  }
  cJSON_AddNumberToObject(root, "scanned_at_ms", (double)app_uptime_ms());
  return json_respond(req, "200 OK", root);
}

static esp_err_t api_wifi_post(httpd_req_t *req) {
  char *body = nullptr;
  if (!read_body_limited(req, kWifiBodyLimit, &body)) return ESP_OK;
  cJSON *root = cJSON_Parse(body);
  free(body);
  if (!root) {
    return send_error(req, "400 Bad Request", "INVALID_JSON", "Request body is not valid JSON");
  }
  if (!cJSON_IsObject(root)) {
    cJSON_Delete(root);
    return send_error(req, "400 Bad Request", "BAD_REQUEST", "Request body must be a JSON object");
  }
  cJSON *ssid_item = cJSON_GetObjectItemCaseSensitive(root, "ssid");
  cJSON *pass_item = cJSON_GetObjectItemCaseSensitive(root, "password");
  if (!cJSON_IsString(ssid_item) || !cJSON_IsString(pass_item)) {
    cJSON_Delete(root);
    return send_error(req, "400 Bad Request", "BAD_REQUEST", "ssid and password must be strings");
  }
  const char *ssid = ssid_item->valuestring;
  const char *pass = pass_item->valuestring;
  size_t sl = strlen(ssid);
  size_t pl = strlen(pass);
  if (sl < 1 || sl > 32) {
    cJSON_Delete(root);
    return send_validation_error(req, "ssid", "ssid must be 1-32 bytes");
  }
  if (!(pl == 0 || (pl >= 8 && pl <= 63))) {
    cJSON_Delete(root);
    return send_validation_error(req, "password", "password must be empty or 8-63 bytes");
  }
  char ec[32];
  ec[0] = '\0';
  bool ok = network_submit_credentials(ssid, pass, ec, sizeof(ec));
  if (!ok) {
    cJSON_Delete(root);
    return send_wifi_error(req, ec);
  }
  cJSON *resp = cJSON_CreateObject();
  if (!resp) {
    cJSON_Delete(root);
    return send_error(req, "500 Internal Server Error", "INTERNAL_ERROR", "Out of memory");
  }
  cJSON_AddStringToObject(resp, "pending", "wifi_reconnect");
  cJSON_AddStringToObject(resp, "ssid", ssid);
  cJSON_Delete(root);
  return json_respond(req, "202 Accepted", resp);
}

/* ---------------- static assets / fallback ---------------- */

static const char *const kApiPaths[] = {
    "/api/v1/status", "/api/v1/telemetry", "/api/v1/history", "/api/v1/config",
    "/api/v1/actions", "/api/v1/ota", "/api/v1/ws", "/api/v1/wifi/scan", "/api/v1/wifi"};

static bool is_known_api_path(const char *p) {
  for (size_t i = 0; i < sizeof(kApiPaths) / sizeof(kApiPaths[0]); ++i) {
    if (strcmp(p, kApiPaths[i]) == 0) return true;
  }
  return false;
}

static const WebAsset *find_web_asset(const char *path) {
  for (unsigned int i = 0; i < web_asset_count; ++i) {
    if (strcmp(web_assets[i].path, path) == 0) return &web_assets[i];
  }
  return nullptr;
}

static esp_err_t api_static_or_error_handler(httpd_req_t *req) {
  char path[HTTPD_MAX_URI_LEN + 1];
  size_t i = 0;
  for (; req->uri[i] && req->uri[i] != '?' && i < HTTPD_MAX_URI_LEN; ++i) path[i] = req->uri[i];
  path[i] = '\0';

  if (is_known_api_path(path)) {
    return send_error(req, "405 Method Not Allowed", "METHOD_NOT_ALLOWED",
                      "Method not allowed for this endpoint");
  }
  const WebAsset *asset = find_web_asset(path);
  if (!asset) {
    return send_error(req, "404 Not Found", "NOT_FOUND", "Path not found");
  }
  bool get_or_head = (req->method == HTTP_GET || req->method == HTTP_HEAD);
  if (!get_or_head) {
    return send_error(req, "405 Method Not Allowed", "METHOD_NOT_ALLOWED",
                      "Method not allowed for static resources");
  }
  httpd_resp_set_status(req, "200 OK");
  httpd_resp_set_type(req, asset->content_type);
  httpd_resp_set_hdr(req, "Cache-Control", "no-cache");
  if (req->method == HTTP_HEAD) {
    return httpd_resp_send(req, nullptr, (ssize_t)asset->len);
  }
  return httpd_resp_send(req, (const char *)asset->data, (ssize_t)asset->len);
}

static esp_err_t http_core_error_handler(httpd_req_t *req, httpd_err_code_t error) {
  const char *status = "500 Internal Server Error";
  const char *code = "INTERNAL_ERROR";
  const char *msg = "Internal server error";
  switch (error) {
    case HTTPD_400_BAD_REQUEST:
      status = "400 Bad Request"; code = "BAD_REQUEST"; msg = "Malformed request"; break;
    case HTTPD_401_UNAUTHORIZED:
      status = "401 Unauthorized"; code = "UNAUTHORIZED"; msg = "Unauthorized"; break;
    case HTTPD_403_FORBIDDEN:
      status = "403 Forbidden"; code = "FORBIDDEN"; msg = "Forbidden"; break;
    case HTTPD_404_NOT_FOUND:
      status = "404 Not Found"; code = "NOT_FOUND"; msg = "Path not found"; break;
    case HTTPD_405_METHOD_NOT_ALLOWED:
      status = "405 Method Not Allowed"; code = "METHOD_NOT_ALLOWED"; msg = "Method not allowed"; break;
    case HTTPD_408_REQ_TIMEOUT:
      status = "408 Request Timeout"; code = "REQUEST_TIMEOUT"; msg = "Request timed out"; break;
    case HTTPD_411_LENGTH_REQUIRED:
      status = "411 Length Required"; code = "LENGTH_REQUIRED"; msg = "Length required"; break;
    case HTTPD_414_URI_TOO_LONG:
      status = "414 URI Too Long"; code = "URI_TOO_LONG"; msg = "URI too long"; break;
    case HTTPD_431_REQ_HDR_FIELDS_TOO_LARGE:
      status = "431 Request Header Fields Too Large";
      code = "REQUEST_HEADER_FIELDS_TOO_LARGE";
      msg = "Request headers too large";
      break;
    case HTTPD_501_METHOD_NOT_IMPLEMENTED:
      status = "501 Not Implemented"; code = "NOT_IMPLEMENTED"; msg = "Method not implemented"; break;
    case HTTPD_505_VERSION_NOT_SUPPORTED:
      status = "505 Version Not Supported"; code = "VERSION_NOT_SUPPORTED";
      msg = "HTTP version not supported"; break;
    case HTTPD_500_INTERNAL_SERVER_ERROR:
    default:
      break;
  }
  esp_err_t ret = send_error(req, status, code, msg);
  if (error == HTTPD_404_NOT_FOUND || error == HTTPD_405_METHOD_NOT_ALLOWED) {
    return ret == ESP_OK ? ESP_OK : ESP_FAIL;
  }
  return ESP_FAIL;
}

/* ---------------- registration ---------------- */

static esp_err_t register_uri(const char *uri, httpd_method_t method,
                              esp_err_t (*handler)(httpd_req_t *), bool is_ws = false,
                              bool control_frames = false) {
  httpd_uri_t h;
  memset(&h, 0, sizeof(h));
  h.uri = uri;
  h.method = method;
  h.handler = handler;
  h.user_ctx = nullptr;
  h.is_websocket = is_ws;
  h.handle_ws_control_frames = control_frames;
  h.supported_subprotocol = nullptr;
  esp_err_t err = httpd_register_uri_handler(s_server, &h);
  if (err != ESP_OK) {
    ESP_LOGE("http_api", "register %s failed: %d", uri, (int)err);
  }
  return err;
}

void http_api_start() {
  if (s_server) return;

  make_build_id(s_build_id, sizeof(s_build_id));

  memset(&s_ota, 0, sizeof(s_ota));
  s_ota.state = OTA_STATE_IDLE;
  ota_next_target_label(s_ota.target_partition, sizeof(s_ota.target_partition));

  for (int i = 0; i < kWsMaxSlots; ++i) {
    memset(&s_ws_slots[i], 0, sizeof(s_ws_slots[i]));
    s_ws_slots[i].fd = -1;
  }
  uint16_t configured_rate = config_snapshot().ws_rate_hz;
  if (configured_rate < 10 || configured_rate > 20) configured_rate = 10;
  s_ws_rate_hz = configured_rate;
  s_ws_events_enabled = true;
  s_ws_event_cursor = event_log_latest_seq();
  if (!s_ws_send_mux) s_ws_send_mux = xSemaphoreCreateMutex();

  bucket_init(&s_rl_telemetry, 10.0, 2.0);
  bucket_init(&s_rl_history, 8.0, 2.0);
  bucket_init(&s_rl_config_put, 8.0, 1.0);
  bucket_init(&s_rl_actions, 8.0, 2.0);
  bucket_init(&s_rl_wifi_scan, 1.0, 0.2);

  httpd_config_t config;
  memset(&config, 0, sizeof(config));
  config.task_priority = 3;
  config.stack_size = 8192;
  config.core_id = 0;
  config.server_port = 80;
  config.ctrl_port = 32768;
  config.max_open_sockets = 8;
  config.max_uri_handlers = 20;
  config.max_resp_headers = 8;
  config.backlog_conn = 5;
  config.lru_purge_enable = true;
  config.recv_wait_timeout = 5;
  config.send_wait_timeout = 10;
  config.uri_match_fn = httpd_uri_match_wildcard;

  esp_err_t err = httpd_start(&s_server, &config);
  if (err != ESP_OK) {
    s_server = nullptr;
    ESP_LOGE("http_api", "httpd_start failed: %d", (int)err);
    return;
  }

  // Exact API handlers must be registered before the wildcard "/*" handler.
  register_uri("/api/v1/status", HTTP_GET, api_status_get);
  register_uri("/api/v1/telemetry", HTTP_GET, api_telemetry_get);
  register_uri("/api/v1/history", HTTP_GET, api_history_get);
  register_uri("/api/v1/config", HTTP_GET, api_config_get);
  register_uri("/api/v1/config", HTTP_PUT, api_config_put);
  register_uri("/api/v1/actions", HTTP_POST, api_actions_post);
  register_uri("/api/v1/ota", HTTP_GET, api_ota_get);
  register_uri("/api/v1/ota", HTTP_POST, api_ota_post);
  register_uri("/api/v1/ws", HTTP_GET, ws_handler, true, true);
  register_uri("/api/v1/wifi/scan", HTTP_GET, api_wifi_scan_get);
  register_uri("/api/v1/wifi", HTTP_POST, api_wifi_post);
  register_uri("/api/v1/screenshot", HTTP_GET, api_screenshot_get);

  // Wildcard fallback for static assets and uniform JSON 404/405 responses.
  register_uri("/*", HTTP_GET, api_static_or_error_handler);
  register_uri("/*", HTTP_HEAD, api_static_or_error_handler);
  register_uri("/*", HTTP_POST, api_static_or_error_handler);
  register_uri("/*", HTTP_PUT, api_static_or_error_handler);
  register_uri("/*", HTTP_DELETE, api_static_or_error_handler);

  for (int e = 0; e < (int)HTTPD_ERR_CODE_MAX; ++e) {
    httpd_register_err_handler(s_server, (httpd_err_code_t)e, http_core_error_handler);
  }

  if (s_ws_send_mux) {
    xTaskCreatePinnedToCore(ws_broadcast_task, "ws_broadcast", 4096, nullptr, 1, &s_ws_task, 0);
  }
}
