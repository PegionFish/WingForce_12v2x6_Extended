// network.cpp — WiFi state machine + provisioning SoftAP for WingForce_12v2x6_Extended.
//
// This task is the single owner of every WiFi / DNSServer / mDNS call (Core 0, 50 ms poll).
// Security boundary: STA client + temporary/optional SoftAP, local mDNS and captive DNS only.
// No NAT, forwarding, proxy, telnet/ssh, port mapping, UPnP or outbound connections exist here.
//
// Called from HTTP / serial tasks (all thread-safe):
//   network_status()             spinlock-protected copy of the last published snapshot
//   network_submit_credentials() validate + persist candidate creds, signal STA_VERIFY (async)
//   network_wifi_scan_blocking() request flag + binary semaphore serviced by the network task
//   network_cmd_provision()      flag: force PROVISION_AP (new AP password, new window)
//   network_cmd_wifi_clear()     flag: clear stored WiFi credentials through housekeeping_task
//
// Provisioning error codes surfaced through NetworkStatus.last_error / error_code arguments:
//   WIFI_NO_AP_FOUND, WIFI_AUTH_FAIL, WIFI_DHCP_TIMEOUT, WIFI_CONNECT_TIMEOUT,
//   WIFI_SCAN_BUSY, WIFI_AP_WINDOW_EXPIRED, WIFI_STORAGE_FAILED, WIFI_INTERNAL
// (docs/API.md §8.3 and docs/PROVISIONING.md §2.5 use the same eight strings).

#include "network.h"
#include "tasks.h"
#include "board.h"
#include "config.h"
#include "housekeeping.h"
#include "app_state.h"

#include <Arduino.h>
#include <WiFi.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <esp_mac.h>
#include <esp_random.h>
#include <esp_wifi.h>

#include <cstdio>
#include <cstring>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

// ---------------------------------------------------------------------------
// Policy constants
// ---------------------------------------------------------------------------
static const uint32_t kTickMs = 50;                    // state machine poll period
static const uint32_t kStaConnectTimeoutMs = 15000;    // boot / verify / reconnect attempt budget
static const uint32_t kProvWindowMs = 300000;          // provisioning SoftAP window: 5 min (PROVISIONING.md Q1 suggestion)
static const uint32_t kConfigPollMs = 1000;            // ap_always config polling cadence
static const uint8_t kMaxReconnectFails = 10;          // consecutive failures before fallback to PROVISION_AP
static const uint32_t kBackoffMs[6] = {1000, 2000, 4000, 8000, 16000, 30000}; // 1,2,4,8,16,30 s (+/-20% jitter)
static const size_t kScanKeep = 20;                    // API returns at most 20 APs, kept sorted by RSSI
static const int kApMaxConnections = 2;
static const char kApSsidPrefix[] = "WingForce-";
static const char kFallbackMdnsHost[] = "wingforce-xxxx";

// Fixed AP password for the provisioning SoftAP (user decision: no over-engineered security).
static const char kApPassword[] = "11111111";

// ---------------------------------------------------------------------------
// Internal state
// ---------------------------------------------------------------------------
enum NetState : uint8_t {
  NS_BOOT = 0,
  NS_PROVISION_AP,       // provisioning SoftAP up (window counting, or unbounded with ap_always)
  NS_PROVISION_DORMANT,  // window expired, SoftAP closed, credentials kept
  NS_STA_ATTEMPT,        // connecting with a 15 s budget (boot / reconnect / verify)
  NS_STA_UP,             // STA has an IP, mDNS registered
  NS_STA_RECONNECT,      // waiting for the next backoff attempt
};

enum AttemptPurpose : uint8_t {
  ATTEMPT_BOOT = 0,
  ATTEMPT_RECONNECT = 1,
  ATTEMPT_VERIFY = 2,
};

// Single-slot credential-submit gate shared by callers and the network task.
enum SubmitState : uint8_t {
  SUBMIT_IDLE = 0,
  SUBMIT_PREPARING,  // caller is persisting the candidate (housekeeping request in flight)
  SUBMIT_PENDING,    // persisted, waiting for the network task to start STA_VERIFY
  SUBMIT_RUNNING,    // network task is verifying the candidate credentials
};

// EVT_WIFI_STATE detail codes (arg = ap_generation or reconnect fail count).
enum WifiEventDetail : uint16_t {
  WIFI_EVT_PROVISION_ENTERED = 1,
  WIFI_EVT_STA_UP = 2,
  WIFI_EVT_VERIFY_STARTED = 3,
  WIFI_EVT_VERIFY_FAILED = 4,
  WIFI_EVT_STA_LOST = 5,
  WIFI_EVT_RECONNECT_SCHEDULED = 6,
  WIFI_EVT_RECONNECT_EXHAUSTED = 7,
  WIFI_EVT_AP_WINDOW_EXPIRED = 8,
  WIFI_EVT_CREDENTIALS_CLEARED = 9,
  WIFI_EVT_ALWAYS_AP_STARTED = 10,
  WIFI_EVT_ALWAYS_AP_STOPPED = 11,
};

// Published status snapshot (readers copy under s_status_mux).
static portMUX_TYPE s_status_mux = portMUX_INITIALIZER_UNLOCKED;
static NetworkStatus s_status_pub;

// Caller -> network task commands and credential submit gate.
static portMUX_TYPE s_cmd_mux = portMUX_INITIALIZER_UNLOCKED;
static struct {
  bool cmd_provision;
  bool cmd_wifi_clear;
  uint8_t submit_state;
} s_cmd;

// Scan request/completion shared between callers and the network task.
static portMUX_TYPE s_scan_mux = portMUX_INITIALIZER_UNLOCKED;
static struct {
  bool in_progress;
  bool pending;
  bool cancel;
  uint32_t token;
  uint32_t done_token;
  bool ok;
  uint32_t count;
  WifiScanResult results[kScanKeep];
} s_scan;
static SemaphoreHandle_t s_scan_sem = nullptr;
static SemaphoreHandle_t s_ready_sem = nullptr;
static volatile bool s_stack_ready = false;

