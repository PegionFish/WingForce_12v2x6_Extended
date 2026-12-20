#include "config.h"

#include <Preferences.h>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <esp_mac.h>
#include <esp_err.h>

static const char *const kLegacyKeys[WF_LEGACY_KEY_COUNT] = {
    "ScreenRotation",   "ShuntResistance", "CurrCorrectRate", "FanControlType",
    "FanOnTMP",         "AlarmTMP",        "AlarmCurrent",    "AlarmTimeOut",
    "ProtectionCurr",   "ProtectionTMP",
};

static portMUX_TYPE s_cfg_mux = portMUX_INITIALIZER_UNLOCKED;
static AppConfig s_cfg;

static void set_legacy_defaults(AppConfig &c) {
  c.screen_rotation = 1;
  c.shunt_resistance_mohm = 2.0f;
  c.curr_correct_rate = 0.95f;
  c.fan_control_type = 0;
  c.fan_on_tmp = 45.0f;
  c.alarm_tmp = 85.0f;
  c.alarm_current = 12.0f;
  c.alarm_timeout_s = 120.0f;
  c.protection_curr = 15.0f;
  c.protection_tmp = 100.0f;
}

static void set_ext_defaults(AppConfig &c) {
  c.sample_profile = PROFILE_BALANCED;
  c.tft_theme = 0;
  c.tft_lang = 0;
  c.wifi_ssid[0] = '\0';
  c.wifi_pass[0] = '\0';
  c.wifi_valid = false;
  c.wifi_configured = false;
  c.ap_always = false;
  c.ntp_enabled = false;
  c.mqtt_enabled = false;
  c.i2c400_verified = false;
  c.hist_cap = 0;
  c.ws_rate_hz = 10;
  c.prov_fail = 0;
  c.mdns_name[0] = '\0';
  c.config_fault = false;
}

static void compute_mdns_name(AppConfig &c) {
  uint8_t mac[6] = {0};
  if (esp_read_mac(mac, ESP_MAC_WIFI_STA) == ESP_OK) {
    snprintf(c.mdns_name, sizeof(c.mdns_name), "wingforce-%02x%02x", mac[4], mac[5]);
  } else {
    snprintf(c.mdns_name, sizeof(c.mdns_name), "wingforce-xxxx");
  }
}

static void load_legacy(AppConfig &c) {
  Preferences p;
  if (!p.begin(WF_LEGACY_NS, false)) {
    c.config_fault = true;
    return;
  }
  bool wrote = false;
  if (p.isKey("ScreenRotation")) c.screen_rotation = p.getInt("ScreenRotation", c.screen_rotation);
  else { p.putInt("ScreenRotation", c.screen_rotation); wrote = true; }

  if (p.isKey("ShuntResistance")) c.shunt_resistance_mohm = p.getFloat("ShuntResistance", c.shunt_resistance_mohm);
  else { p.putFloat("ShuntResistance", c.shunt_resistance_mohm); wrote = true; }

  if (p.isKey("CurrCorrectRate")) c.curr_correct_rate = p.getFloat("CurrCorrectRate", c.curr_correct_rate);
  else { p.putFloat("CurrCorrectRate", c.curr_correct_rate); wrote = true; }

  if (p.isKey("FanControlType")) c.fan_control_type = p.getInt("FanControlType", c.fan_control_type);
  else { p.putInt("FanControlType", c.fan_control_type); wrote = true; }

  if (p.isKey("FanOnTMP")) c.fan_on_tmp = p.getFloat("FanOnTMP", c.fan_on_tmp);
  else { p.putFloat("FanOnTMP", c.fan_on_tmp); wrote = true; }

  if (p.isKey("AlarmTMP")) c.alarm_tmp = p.getFloat("AlarmTMP", c.alarm_tmp);
  else { p.putFloat("AlarmTMP", c.alarm_tmp); wrote = true; }

  if (p.isKey("AlarmCurrent")) c.alarm_current = p.getFloat("AlarmCurrent", c.alarm_current);
  else { p.putFloat("AlarmCurrent", c.alarm_current); wrote = true; }

  if (p.isKey("AlarmTimeOut")) c.alarm_timeout_s = p.getFloat("AlarmTimeOut", c.alarm_timeout_s);
  else { p.putFloat("AlarmTimeOut", c.alarm_timeout_s); wrote = true; }

  if (p.isKey("ProtectionCurr")) c.protection_curr = p.getFloat("ProtectionCurr", c.protection_curr);
  else { p.putFloat("ProtectionCurr", c.protection_curr); wrote = true; }

  if (p.isKey("ProtectionTMP")) c.protection_tmp = p.getFloat("ProtectionTMP", c.protection_tmp);
  else { p.putFloat("ProtectionTMP", c.protection_tmp); wrote = true; }

  p.end();
  (void)wrote;
}

