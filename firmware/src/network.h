#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "config.h"

enum WifiMode : uint8_t {
  WF_WIFI_OFF = 0,
  WF_WIFI_STA = 1,
  WF_WIFI_AP = 2,
  WF_WIFI_AP_STA = 3,
};

enum WifiAuthCode : uint8_t {
  WIFI_AUTH_CODE_OPEN = 0,
  WIFI_AUTH_CODE_WEP = 1,
  WIFI_AUTH_CODE_WPA = 2,
  WIFI_AUTH_CODE_WPA2 = 3,
  WIFI_AUTH_CODE_WPA2_WPA3 = 4,
  WIFI_AUTH_CODE_WPA3 = 5,
};

struct NetworkStatus {
  uint8_t mode;
  bool connected;
  bool provisioning_ap;
  bool ap_window_open;
  char ssid[33];
  char ap_ssid[33];
  char ap_password[16];
  char ip[16];
  char mdns[24];
  int8_t rssi_dbm;
  bool rssi_valid;
  char auth[16];
  char last_error[32];
  uint16_t ap_window_remaining_s;
  uint32_t ap_generation;
};

struct WifiScanResult {
  char ssid[33];
  int8_t rssi;
  uint8_t auth_code;
  bool hidden;
  uint8_t channel;
};

const char *network_auth_name(uint8_t auth_code);
NetworkStatus network_status();
bool network_wait_stack_ready(uint32_t timeout_ms);

void network_cmd_provision();
void network_cmd_wifi_clear();

bool network_submit_credentials(const char *ssid, const char *password,
                                char *error_code, size_t error_code_len);
bool network_scan_busy();
bool network_wifi_scan_blocking(WifiScanResult *out, size_t max_out, size_t *count,
                                char *error_code, size_t error_code_len, uint32_t timeout_ms);