// Task-local state (only the network task writes after init).
static NetState s_state = NS_BOOT;
static uint8_t s_attempt_purpose = ATTEMPT_BOOT;
static int64_t s_attempt_deadline_ms = 0;
static int64_t s_reconnect_at_ms = 0;
static uint8_t s_fail_count = 0;

static bool s_ap_up = false;
static bool s_ap_is_provisioning = false;
static bool s_ap_window_open = false;
static int64_t s_ap_window_end_ms = 0;  // 0 while no countdown (ap_always)
static char s_ap_ssid[33];
static char s_ap_password[16];
static uint32_t s_ap_generation = 0;
static int64_t s_next_ap_retry_ms = 0;

static bool s_mdns_started = false;
static char s_mdns_host[24];
static char s_mdns_fqdn[24];  // "<host>.local" as exposed by status.wifi.mdns (may truncate a long host)
static char s_connected_ssid[33];  // SSID of the current / last STA target
static char s_last_error[32];
static bool s_dns_started = false;
static DNSServer s_dns;

static bool s_cfg_ap_always = false;
static int64_t s_last_cfg_poll_ms = 0;

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------
static void copy_str(char *dst, size_t dstlen, const char *src) {
  if (!dst || dstlen == 0) return;
  if (!src) src = "";
  snprintf(dst, dstlen, "%s", src);
}

static uint8_t mode_to_status(wifi_mode_t m) {
  switch (m) {
    case WIFI_MODE_STA: return WF_WIFI_STA;
    case WIFI_MODE_AP: return WF_WIFI_AP;
    case WIFI_MODE_APSTA: return WF_WIFI_AP_STA;
    default: return WF_WIFI_OFF;
  }
}

static void format_ipv4(uint32_t ip, char *out, size_t outlen) {
  snprintf(out, outlen, "%u.%u.%u.%u",
           (unsigned)(ip & 0xFFu), (unsigned)((ip >> 8) & 0xFFu),
           (unsigned)((ip >> 16) & 0xFFu), (unsigned)((ip >> 24) & 0xFFu));
}

// wifi_auth_mode_t -> WifiAuthCode for GET /api/v1/wifi/scan (docs/API.md §2.8).
static uint8_t auth_code_from_mode(wifi_auth_mode_t m) {
  switch (m) {
    case WIFI_AUTH_OPEN: return WIFI_AUTH_CODE_OPEN;
    case WIFI_AUTH_WEP: return WIFI_AUTH_CODE_WEP;
    case WIFI_AUTH_WPA_PSK: return WIFI_AUTH_CODE_WPA;
    case WIFI_AUTH_WPA_WPA2_PSK: return WIFI_AUTH_CODE_WPA;
    case WIFI_AUTH_WPA2_PSK: return WIFI_AUTH_CODE_WPA2;
    case WIFI_AUTH_WPA2_ENTERPRISE: return WIFI_AUTH_CODE_WPA2;
    case WIFI_AUTH_WPA2_WPA3_PSK: return WIFI_AUTH_CODE_WPA2_WPA3;
    case WIFI_AUTH_WPA3_PSK: return WIFI_AUTH_CODE_WPA3;
    default: return WIFI_AUTH_CODE_WPA2;  // unknown modes surface as WPA2 (only committed mode)
  }
}

const char *network_auth_name(uint8_t auth_code) {
  switch (auth_code) {
    case WIFI_AUTH_CODE_OPEN: return "OPEN";
    case WIFI_AUTH_CODE_WEP: return "WEP";
    case WIFI_AUTH_CODE_WPA: return "WPA";
    case WIFI_AUTH_CODE_WPA2: return "WPA2";
    case WIFI_AUTH_CODE_WPA2_WPA3: return "WPA2_WPA3";
    case WIFI_AUTH_CODE_WPA3: return "WPA3";
    default: return "WPA2";
  }
}

NetworkStatus network_status() {
  NetworkStatus out;
  portENTER_CRITICAL(&s_status_mux);
  out = s_status_pub;
  portEXIT_CRITICAL(&s_status_mux);
  return out;
}

// Fixed provisioning password, applied on every AP entry.
static void generate_ap_password(char *out, size_t outsz) {
  copy_str(out, outsz, kApPassword);
}

// "WingForce-XXXX" where XXXX = last 2 bytes of the STA MAC (same suffix as cfg.mdns_name).
static void compute_ap_ssid(char *out, size_t outsz) {
  if (!out || outsz == 0) return;
  uint8_t mac[6] = {0, 0, 0, 0, 0, 0};
  if (esp_read_mac(mac, ESP_MAC_WIFI_STA) == ESP_OK) {
    snprintf(out, outsz, "%s%02x%02x", kApSsidPrefix, mac[4], mac[5]);
    return;
  }
  // Fallback: reuse the suffix of cfg.mdns_name ("wingforce-xxxx") so both stay consistent.
  static const char kMdnsPrefix[] = "wingforce-";
  const size_t prefix_len = sizeof(kMdnsPrefix) - 1;
  AppConfig cfg = config_snapshot();
  if (strncmp(cfg.mdns_name, kMdnsPrefix, prefix_len) == 0 &&
      strlen(cfg.mdns_name) == prefix_len + 4) {
    snprintf(out, outsz, "%s%s", kApSsidPrefix, cfg.mdns_name + prefix_len);
    return;
  }
  snprintf(out, outsz, "%s0000", kApSsidPrefix);
}

static uint32_t apply_jitter(uint32_t base_ms) {
  const uint32_t span = base_ms / 5;  // +/-20 %
  if (span == 0) return base_ms;
  const int32_t delta = (int32_t)(esp_random() % (2 * span + 1)) - (int32_t)span;
  int64_t v = (int64_t)base_ms + delta;
  if (v < 1) v = 1;
  return (uint32_t)v;
}