static void load_ext(AppConfig &c) {
  Preferences p;
  if (!p.begin(WF_EXT_NS, false)) {
    return;
  }
  if (p.isKey("schema_ver")) (void)p.getInt("schema_ver", 1);
  if (p.isKey("sample_prof")) {
    int v = p.getInt("sample_prof", (int)PROFILE_BALANCED);
    if (v >= 0 && v < PROFILE_COUNT) c.sample_profile = (uint8_t)v;
  }
  if (p.isKey("tft_theme")) {
    int v = p.getInt("tft_theme", 0);
    if (v >= 0 && v < WF_TFT_THEME_COUNT) c.tft_theme = (uint8_t)v;
  }
  if (p.isKey("tft_lang")) {
    int v = p.getInt("tft_lang", 0);
    if (v >= 0 && v < WF_TFT_LANG_COUNT) c.tft_lang = (uint8_t)v;
  }
  if (p.isKey("wifi_ssid")) {
    String s = p.getString("wifi_ssid", "");
    snprintf(c.wifi_ssid, sizeof(c.wifi_ssid), "%s", s.c_str());
  }
  if (p.isKey("wifi_pass")) {
    String s = p.getString("wifi_pass", "");
    snprintf(c.wifi_pass, sizeof(c.wifi_pass), "%s", s.c_str());
  }
  if (p.isKey("wifi_valid")) c.wifi_valid = p.getBool("wifi_valid", false);
  if (p.isKey("ap_always")) c.ap_always = p.getBool("ap_always", false);
  if (p.isKey("mdns_name")) {
    String s = p.getString("mdns_name", "");
    snprintf(c.mdns_name, sizeof(c.mdns_name), "%s", s.c_str());
  }
  if (p.isKey("ntp_enable")) c.ntp_enabled = p.getBool("ntp_enable", false);
  if (p.isKey("mqtt_enable")) c.mqtt_enabled = p.getBool("mqtt_enable", false);
  if (p.isKey("hist_cap")) c.hist_cap = (uint32_t)p.getInt("hist_cap", 0);
  if (p.isKey("ws_rate")) c.ws_rate_hz = (uint16_t)p.getInt("ws_rate", 10);
  if (p.isKey("i2c400_ok")) c.i2c400_verified = p.getBool("i2c400_ok", false);
  if (p.isKey("prov_fail")) c.prov_fail = p.getInt("prov_fail", 0);

  p.end();
  c.wifi_configured = c.wifi_ssid[0] != '\0';
  if (c.ws_rate_hz < 10 || c.ws_rate_hz > 20) c.ws_rate_hz = 10;
}

void config_init() {
  AppConfig c;
  memset(&c, 0, sizeof(c));
  set_legacy_defaults(c);
  set_ext_defaults(c);
  load_legacy(c);
  load_ext(c);
  if (c.mdns_name[0] == '\0') compute_mdns_name(c);
  if (!config_profile_unlocked(c, c.sample_profile)) c.sample_profile = PROFILE_BALANCED;
  config_commit_ram(c);
}

AppConfig config_snapshot() {
  AppConfig out;
  portENTER_CRITICAL(&s_cfg_mux);
  out = s_cfg;
  portEXIT_CRITICAL(&s_cfg_mux);
  return out;
}

void config_commit_ram(const AppConfig &cfg) {
  portENTER_CRITICAL(&s_cfg_mux);
  s_cfg = cfg;
  portEXIT_CRITICAL(&s_cfg_mux);
}

