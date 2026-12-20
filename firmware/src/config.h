#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "board.h"

#define WF_TFT_THEME_COUNT 6
#define WF_TFT_LANG_COUNT 2

struct AppConfig {
  int32_t screen_rotation;
  float shunt_resistance_mohm;
  float curr_correct_rate;
  int32_t fan_control_type;
  float fan_on_tmp;
  float alarm_tmp;
  float alarm_current;
  float alarm_timeout_s;
  float protection_curr;
  float protection_tmp;

  uint8_t sample_profile;
  uint8_t tft_theme;
  uint8_t tft_lang;
  char wifi_ssid[33];
  char wifi_pass[65];
  bool wifi_valid;
  bool wifi_configured;
  bool ap_always;
  bool ntp_enabled;
  bool mqtt_enabled;
  bool i2c400_verified;
  uint32_t hist_cap;
  uint16_t ws_rate_hz;
  int32_t prov_fail;
  char mdns_name[24];
  bool config_fault;
};

void config_init();
AppConfig config_snapshot();
void config_commit_ram(const AppConfig &cfg);

bool config_persist_legacy(const AppConfig &cfg, char *err, size_t errlen);
bool config_persist_ext(const AppConfig &cfg, char *err, size_t errlen);

bool config_valid_numeric_key(const char *key, double value);
bool config_profile_unlocked(const AppConfig &cfg, uint8_t profile);

const char *config_legacy_key_name(size_t index);