// ---------------------------------------------------------------------------
// Status publishing (task context only)
// ---------------------------------------------------------------------------
static void publish_status(int64_t now_ms) {
  NetworkStatus st;
  memset(&st, 0, sizeof(st));

  wifi_mode_t wm = WiFi.getMode();
  st.mode = mode_to_status(wm);
  const bool sta_on = (wm & WIFI_MODE_STA) != 0;
  const bool ap_on = (wm & WIFI_MODE_AP) != 0;

  bool connected = false;
  uint32_t sta_ip = 0;
  if (sta_on && WiFi.status() == WL_CONNECTED) {
    sta_ip = (uint32_t)WiFi.localIP();
    connected = (sta_ip != 0);
  }
  st.connected = connected;

  if (connected) {
    wifi_ap_record_t ap_info;
    if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK) {
      int r = (int)ap_info.rssi;
      if (r > 127) r = 127;
      if (r < -128) r = -128;
      st.rssi_dbm = (int8_t)r;
      st.rssi_valid = true;
      copy_str(st.auth, sizeof(st.auth), network_auth_name(auth_code_from_mode(ap_info.authmode)));
    } else {
      st.rssi_valid = false;
      copy_str(st.auth, sizeof(st.auth), "WPA2");
    }
  } else if (ap_on && s_ap_up) {
    copy_str(st.auth, sizeof(st.auth), "WPA2");  // SoftAP is always WPA2-PSK
  }

  if (connected) {
    format_ipv4(sta_ip, st.ip, sizeof(st.ip));
  } else if (ap_on && s_ap_up) {
    format_ipv4((uint32_t)WiFi.softAPIP(), st.ip, sizeof(st.ip));
  }

  if (connected) {
    copy_str(st.ssid, sizeof(st.ssid), s_connected_ssid);
  } else if (ap_on && s_ap_up) {
    copy_str(st.ssid, sizeof(st.ssid), s_ap_ssid);  // AP SSID while no STA link
  } else {
    copy_str(st.ssid, sizeof(st.ssid), s_connected_ssid);  // last target SSID, may be empty
  }

  if (ap_on && s_ap_up) {
    copy_str(st.ap_ssid, sizeof(st.ap_ssid), s_ap_ssid);
    copy_str(st.ap_password, sizeof(st.ap_password), s_ap_password);
    st.provisioning_ap = s_ap_is_provisioning;
    st.ap_window_open = s_ap_window_open;
    if (s_ap_window_open && s_ap_window_end_ms > 0) {
      int64_t rem = s_ap_window_end_ms - now_ms;
      if (rem < 0) rem = 0;
      uint32_t secs = (uint32_t)((rem + 999) / 1000);  // rounded up: 300 .. 1 -> 0 at expiry
      if (secs > 65535u) secs = 65535u;
      st.ap_window_remaining_s = (uint16_t)secs;
    }
  }

  st.ap_generation = s_ap_generation;
  copy_str(st.mdns, sizeof(st.mdns), s_mdns_fqdn);
  copy_str(st.last_error, sizeof(st.last_error), s_last_error);

  portENTER_CRITICAL(&s_status_mux);
  s_status_pub = st;
  portEXIT_CRITICAL(&s_status_mux);
}

// ---------------------------------------------------------------------------
// mDNS
// ---------------------------------------------------------------------------
static void mdns_stop() {
  if (s_mdns_started) {
    MDNS.end();
    s_mdns_started = false;
  }
}

static void mdns_start() {
  mdns_stop();
  if (s_mdns_host[0] == '\0') return;
  if (MDNS.begin(s_mdns_host)) {
    MDNS.addService("http", "tcp", 80);
    s_mdns_started = true;
  }
}

// ---------------------------------------------------------------------------
// SoftAP (provisioning window or ap_always companion)
// ---------------------------------------------------------------------------
static bool ap_hw_start() {
  WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1),
                    IPAddress(255, 255, 255, 0));
  // Channel 6 is reliably discovered by 2.4 GHz clients (channel 1 proved flaky on the test PC).
  const int channel = 6;
  const bool ok = WiFi.softAP(s_ap_ssid, s_ap_password, channel, 0 /*ssid_hidden*/,
                              kApMaxConnections);
  if (s_dns_started) {
    s_dns.stop();
    s_dns_started = false;
  }
  if (ok) {
    IPAddress apip = WiFi.softAPIP();
    // Captive DNS: every queried name resolves to the SoftAP address (port 53).
    if (s_dns.start(53, "*", apip)) {
      s_dns_started = true;
    }
  }
  return ok;
}

// Enter a brand new AP instance: fresh random password, generation++, optional window.
static bool ap_enter(bool provisioning, bool windowed, int64_t now_ms) {
  generate_ap_password(s_ap_password, sizeof(s_ap_password));
  compute_ap_ssid(s_ap_ssid, sizeof(s_ap_ssid));
  s_ap_generation++;  // password changed => new AP generation
  const bool ok = ap_hw_start();
  s_ap_up = ok;
  s_ap_is_provisioning = provisioning;
  s_ap_window_open = ok;
  s_ap_window_end_ms = (ok && windowed) ? (now_ms + (int64_t)kProvWindowMs) : 0;
  if (!ok) {
    s_ap_ssid[0] = '\0';
    s_ap_password[0] = '\0';
  }
  return ok;
}

static void teardown_ap() {
  if (s_dns_started) {
    s_dns.stop();
    s_dns_started = false;
  }
  if (s_ap_up || (WiFi.getMode() & WIFI_MODE_AP)) {
    WiFi.softAPdisconnect(true);  // clears AP config and disables the AP interface
  }
  s_ap_up = false;
  s_ap_is_provisioning = false;
  s_ap_window_open = false;
  s_ap_window_end_ms = 0;
  s_ap_ssid[0] = '\0';
  s_ap_password[0] = '\0';
}

static void enter_provisioning(const char *error_code, int64_t now_ms) {
  mdns_stop();
  if (WiFi.getMode() & WIFI_MODE_STA) {
    WiFi.disconnect(false, false);
  }
  WiFi.mode(WIFI_AP_STA);  // keep STA enabled so scans do not restart the provisioning AP

  AppConfig cfg = config_snapshot();
  // ap_always keeps the SoftAP up indefinitely (no countdown); otherwise the 300 s window applies.
  const bool ok = ap_enter(true, !cfg.ap_always, now_ms);

  if (error_code && error_code[0]) {
    copy_str(s_last_error, sizeof(s_last_error), error_code);
  } else if (!ok) {
    copy_str(s_last_error, sizeof(s_last_error), "WIFI_INTERNAL");
  } else {
    s_last_error[0] = '\0';
  }

  s_state = NS_PROVISION_AP;
  s_fail_count = 0;
  s_next_ap_retry_ms = 0;
  event_log_push(EVT_WIFI_STATE, WIFI_EVT_PROVISION_ENTERED, 0.0f, s_ap_generation);
  publish_status(now_ms);
}