bool config_persist_legacy(const AppConfig &cfg, char *err, size_t errlen) {
  Preferences p;
  if (!p.begin(WF_LEGACY_NS, false)) {
    if (err && errlen) snprintf(err, errlen, "NVS begin failed for %s", WF_LEGACY_NS);
    return false;
  }
  p.putInt("ScreenRotation", cfg.screen_rotation);
  p.putFloat("ShuntResistance", cfg.shunt_resistance_mohm);
  p.putFloat("CurrCorrectRate", cfg.curr_correct_rate);
  p.putInt("FanControlType", cfg.fan_control_type);
  p.putFloat("FanOnTMP", cfg.fan_on_tmp);
  p.putFloat("AlarmTMP", cfg.alarm_tmp);
  p.putFloat("AlarmCurrent", cfg.alarm_current);
  p.putFloat("AlarmTimeOut", cfg.alarm_timeout_s);
  p.putFloat("ProtectionCurr", cfg.protection_curr);
  p.putFloat("ProtectionTMP", cfg.protection_tmp);
  p.end();
  return true;
}

bool config_persist_ext(const AppConfig &cfg, char *err, size_t errlen) {
  Preferences p;
  if (!p.begin(WF_EXT_NS, false)) {
    if (err && errlen) snprintf(err, errlen, "NVS begin failed for %s", WF_EXT_NS);
    return false;
  }
  p.putInt("schema_ver", 1);
  p.putInt("sample_prof", (int)cfg.sample_profile);
  p.putInt("tft_theme", (int)cfg.tft_theme);
  p.putInt("tft_lang", (int)cfg.tft_lang);
  p.putString("wifi_ssid", cfg.wifi_ssid);
  p.putString("wifi_pass", cfg.wifi_pass);
  p.putBool("wifi_valid", cfg.wifi_valid);
  p.putBool("ap_always", cfg.ap_always);
  p.putString("mdns_name", cfg.mdns_name);
  p.putBool("ntp_enable", cfg.ntp_enabled);
  p.putBool("mqtt_enable", cfg.mqtt_enabled);
  p.putInt("hist_cap", (int)cfg.hist_cap);
  p.putInt("ws_rate", (int)cfg.ws_rate_hz);
  p.putBool("i2c400_ok", cfg.i2c400_verified);
  p.putInt("prov_fail", cfg.prov_fail);
  p.end();
  return true;
}

static bool is_integral(double v) {
  return std::isfinite(v) && std::fabs(v - (double)(long long)v) < 1e-9;
}

bool config_valid_numeric_key(const char *key, double v) {
  if (!key || !std::isfinite(v)) return false;
  if (!strcmp(key, "ScreenRotation")) return is_integral(v) && v >= 0 && v <= 3;
  if (!strcmp(key, "ShuntResistance")) return v >= 0.5 && v <= 10.0;
  if (!strcmp(key, "CurrCorrectRate")) return v >= 0.5 && v <= 2.0;
  if (!strcmp(key, "FanControlType")) return is_integral(v) && v >= 0 && v <= 2;
  if (!strcmp(key, "FanOnTMP")) return v >= 0 && v <= 100;
  if (!strcmp(key, "AlarmTMP")) return v >= 0 && v <= 150;
  if (!strcmp(key, "AlarmCurrent")) return v >= 0 && v <= 100;
  if (!strcmp(key, "AlarmTimeOut")) return (v == -1.0) || (v >= 0 && v <= 86400);
  if (!strcmp(key, "ProtectionCurr")) return v >= 0 && v <= 100;
  if (!strcmp(key, "ProtectionTMP")) return v >= 0 && v <= 150;
  if (!strcmp(key, "tft_theme")) return is_integral(v) && v >= 0 && v <= (WF_TFT_THEME_COUNT - 1);
  if (!strcmp(key, "tft_lang")) return is_integral(v) && v >= 0 && v <= (WF_TFT_LANG_COUNT - 1);
  return false;
}

bool config_profile_unlocked(const AppConfig &cfg, uint8_t profile) {
  if (profile >= PROFILE_COUNT) return false;
  if (profile == PROFILE_PERFORMANCE || profile == PROFILE_EXPERIMENTAL) {
    return cfg.i2c400_verified;
  }
  return true;
}

const char *config_legacy_key_name(size_t index) {
  return index < WF_LEGACY_KEY_COUNT ? kLegacyKeys[index] : "";
}