static void expire_provisioning_window(int64_t now_ms) {
  teardown_ap();
  if (WiFi.getMode() != WIFI_MODE_NULL) {
    WiFi.mode(WIFI_OFF);  // no AP left: device stays reachable only over USB serial
  }
  s_state = NS_PROVISION_DORMANT;
  copy_str(s_last_error, sizeof(s_last_error), "WIFI_AP_WINDOW_EXPIRED");
  event_log_push(EVT_WIFI_STATE, WIFI_EVT_AP_WINDOW_EXPIRED, 0.0f, s_ap_generation);
  publish_status(now_ms);
}

// ---------------------------------------------------------------------------
// STA state machine
// ---------------------------------------------------------------------------
static void set_submit_state(uint8_t st) {
  portENTER_CRITICAL(&s_cmd_mux);
  s_cmd.submit_state = st;
  portEXIT_CRITICAL(&s_cmd_mux);
}

// Failure classification (PROVISIONING.md §2.5 + API.md §8.3).
static const char *classify_attempt_failure() {
  if (!(WiFi.getMode() & WIFI_MODE_STA)) return "WIFI_INTERNAL";
  const int bits = WiFiGenericClass::getStatusBits();
  // Associated but the DHCP lease never arrived (WL_CONNECTED is only raised on GOT_IP).
  if ((bits & STA_CONNECTED_BIT) != 0 && (bits & STA_HAS_IP_BIT) == 0) return "WIFI_DHCP_TIMEOUT";
  const wl_status_t st = WiFi.status();
  if (st == WL_NO_SSID_AVAIL) return "WIFI_NO_AP_FOUND";
  if (st == WL_CONNECT_FAILED) return "WIFI_AUTH_FAIL";
  return "WIFI_CONNECT_TIMEOUT";
}

static void reconnect_failed(int64_t now_ms);

static bool start_sta_attempt(uint8_t purpose, int64_t now_ms) {
  AppConfig cfg = config_snapshot();
  copy_str(s_connected_ssid, sizeof(s_connected_ssid), cfg.wifi_ssid);

  if (purpose == ATTEMPT_VERIFY) {
    // Keep an existing SoftAP alive and answering HTTP during verification (AP_STA).
    if (s_ap_up) {
      if (WiFi.getMode() != WIFI_MODE_APSTA) WiFi.mode(WIFI_AP_STA);
    } else {
      WiFi.mode(WIFI_STA);
    }
    if (WiFi.getMode() & WIFI_MODE_STA) {
      WiFi.disconnect(false, false);  // drop the previous STA link, stored creds untouched
    }
    if (WiFi.begin(cfg.wifi_ssid, cfg.wifi_pass) == WL_CONNECT_FAILED) return false;
  } else if (purpose == ATTEMPT_BOOT) {
    if (!(WiFi.getMode() & WIFI_MODE_STA)) {
      if (s_ap_up) WiFi.mode(WIFI_AP_STA); else WiFi.mode(WIFI_STA);
    }
    if (WiFi.begin(cfg.wifi_ssid, cfg.wifi_pass) == WL_CONNECT_FAILED) return false;
  } else {  // ATTEMPT_RECONNECT
    if (!(WiFi.getMode() & WIFI_MODE_STA)) {
      if (s_ap_up) WiFi.mode(WIFI_AP_STA); else WiFi.mode(WIFI_STA);
      if (WiFi.begin(cfg.wifi_ssid, cfg.wifi_pass) == WL_CONNECT_FAILED) return false;
    } else if (!WiFi.reconnect()) {
      if (WiFi.begin(cfg.wifi_ssid, cfg.wifi_pass) == WL_CONNECT_FAILED) return false;
    }
  }

  s_attempt_purpose = purpose;
  s_state = NS_STA_ATTEMPT;
  s_attempt_deadline_ms = now_ms + (int64_t)kStaConnectTimeoutMs;
  return true;
}

static void verify_fail(const char *code, int64_t now_ms) {
  event_log_push(EVT_WIFI_STATE, WIFI_EVT_VERIFY_FAILED, 0.0f, s_ap_generation);
  enter_provisioning(code, now_ms);
}

static void sta_up_enter(uint8_t purpose, int64_t now_ms) {
  AppConfig cfg = config_snapshot();
  s_state = NS_STA_UP;
  s_fail_count = 0;
  s_last_error[0] = '\0';

  if (purpose == ATTEMPT_VERIFY && !cfg.ap_always) {
    if (s_ap_up) teardown_ap();  // provisioning SoftAP no longer needed
    if (WiFi.getMode() != WIFI_MODE_STA) WiFi.mode(WIFI_STA);
  } else if (cfg.ap_always) {
    if (s_ap_up) {
      // Existing SoftAP (provisioning or companion) becomes the always-on AP.
      s_ap_is_provisioning = false;
      s_ap_window_open = true;
      s_ap_window_end_ms = 0;
    } else {
      if (WiFi.getMode() != WIFI_MODE_APSTA) WiFi.mode(WIFI_AP_STA);
      ap_enter(false, false, now_ms);
      event_log_push(EVT_WIFI_STATE, WIFI_EVT_ALWAYS_AP_STARTED, 0.0f, s_ap_generation);
    }
  } else if (s_ap_up && !s_ap_is_provisioning) {
    // ap_always was switched off while connected: drop the companion AP.
    teardown_ap();
    if (WiFi.getMode() != WIFI_MODE_STA) WiFi.mode(WIFI_STA);
    event_log_push(EVT_WIFI_STATE, WIFI_EVT_ALWAYS_AP_STOPPED, 0.0f, s_ap_generation);
  }

  mdns_start();
  event_log_push(EVT_WIFI_STATE, WIFI_EVT_STA_UP, 0.0f, s_ap_generation);
  publish_status(now_ms);
}

static void attempt_complete_success(int64_t now_ms) {
  const uint8_t purpose = s_attempt_purpose;
  if (purpose == ATTEMPT_VERIFY) {
    AppConfig cand = config_snapshot();  // candidate stored by submit (wifi_valid = false)
    cand.wifi_valid = true;
    cand.wifi_configured = true;
    cand.prov_fail = 0;
    char err[40] = {0};
    if (!housekeeping_request_config_save(cand, CFG_SAVE_EXT, 2000, err, sizeof(err))) {
      set_submit_state(SUBMIT_IDLE);
      verify_fail("WIFI_STORAGE_FAILED", now_ms);
      return;
    }
    config_commit_ram(cand);
    set_submit_state(SUBMIT_IDLE);
  }
  sta_up_enter(purpose, now_ms);
}

static void reconnect_failed(int64_t now_ms) {
  if (s_fail_count < 255) s_fail_count++;
  if (s_fail_count >= kMaxReconnectFails) {
    event_log_push(EVT_WIFI_STATE, WIFI_EVT_RECONNECT_EXHAUSTED, 0.0f, s_fail_count);
    // Credentials are kept (valid flag untouched); error code is the reconnect-exhaustion one.
    enter_provisioning("WIFI_CONNECT_TIMEOUT", now_ms);
    return;
  }
  uint8_t idx = s_fail_count > 5 ? 5 : s_fail_count;
  uint32_t delay_ms = apply_jitter(kBackoffMs[idx]);
  s_reconnect_at_ms = now_ms + (int64_t)delay_ms;
  s_state = NS_STA_RECONNECT;
  event_log_push(EVT_WIFI_STATE, WIFI_EVT_RECONNECT_SCHEDULED, 0.0f, s_fail_count);
  publish_status(now_ms);
}

static void attempt_complete_failure(const char *code, int64_t now_ms) {
  if (s_attempt_purpose == ATTEMPT_VERIFY) {
    set_submit_state(SUBMIT_IDLE);
    verify_fail(code, now_ms);
    return;
  }
  if (s_attempt_purpose == ATTEMPT_BOOT) {
    // Boot connect failure: fall back to PROVISION_AP without clearing stored credentials.
    enter_provisioning(code, now_ms);
    return;
  }
  reconnect_failed(now_ms);
}

static void attempt_tick(int64_t now_ms) {
  wifi_mode_t wm = WiFi.getMode();
  if ((wm & WIFI_MODE_STA) && WiFi.status() == WL_CONNECTED && (uint32_t)WiFi.localIP() != 0) {
    attempt_complete_success(now_ms);
    return;
  }
  if (now_ms >= s_attempt_deadline_ms) {
    attempt_complete_failure(classify_attempt_failure(), now_ms);
  }
}

static void sta_up_tick(int64_t now_ms) {
  wifi_mode_t wm = WiFi.getMode();
  const bool still = (wm & WIFI_MODE_STA) && WiFi.status() == WL_CONNECTED &&
                     (uint32_t)WiFi.localIP() != 0;
  if (still) return;

  // STA link lost: schedule the first backoff attempt (1 s +/- 20%).
  s_fail_count = 0;
  uint32_t delay_ms = apply_jitter(kBackoffMs[0]);
  s_reconnect_at_ms = now_ms + (int64_t)delay_ms;
  s_state = NS_STA_RECONNECT;
  event_log_push(EVT_WIFI_STATE, WIFI_EVT_STA_LOST, 0.0f, 0);
  publish_status(now_ms);
}

// ---------------------------------------------------------------------------
// Commands from serial / HTTP (handled in task context)
// ---------------------------------------------------------------------------
static void wifi_clear_apply(int64_t now_ms) {
  AppConfig cand = config_snapshot();
  cand.wifi_ssid[0] = '\0';
  cand.wifi_pass[0] = '\0';
  cand.wifi_valid = false;
  cand.wifi_configured = false;
  cand.prov_fail = 0;
  char err[40] = {0};
  const bool saved = housekeeping_request_config_save(cand, CFG_SAVE_EXT, 2000, err, sizeof(err));
  if (saved) config_commit_ram(cand);
  s_connected_ssid[0] = '\0';
  event_log_push(EVT_WIFI_STATE, WIFI_EVT_CREDENTIALS_CLEARED, 0.0f, 0);
  enter_provisioning(saved ? "" : "WIFI_STORAGE_FAILED", now_ms);
}

static bool process_commands(int64_t now_ms) {
  bool do_clear = false;
  bool have = false;
  portENTER_CRITICAL(&s_cmd_mux);
  // Defer while a caller is mid-save (SUBMIT_PREPARING) to keep housekeeping requests serialized.
  if ((s_cmd.cmd_provision || s_cmd.cmd_wifi_clear) && s_cmd.submit_state != SUBMIT_PREPARING) {
    do_clear = s_cmd.cmd_wifi_clear;
    s_cmd.cmd_provision = false;
    s_cmd.cmd_wifi_clear = false;
    if (s_cmd.submit_state != SUBMIT_IDLE) s_cmd.submit_state = SUBMIT_IDLE;  // cancel pending/running verify
    have = true;
  }
  portEXIT_CRITICAL(&s_cmd_mux);
  if (!have) return false;
  if (do_clear) {
    wifi_clear_apply(now_ms);
  } else {
    enter_provisioning("", now_ms);  // force provisioning, clear last_error
  }
  return true;
}

static void pick_pending_submit(int64_t now_ms) {
  bool run = false;
  portENTER_CRITICAL(&s_cmd_mux);
  if (s_cmd.submit_state == SUBMIT_PENDING) {
    s_cmd.submit_state = SUBMIT_RUNNING;
    run = true;
  }
  portEXIT_CRITICAL(&s_cmd_mux);
  if (!run) return;

  if (!start_sta_attempt(ATTEMPT_VERIFY, now_ms)) {
    set_submit_state(SUBMIT_IDLE);
    enter_provisioning("WIFI_INTERNAL", now_ms);
    return;
  }
  event_log_push(EVT_WIFI_STATE, WIFI_EVT_VERIFY_STARTED, 0.0f, s_ap_generation);
  publish_status(now_ms);
}

// ---------------------------------------------------------------------------
// Scan (request flag + binary semaphore; scan itself runs in this task)
// ---------------------------------------------------------------------------
static void scan_poll() {
  bool do_scan = false;
  uint32_t token = 0;
  portENTER_CRITICAL(&s_scan_mux);
  if (s_scan.pending) {
    if (s_scan.cancel) {
      s_scan.pending = false;
      s_scan.in_progress = false;
      s_scan.cancel = false;
    } else {
      do_scan = true;
      token = s_scan.token;
      s_scan.pending = false;
    }
  }
  portEXIT_CRITICAL(&s_scan_mux);
  if (!do_scan) return;

  WifiScanResult tmp[kScanKeep];
  size_t n = 0;
  bool ok = false;

  wifi_mode_t mode_before = WiFi.getMode();
  // Blocking 2.4 GHz-only scan (async=false, show_hidden=false, passive=false, 150 ms/channel).
  int16_t found = WiFi.scanNetworks(false, false, false, 150);
  if (found >= 0) {
    ok = true;
    for (int16_t i = 0; i < found; ++i) {
      const wifi_ap_record_t *rec =
          (const wifi_ap_record_t *)WiFiScanClass::getScanInfoByIndex((int)i);
      if (!rec) continue;
      size_t sl = 0;
      while (sl < 32 && rec->ssid[sl] != 0) sl++;
      if (sl == 0) continue;  // hidden / empty SSID is never listed
      WifiScanResult r;
      memset(&r, 0, sizeof(r));
      memcpy(r.ssid, rec->ssid, sl);
      r.ssid[sl] = '\0';
      int rssi = (int)rec->rssi;
      if (rssi > 127) rssi = 127;
      if (rssi < -128) rssi = -128;
      r.rssi = (int8_t)rssi;
      r.auth_code = auth_code_from_mode(rec->authmode);
      r.hidden = false;
      r.channel = (uint8_t)rec->primary;
      // Keep the strongest kScanKeep entries, sorted by RSSI descending.
      if (n < kScanKeep) {
        size_t pos = n;
        while (pos > 0 && (int)tmp[pos - 1].rssi < (int)r.rssi) {
          tmp[pos] = tmp[pos - 1];
          --pos;
        }
        tmp[pos] = r;
        n++;
      } else if ((int)r.rssi > (int)tmp[kScanKeep - 1].rssi) {
        size_t pos = kScanKeep - 1;
        while (pos > 0 && (int)tmp[pos - 1].rssi < (int)r.rssi) {
          tmp[pos] = tmp[pos - 1];
          --pos;
        }
        tmp[pos] = r;
      }
    }
  }
  WiFi.scanDelete();  // release Arduino's scan result buffer
  // WiFi.scanNetworks() enables the STA interface internally; restore the intended mode so
  // AP-only / dormant states are not left with STA permanently enabled.
  if (WiFi.getMode() != mode_before) {
    WiFi.mode(mode_before);
  }

  portENTER_CRITICAL(&s_scan_mux);
  if (s_scan.token == token) {
    s_scan.ok = ok;
    s_scan.count = (uint32_t)n;
    if (n > 0) memcpy(s_scan.results, tmp, n * sizeof(WifiScanResult));
    s_scan.done_token = token;
    s_scan.in_progress = false;
    s_scan.pending = false;
    s_scan.cancel = false;
  }
  portEXIT_CRITICAL(&s_scan_mux);
  if (s_scan_sem) xSemaphoreGive(s_scan_sem);
}

// ---------------------------------------------------------------------------
// Config polling (ap_always changes only)
// ---------------------------------------------------------------------------
static void poll_config(int64_t now_ms) {
  if (now_ms - s_last_cfg_poll_ms < (int64_t)kConfigPollMs) return;
  s_last_cfg_poll_ms = now_ms;
  AppConfig cfg = config_snapshot();
  const bool ap_always = cfg.ap_always;
  if (ap_always == s_cfg_ap_always) return;
  s_cfg_ap_always = ap_always;

  if (s_ap_is_provisioning) {
    // ap_always makes the provisioning AP non-expiring, and vice versa.
    if (s_ap_up) {
      s_ap_window_end_ms = ap_always ? 0 : (now_ms + (int64_t)kProvWindowMs);
      s_ap_window_open = true;
    }
    publish_status(now_ms);
    return;
  }
  if (s_state != NS_STA_UP) return;

  if (ap_always && !s_ap_up) {
    if (WiFi.getMode() != WIFI_MODE_APSTA) WiFi.mode(WIFI_AP_STA);
    ap_enter(false, false, now_ms);
    event_log_push(EVT_WIFI_STATE, WIFI_EVT_ALWAYS_AP_STARTED, 0.0f, s_ap_generation);
    publish_status(now_ms);
  } else if (!ap_always && s_ap_up) {
    teardown_ap();
    if (WiFi.getMode() != WIFI_MODE_STA) WiFi.mode(WIFI_STA);
    event_log_push(EVT_WIFI_STATE, WIFI_EVT_ALWAYS_AP_STOPPED, 0.0f, s_ap_generation);
    publish_status(now_ms);
  }
}

// ---------------------------------------------------------------------------
// Task main loop
// ---------------------------------------------------------------------------
static void do_boot(int64_t now_ms) {
  AppConfig cfg = config_snapshot();
  copy_str(s_mdns_host, sizeof(s_mdns_host), cfg.mdns_name[0] ? cfg.mdns_name : kFallbackMdnsHost);
  snprintf(s_mdns_fqdn, sizeof(s_mdns_fqdn), "%s.local", s_mdns_host);
  s_cfg_ap_always = cfg.ap_always;
  s_last_error[0] = '\0';
  s_fail_count = 0;

  if (cfg.wifi_valid && cfg.wifi_configured && cfg.wifi_ssid[0] != '\0') {
    copy_str(s_connected_ssid, sizeof(s_connected_ssid), cfg.wifi_ssid);
    if (cfg.ap_always) {
      // Bring the companion SoftAP up before connecting STA so the radio is not restarted
      // (which would drop the freshly established link) after the connection succeeds.
      WiFi.mode(WIFI_AP_STA);
      ap_enter(false, false, now_ms);
    } else {
      WiFi.mode(WIFI_STA);
    }
    if (!start_sta_attempt(ATTEMPT_BOOT, now_ms)) {
      enter_provisioning("WIFI_INTERNAL", now_ms);
    }
    return;
  }
  // No verified credentials: enter the provisioning SoftAP.
  enter_provisioning("", now_ms);
}

static void net_tick(int64_t now_ms) {
  if (s_state == NS_BOOT) {
    do_boot(now_ms);
    if (!s_stack_ready) {
      s_stack_ready = true;
      if (s_ready_sem) xSemaphoreGive(s_ready_sem);
    }
  }

  bool cmd_done = process_commands(now_ms);
  if (!cmd_done) {
    bool pending = false;
    portENTER_CRITICAL(&s_cmd_mux);
    pending = (s_cmd.submit_state == SUBMIT_PENDING);
    portEXIT_CRITICAL(&s_cmd_mux);
    if (pending) pick_pending_submit(now_ms);
  }

  // Provisioning window countdown (deferred while a submitted credential is being verified).
  const bool verifying = (s_state == NS_STA_ATTEMPT && s_attempt_purpose == ATTEMPT_VERIFY);
  if (s_ap_up && s_ap_is_provisioning && s_ap_window_end_ms > 0 &&
      now_ms >= s_ap_window_end_ms && !verifying) {
    expire_provisioning_window(now_ms);
  }

  if (s_dns_started) {
    s_dns.processNextRequest();  // captive DNS replies must be pumped from this task
  }

  scan_poll();

  switch (s_state) {
    case NS_STA_ATTEMPT:
      attempt_tick(now_ms);
      break;
    case NS_STA_RECONNECT:
      if (now_ms >= s_reconnect_at_ms) {
        if (!start_sta_attempt(ATTEMPT_RECONNECT, now_ms)) {
          reconnect_failed(now_ms);
        } else {
          publish_status(now_ms);
        }
      }
      break;
    case NS_STA_UP:
      sta_up_tick(now_ms);
      break;
    case NS_PROVISION_AP:
      if (!s_ap_up && now_ms >= s_next_ap_retry_ms) {
        s_next_ap_retry_ms = now_ms + 1000;
        if (ap_hw_start()) {
          s_ap_up = true;
          s_ap_window_open = true;
          if (!s_cfg_ap_always && s_ap_window_end_ms == 0) {
            s_ap_window_end_ms = now_ms + (int64_t)kProvWindowMs;
          }
        }
      }
      break;
    default:
      break;
  }

  poll_config(now_ms);
  publish_status(now_ms);
}

static void net_task_init() {
  // Keep the IDF WiFi config in RAM only: credentials live in WingForceNet, never in the
  // SDK's own NVS namespace (avoids flash churn and duplicated secrets).
  WiFi.persistent(false);
  // Arduino auto-reconnect would hammer the AP; backoff/reconnect is owned by this task.
  WiFi.setAutoReconnect(false);

  AppConfig cfg = config_snapshot();
  copy_str(s_mdns_host, sizeof(s_mdns_host), cfg.mdns_name[0] ? cfg.mdns_name : kFallbackMdnsHost);
  snprintf(s_mdns_fqdn, sizeof(s_mdns_fqdn), "%s.local", s_mdns_host);
  s_cfg_ap_always = cfg.ap_always;
  s_last_cfg_poll_ms = app_uptime_ms();
  s_state = NS_BOOT;
  s_fail_count = 0;
  s_ap_generation = 0;
  s_last_error[0] = '\0';
  s_connected_ssid[0] = '\0';
}

static void network_task_entry(void *arg) {
  (void)arg;
  vTaskDelay(pdMS_TO_TICKS(1200));
  net_task_init();
  TickType_t last_wake = xTaskGetTickCount();
  for (;;) {
    int64_t now_ms = app_uptime_ms();
    net_tick(now_ms);
    vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(kTickMs));
  }
}

bool network_wait_stack_ready(uint32_t timeout_ms) {
  if (s_stack_ready) return true;
  if (!s_ready_sem) return false;
  if (xSemaphoreTake(s_ready_sem, pdMS_TO_TICKS(timeout_ms)) == pdTRUE) {
    xSemaphoreGive(s_ready_sem);
    return true;
  }
  return s_stack_ready;
}

void task_network_start() {
  if (!s_scan_sem) {
    s_scan_sem = xSemaphoreCreateBinary();
  }
  if (!s_ready_sem) {
    s_ready_sem = xSemaphoreCreateBinary();
  }

  // Pre-seed the published status so early callers already see the mDNS name.
  AppConfig cfg = config_snapshot();
  char host[24];
  copy_str(host, sizeof(host), cfg.mdns_name[0] ? cfg.mdns_name : kFallbackMdnsHost);
  NetworkStatus st;
  memset(&st, 0, sizeof(st));
  st.mode = WF_WIFI_OFF;
  snprintf(st.mdns, sizeof(st.mdns), "%s.local", host);
  portENTER_CRITICAL(&s_status_mux);
  s_status_pub = st;
  portEXIT_CRITICAL(&s_status_mux);

  xTaskCreatePinnedToCore(network_task_entry, "network", 8192, nullptr, 3, nullptr, 0);
}

// ---------------------------------------------------------------------------
// Public API called from HTTP / serial tasks
// ---------------------------------------------------------------------------
void network_cmd_provision() {
  portENTER_CRITICAL(&s_cmd_mux);
  s_cmd.cmd_provision = true;
  portEXIT_CRITICAL(&s_cmd_mux);
}

void network_cmd_wifi_clear() {
  portENTER_CRITICAL(&s_cmd_mux);
  s_cmd.cmd_wifi_clear = true;
  portEXIT_CRITICAL(&s_cmd_mux);
}

bool network_submit_credentials(const char *ssid, const char *password,
                                char *error_code, size_t error_code_len) {
  if (error_code && error_code_len) error_code[0] = '\0';

  // Validation: ssid 1..32 bytes; password empty (open) or 8..63 bytes (WPA2-PSK).
  if (!ssid) {
    copy_str(error_code, error_code_len, "VALIDATION_FAILED");
    return false;
  }
  const size_t ssid_len = strlen(ssid);
  if (ssid_len < 1 || ssid_len > 32) {
    copy_str(error_code, error_code_len, "VALIDATION_FAILED");
    return false;
  }
  const size_t pass_len = password ? strlen(password) : 0;
  if (pass_len != 0 && (pass_len < 8 || pass_len > 63)) {
    copy_str(error_code, error_code_len, "VALIDATION_FAILED");
    return false;
  }

  // Only accepted while a provisioning (or ap_always) SoftAP is actually serving.
  NetworkStatus st = network_status();
  if (!st.ap_window_open && !st.provisioning_ap) {
    copy_str(error_code, error_code_len, "WIFI_AP_WINDOW_EXPIRED");
    return false;
  }

  // Single-slot: reject a second concurrent submission.
  bool accepted = false;
  portENTER_CRITICAL(&s_cmd_mux);
  if (s_cmd.submit_state == SUBMIT_IDLE) {
    s_cmd.submit_state = SUBMIT_PREPARING;
    accepted = true;
  }
  portEXIT_CRITICAL(&s_cmd_mux);
  if (!accepted) {
    copy_str(error_code, error_code_len, "WIFI_INTERNAL");
    return false;
  }

  // Candidate config: persisted BEFORE verification so a failed attempt keeps the credentials
  // (wifi_valid=false) for retry / correction, as required by PROVISIONING.md §2.4.
  AppConfig cand = config_snapshot();
  copy_str(cand.wifi_ssid, sizeof(cand.wifi_ssid), ssid);
  copy_str(cand.wifi_pass, sizeof(cand.wifi_pass), password ? password : "");
  cand.wifi_valid = false;
  cand.wifi_configured = true;
  cand.prov_fail = 0;

  char err[40] = {0};
  if (!housekeeping_request_config_save(cand, CFG_SAVE_EXT, 2000, err, sizeof(err))) {
    set_submit_state(SUBMIT_IDLE);
    copy_str(error_code, error_code_len, "WIFI_STORAGE_FAILED");
    event_log_push(EVT_WIFI_STATE, WIFI_EVT_VERIFY_FAILED, 0.0f, st.ap_generation);
    return false;
  }
  config_commit_ram(cand);

  portENTER_CRITICAL(&s_cmd_mux);
  if (s_cmd.submit_state == SUBMIT_PREPARING) s_cmd.submit_state = SUBMIT_PENDING;
  portEXIT_CRITICAL(&s_cmd_mux);
  return true;  // caller answers 202; the network task reports the outcome via status.last_error
}

bool network_scan_busy() {
  bool busy = false;
  portENTER_CRITICAL(&s_scan_mux);
  busy = s_scan.in_progress;
  portEXIT_CRITICAL(&s_scan_mux);
  return busy;
}

bool network_wifi_scan_blocking(WifiScanResult *out, size_t max_out, size_t *count,
                                char *error_code, size_t error_code_len, uint32_t timeout_ms) {
  if (error_code && error_code_len) error_code[0] = '\0';
  if (count) *count = 0;

  if (!out || max_out == 0 || !count) {
    copy_str(error_code, error_code_len, "VALIDATION_FAILED");
    return false;
  }
  if (!s_scan_sem) {
    copy_str(error_code, error_code_len, "WIFI_SCAN_FAILED");
    return false;
  }
  if (timeout_ms == 0) timeout_ms = 6000;
  if (max_out > kScanKeep) max_out = kScanKeep;

  uint32_t token = 0;
  bool busy = false;
  portENTER_CRITICAL(&s_scan_mux);
  if (s_scan.in_progress) {
    busy = true;
  } else {
    s_scan.token++;
    if (s_scan.token == 0) s_scan.token = 1;  // 0 reserved as "no completion"
    token = s_scan.token;
    s_scan.in_progress = true;
    s_scan.pending = true;
    s_scan.cancel = false;
    s_scan.ok = false;
    s_scan.count = 0;
  }
  portEXIT_CRITICAL(&s_scan_mux);
  if (busy) {
    copy_str(error_code, error_code_len, "WIFI_SCAN_BUSY");
    return false;
  }

  // Drop a stale completion token left behind by an earlier scan whose caller timed out.
  while (xSemaphoreTake(s_scan_sem, 0) == pdTRUE) {
  }

  const int64_t deadline = app_uptime_ms() + (int64_t)timeout_ms;
  bool completed = false;
  for (;;) {
    const int64_t remain = deadline - app_uptime_ms();
    if (remain <= 0) break;
    TickType_t wait_ticks = pdMS_TO_TICKS((uint32_t)remain);
    if (wait_ticks == 0) wait_ticks = 1;
    if (xSemaphoreTake(s_scan_sem, wait_ticks) != pdTRUE) continue;
    portENTER_CRITICAL(&s_scan_mux);
    completed = (s_scan.done_token == token);
    portEXIT_CRITICAL(&s_scan_mux);
    if (completed) break;
  }

  bool ok = false;
  size_t n = 0;
  portENTER_CRITICAL(&s_scan_mux);
  if (completed && s_scan.done_token == token && s_scan.ok) {
    ok = true;
    n = (size_t)s_scan.count;
    if (n > max_out) n = max_out;
    if (n > 0) memcpy(out, s_scan.results, n * sizeof(WifiScanResult));
  }
  if (s_scan.in_progress && s_scan.token == token) {
    if (s_scan.pending) {
      s_scan.pending = false;  // never reached the scan call: cancel it outright
      s_scan.in_progress = false;
    } else {
      s_scan.cancel = true;  // scan is already running: its result will be discarded
    }
  }
  portEXIT_CRITICAL(&s_scan_mux);

  if (!ok) {
    copy_str(error_code, error_code_len, "WIFI_SCAN_FAILED");
    *count = 0;
    return false;
  }
  *count = n;
  return true;
}
