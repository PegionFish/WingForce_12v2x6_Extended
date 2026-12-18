#include "tasks.h"
#include "board.h"
#include "config.h"
#include "app_state.h"
#include "network.h"
#include "display_capture.h"

#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <esp_chip_info.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

namespace {

TFT_eSPI tft;

struct Palette {
  uint16_t bg;
  uint16_t header;
  uint16_t panel;
  uint16_t fg;
  uint16_t dim;
  uint16_t dim_green;
  uint16_t border;
  uint16_t green;
  uint16_t red;
  uint16_t orange;
  uint16_t yellow;
  uint16_t blue;
  uint16_t gray;
  uint16_t cyan;
  uint16_t maroon;
};

struct Layout {
  int w;
  int h;
  bool landscape;
  int body_y;
  int strip_y;
  int row_y0;
  int row_h;
  int ch_label_x;
  int ch_v_x;
  int ch_i_x;
  int ch_sq_x;
  int ch_val_w;
  int info_x;
  int info_y[3];
  int info_w;
  int panel_x;
  int panel_y;
  int panel_w;
  int panel_h;
  int p_total_label_y;
  int p_total_val_y;
  int p_rows[5];  // cable, board, fan, sense, state
  int prov_title_y;
  int prov_ssid_y;
  int prov_pass_y;
  int prov_url_y;
  int prov_left_y;
  int prov_note_y;
  int footer_y[3];
  int footer_count;
};

Palette pal;
Layout g_layout;
uint8_t g_rotation = 1;
uint32_t g_frame = 0;
bool g_overlay_valid = false;
bool g_overlay_active = false;

const uint8_t kFontSmall = 2;
const uint8_t kFontLarge = 4;

const int kCapBlockRows = 8;
const size_t kCapBufSize = 480 * kCapBlockRows * 3;
enum CapCmd : uint8_t { CAP_CMD_START = 1, CAP_CMD_NEXT = 2, CAP_CMD_END = 3 };
SemaphoreHandle_t s_cap_req_sem = nullptr;
SemaphoreHandle_t s_cap_done_sem = nullptr;
portMUX_TYPE s_cap_client_mux = portMUX_INITIALIZER_UNLOCKED;
bool s_cap_client_active = false;
volatile uint8_t s_cap_cmd = 0;
volatile bool s_cap_ok = false;
uint16_t s_cap_w = 0;
uint16_t s_cap_h = 0;
int s_cap_next_y = -1;
size_t s_cap_len = 0;
uint8_t s_cap_buf[kCapBufSize];

void capture_read_rows(int rows) {
  SPIClass &spi = tft.getSPIinstance();
  const uint16_t x0 = 0;
  const uint16_t x1 = (uint16_t)(s_cap_w - 1);
  const uint16_t y_top = (uint16_t)(s_cap_next_y - rows + 1);
  const uint16_t y_bot = (uint16_t)s_cap_next_y;
  const size_t row_bytes = (size_t)s_cap_w * 3;

  spi.beginTransaction(SPISettings(10000000, MSBFIRST, TFT_SPI_MODE));
  digitalWrite(TFT_CS, LOW);
  digitalWrite(TFT_DC, LOW);
  spi.transfer(0x2A);
  digitalWrite(TFT_DC, HIGH);
  spi.transfer((uint8_t)(x0 >> 8));
  spi.transfer((uint8_t)x0);
  spi.transfer((uint8_t)(x1 >> 8));
  spi.transfer((uint8_t)x1);

  digitalWrite(TFT_DC, LOW);
  spi.transfer(0x2B);
  digitalWrite(TFT_DC, HIGH);
  spi.transfer((uint8_t)(y_top >> 8));
  spi.transfer((uint8_t)y_top);
  spi.transfer((uint8_t)(y_bot >> 8));
  spi.transfer((uint8_t)y_bot);

  digitalWrite(TFT_DC, LOW);
  spi.transfer(0x2E);
  digitalWrite(TFT_DC, HIGH);
  (void)spi.transfer(0x00);

  for (int i = 0; i < rows; ++i) {
    uint8_t *dst = s_cap_buf + (size_t)(rows - 1 - i) * row_bytes;
    for (uint16_t x = 0; x < s_cap_w; ++x) {
      uint8_t rr = spi.transfer(0x00);
      uint8_t gg = spi.transfer(0x00);
      uint8_t bb = spi.transfer(0x00);
      uint8_t r6 = (uint8_t)(rr >> 2);
      uint8_t g6 = (uint8_t)(gg >> 2);
      uint8_t b6 = (uint8_t)(bb >> 2);
      dst[x * 3 + 0] = (uint8_t)((b6 << 2) | (b6 >> 4));
      dst[x * 3 + 1] = (uint8_t)((g6 << 2) | (g6 >> 4));
      dst[x * 3 + 2] = (uint8_t)((r6 << 2) | (r6 >> 4));
    }
  }
  digitalWrite(TFT_CS, HIGH);
  spi.endTransaction();
}

bool capture_read_block() {
  s_cap_len = 0;
  if (s_cap_w == 0 || s_cap_w > 480 || s_cap_next_y < 0) return true;
  int rows = s_cap_next_y + 1;
  if (rows > kCapBlockRows) rows = kCapBlockRows;
  capture_read_rows(rows);
  s_cap_len = (size_t)rows * s_cap_w * 3;
  s_cap_next_y -= rows;
  return true;
}

void capture_service_loop() {
  for (;;) {
    uint8_t cmd = s_cap_cmd;
    bool ok = true;
    if (cmd == CAP_CMD_START) {
      s_cap_w = (uint16_t)tft.width();
      s_cap_h = (uint16_t)tft.height();
      s_cap_next_y = (int)s_cap_h - 1;
      s_cap_len = 0;
      ok = (s_cap_w > 0 && s_cap_h > 0);
    } else if (cmd == CAP_CMD_NEXT) {
      ok = capture_read_block();
    } else if (cmd == CAP_CMD_END) {
      s_cap_len = 0;
    } else {
      ok = false;
    }
    s_cap_ok = ok;
    if (s_cap_done_sem) xSemaphoreGive(s_cap_done_sem);
    if (cmd == CAP_CMD_END) break;
    if (xSemaphoreTake(s_cap_req_sem, pdMS_TO_TICKS(3000)) != pdTRUE) break;
  }
}

void palette_init() {
  pal.bg = tft.color565(0, 0, 0);
  pal.header = tft.color565(0, 36, 64);
  pal.panel = tft.color565(12, 16, 24);
  pal.fg = tft.color565(235, 240, 245);
  pal.dim = tft.color565(130, 140, 150);
  pal.dim_green = tft.color565(0, 150, 70);
  pal.border = tft.color565(40, 48, 60);
  pal.green = tft.color565(0, 220, 90);
  pal.red = tft.color565(255, 40, 40);
  pal.orange = tft.color565(255, 140, 0);
  pal.yellow = tft.color565(255, 220, 0);
  pal.blue = tft.color565(70, 160, 255);
  pal.gray = tft.color565(80, 86, 94);
  pal.cyan = tft.color565(0, 210, 220);
  pal.maroon = tft.color565(90, 0, 0);
}

void text_tl(int x, int y, const char *s, uint8_t font, uint16_t fg, uint16_t bg) {
  tft.setTextFont(font);
  tft.setTextColor(fg, bg);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(s, x, y);
}

void text_mc(int x, int y, const char *s, uint8_t font, uint16_t fg, uint16_t bg) {
  tft.setTextFont(font);
  tft.setTextColor(fg, bg);
  tft.setTextDatum(MC_DATUM);
  tft.drawString(s, x, y);
}

void draw_field(int x, int y, int w, int h, const char *s, uint8_t font, uint16_t fg, uint16_t bg) {
  tft.fillRect(x, y, w, h, bg);
  text_tl(x + 1, y, s, font, fg, bg);
}

void draw_field_right(int x, int y, int w, int h, const char *s, uint8_t font, uint16_t fg, uint16_t bg) {
  tft.fillRect(x, y, w, h, bg);
  tft.setTextFont(font);
  tft.setTextColor(fg, bg);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(s, x + w - 1, y);
}

uint8_t normalize_rotation(int32_t r) {
  if (r < 0 || r > 3) return 1;
  return (uint8_t)r;
}

const char *chip_model_name(esp_chip_model_t model) {
  switch (model) {
    case CHIP_ESP32: return "ESP32";
    case CHIP_ESP32S2: return "ESP32-S2";
    case CHIP_ESP32S3: return "ESP32-S3";
    case CHIP_ESP32C3: return "ESP32-C3";
    default: return "UNKNOWN";
  }
}

void compute_layout(int w, int h) {
  std::memset(&g_layout, 0, sizeof(g_layout));
  g_layout.w = w;
  g_layout.h = h;
  g_layout.landscape = (w > h);
  g_layout.strip_y = 29;
  g_layout.body_y = 48;
  g_layout.row_y0 = 48;

  if (g_layout.landscape) {
    g_layout.row_h = 28;
    g_layout.ch_label_x = 6;
    g_layout.ch_v_x = 48;
    g_layout.ch_i_x = 128;
    g_layout.ch_sq_x = 210;
    g_layout.ch_val_w = 74;

    g_layout.info_x = 6;
    g_layout.info_y[0] = 220;
    g_layout.info_y[1] = 238;
    g_layout.info_y[2] = 256;
    g_layout.info_w = 226;

    g_layout.panel_x = 236;
    g_layout.panel_y = 48;
    g_layout.panel_w = 238;
    g_layout.panel_h = 222;

    g_layout.p_total_label_y = 52;
    g_layout.p_total_val_y = 68;
    g_layout.p_rows[0] = 104;
    g_layout.p_rows[1] = 126;
    g_layout.p_rows[2] = 148;
    g_layout.p_rows[3] = 170;
    g_layout.p_rows[4] = 192;

    g_layout.prov_title_y = 54;
    g_layout.prov_ssid_y = 88;
    g_layout.prov_pass_y = 106;
    g_layout.prov_url_y = 124;
    g_layout.prov_left_y = 146;
    g_layout.prov_note_y = 180;

    g_layout.footer_count = 2;
    g_layout.footer_y[0] = 274;
    g_layout.footer_y[1] = 292;
    g_layout.footer_y[2] = 0;
  } else {
    g_layout.row_h = 26;
    g_layout.ch_label_x = 4;
    g_layout.ch_v_x = 44;
    g_layout.ch_i_x = 110;
    g_layout.ch_sq_x = 176;
    g_layout.ch_val_w = 62;

    g_layout.info_x = 4;
    g_layout.info_y[0] = 208;
    g_layout.info_y[1] = 224;
    g_layout.info_y[2] = 240;
    g_layout.info_w = 312;

    g_layout.panel_x = 4;
    g_layout.panel_y = 258;
    g_layout.panel_w = 312;
    g_layout.panel_h = 148;

    g_layout.p_total_label_y = 262;
    g_layout.p_total_val_y = 280;
    g_layout.p_rows[0] = 314;
    g_layout.p_rows[1] = 331;
    g_layout.p_rows[2] = 348;
    g_layout.p_rows[3] = 365;
    g_layout.p_rows[4] = 382;

    g_layout.prov_title_y = 262;
    g_layout.prov_ssid_y = 294;
    g_layout.prov_pass_y = 310;
    g_layout.prov_url_y = 326;
    g_layout.prov_left_y = 344;
    g_layout.prov_note_y = 378;

    g_layout.footer_count = 3;
    g_layout.footer_y[0] = 412;
    g_layout.footer_y[1] = 428;
    g_layout.footer_y[2] = 444;
  }
}

void draw_boot_screen() {
  esp_chip_info_t info;
  std::memset(&info, 0, sizeof(info));
  esp_chip_info(&info);

  int cx = tft.width() / 2;
  int h = tft.height();
  int y = h / 2 - (h > 400 ? 80 : 100);
  char buf[72];

  text_mc(cx, y, "WingForce", kFontLarge, pal.cyan, pal.bg);
  y += 36;
  text_mc(cx, y, "WingForce_12v2x6_Extended", kFontSmall, pal.fg, pal.bg);
  y += 22;
  text_mc(cx, y, "WingForce 12v2x6 Extended", kFontSmall, pal.cyan, pal.bg);
  y += 24;
  snprintf(buf, sizeof(buf), "Version %s", WF_FIRMWARE_VERSION);
  text_mc(cx, y, buf, kFontSmall, pal.fg, pal.bg);
  y += 22;
  snprintf(buf, sizeof(buf), "Chip %s rev %u cores %u",
           chip_model_name(info.model), (unsigned)info.revision, (unsigned)info.cores);
  text_mc(cx, y, buf, kFontSmall, pal.fg, pal.bg);
  y += 22;
  snprintf(buf, sizeof(buf), "Flash %.1f MB  PSRAM %.1f MB",
           (double)ESP.getFlashChipSize() / (1024.0 * 1024.0),
           (double)ESP.getPsramSize() / (1024.0 * 1024.0));
  text_mc(cx, y, buf, kFontSmall, pal.fg, pal.bg);
  y += 22;
  snprintf(buf, sizeof(buf), "Free heap %u B", (unsigned)ESP.getFreeHeap());
  text_mc(cx, y, buf, kFontSmall, pal.fg, pal.bg);
  y += 24;
  text_mc(cx, y, "Starting dashboard...", kFontSmall, pal.dim, pal.bg);
}

void draw_static_all() {
  tft.fillRect(0, 0, g_layout.w, g_layout.strip_y, pal.header);
  text_tl(6, 1, "WINGFORCE 12V-2X6", kFontLarge, pal.fg, pal.header);
  char ver[24];
  snprintf(ver, sizeof(ver), "v%s", WF_FIRMWARE_VERSION);
  tft.setTextFont(kFontSmall);
  tft.setTextColor(pal.cyan, pal.header);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(ver, g_layout.w - 6, 6);
  tft.setTextDatum(TL_DATUM);

  for (int i = 0; i < 6; ++i) {
    char lbl[8];
    snprintf(lbl, sizeof(lbl), "CH-%c", (char)('A' + i));
    int ty = g_layout.row_y0 + i * g_layout.row_h + (g_layout.row_h - 16) / 2;
    text_tl(g_layout.ch_label_x, ty, lbl, kFontSmall, pal.dim, pal.bg);
  }
}

void draw_panel_static(bool overlay) {
  tft.fillRect(g_layout.panel_x, g_layout.panel_y, g_layout.panel_w, g_layout.panel_h, pal.panel);
  int lx = g_layout.panel_x + 8;
  if (overlay) {
    text_tl(lx, g_layout.prov_title_y, "WIFI SETUP", kFontLarge, pal.cyan, pal.panel);
    text_tl(lx, g_layout.prov_ssid_y, "SSID", kFontSmall, pal.dim, pal.panel);
    text_tl(lx, g_layout.prov_pass_y, "PASS", kFontSmall, pal.dim, pal.panel);
    text_tl(lx, g_layout.prov_url_y, "URL", kFontSmall, pal.dim, pal.panel);
    text_tl(lx, g_layout.prov_note_y, "Join AP, open URL", kFontSmall, pal.dim, pal.panel);
  } else {
    text_tl(lx, g_layout.p_total_label_y, "TOTAL POWER", kFontSmall, pal.dim, pal.panel);
    text_tl(lx, g_layout.p_rows[0], "CABLE", kFontSmall, pal.dim, pal.panel);
    text_tl(lx, g_layout.p_rows[1], "BOARD", kFontSmall, pal.dim, pal.panel);
    text_tl(lx, g_layout.p_rows[2], "FAN", kFontSmall, pal.dim, pal.panel);
    text_tl(lx, g_layout.p_rows[3], "SENSE", kFontSmall, pal.dim, pal.panel);
    text_tl(lx, g_layout.p_rows[4], "STATE", kFontSmall, pal.dim, pal.panel);
  }
}

uint16_t voltage_color(float v) {
  if (v < 11.2f || v > 12.7f) return pal.orange;
  return pal.fg;
}

uint16_t current_color(float i, float avg, float red_th, float orange_th) {
  if (i >= red_th) return pal.red;
  if (i >= orange_th) return pal.orange;
  if (avg > 0.1f && i < avg * 0.5f) return pal.blue;
  return pal.fg;
}

uint16_t temp_color(float t, float alarm_tmp) {
  if (t >= alarm_tmp) return pal.red;
  if (t >= alarm_tmp - 10.0f) return pal.orange;
  return pal.fg;
}

void format_fault_detail(uint8_t mask, char *buf, size_t len) {
  static const struct {
    uint8_t bit;
    const char *name;
  } kItems[4] = {
      {FAULT_INA_0X40, "INA40"},
      {FAULT_INA_0X41, "INA41"},
      {FAULT_TMP_BOARD_0X48, "T48"},
      {FAULT_TMP_CABLE_0X49, "T49"},
  };
  size_t used = 0;
  buf[0] = '\0';
  for (int i = 0; i < 4; ++i) {
    if (!(mask & kItems[i].bit)) continue;
    int n = snprintf(buf + used, len - used, "%s%s", used ? " " : "", kItems[i].name);
    if (n > 0) {
      used += (size_t)n;
      if (used >= len) used = len - 1;
    }
  }
}

void format_wifi_line(const NetworkStatus &ns, char *buf, size_t len) {
  if (ns.mode == WF_WIFI_STA || ns.mode == WF_WIFI_AP_STA) {
    if (ns.connected) {
      const char *ip = ns.ip[0] ? ns.ip : "0.0.0.0";
      if (ns.rssi_valid) snprintf(buf, len, "STA %.15s %ddBm", ip, (int)ns.rssi_dbm);
      else snprintf(buf, len, "STA %.15s", ip);
      return;
    }
  }
  switch (ns.mode) {
    case WF_WIFI_STA:
      if (ns.last_error[0]) snprintf(buf, len, "STA %.31s", ns.last_error);
      else snprintf(buf, len, "STA connecting");
      break;
    case WF_WIFI_AP:
    case WF_WIFI_AP_STA: {
      const char *ip = ns.ip[0] ? ns.ip : "192.168.4.1";
      snprintf(buf, len, "AP %.15s", ip);
      break;
    }
    case WF_WIFI_OFF:
    default:
      snprintf(buf, len, "WiFi OFF");
      break;
  }
}

void build_mdns_text(const NetworkStatus &ns, const AppConfig &cfg, char *buf, size_t len) {
  const char *name = ns.mdns[0] ? ns.mdns : (cfg.mdns_name[0] ? cfg.mdns_name : "wingforce-xxxx");
  if (std::strstr(name, ".local") != nullptr) snprintf(buf, len, "%.23s", name);
  else snprintf(buf, len, "%.23s.local", name);
}

void build_smp_line(const SensorSnapshot &snap, char *buf, size_t len) {
  uint8_t prof = snap.profile;
  if (prof >= PROFILE_COUNT) prof = PROFILE_BALANCED;
  const ProfileSpec *spec = profile_spec(prof);
  unsigned target = spec ? (unsigned)spec->target_hz : 0u;
  snprintf(buf, len, "SMP %s %uHz/%uHz", profile_name(prof), (unsigned)snap.rate_hz, target);
}

void build_alm_line(const SensorSnapshot &snap, char *buf, size_t len) {
  snprintf(buf, len, "ALM 0x%04X", (unsigned)(snap.alarm_flags & 0xFFFFu));
}

void refresh_strip(const SensorSnapshot &snap, uint32_t frame) {
  bool prot = snap.state == STATE_PROTECTED;
  bool warn = snap.state == STATE_WARNING || snap.alarm_flags != 0;
  uint16_t bg = pal.panel;
  uint16_t fg = pal.dim_green;
  const char *txt = "NORMAL";
  if (prot) {
    bg = pal.red;
    fg = pal.fg;
    txt = "PROTECTION TRIGGERED";
  } else if (warn) {
    if ((frame & 1u) == 0u) {
      bg = pal.red;
      fg = pal.fg;
    } else {
      bg = pal.maroon;
      fg = pal.orange;
    }
    txt = "WARNING";
  }
  tft.fillRect(0, g_layout.strip_y, g_layout.w, g_layout.body_y - g_layout.strip_y, bg);
  text_tl(6, g_layout.strip_y + 1, txt, kFontSmall, fg, bg);
}

void refresh_border(const SensorSnapshot &snap, uint32_t frame) {
  bool prot = snap.state == STATE_PROTECTED;
  bool warn = prot || snap.state == STATE_WARNING || snap.alarm_flags != 0;
  uint16_t col = pal.border;
  if (prot) col = pal.red;
  else if (warn) col = (frame & 1u) ? pal.border : pal.red;
  tft.drawRect(0, 0, g_layout.w, g_layout.h, col);
  tft.drawRect(1, 1, g_layout.w - 2, g_layout.h - 2, col);
}

void refresh_channels(const SensorSnapshot &snap, const AppConfig &cfg) {
  float red_th = cfg.alarm_current > 0.5f ? cfg.alarm_current : 12.0f;
  float orange_th = red_th * 0.75f;
  float avg = snap.avg_i;
  char vbuf[24];
  char ibuf[24];

  for (int ch = 0; ch < 6; ++ch) {
    int ry = g_layout.row_y0 + ch * g_layout.row_h;
    int ty = ry + (g_layout.row_h - 16) / 2;
    bool valid = (snap.ch_valid & (1u << ch)) != 0;
    float v = snap.v[ch];
    float i = snap.i[ch];
    if (valid && (!std::isfinite(v) || !std::isfinite(i))) valid = false;

    uint16_t vcol;
    uint16_t icol;
    if (valid) {
      snprintf(vbuf, sizeof(vbuf), "%.2f V", (double)v);
      snprintf(ibuf, sizeof(ibuf), "%.2f A", (double)i);
      vcol = voltage_color(v);
      icol = current_color(i, avg, red_th, orange_th);
    } else {
      snprintf(vbuf, sizeof(vbuf), "--.-- V");
      snprintf(ibuf, sizeof(ibuf), "--.-- A");
      vcol = pal.dim;
      icol = pal.dim;
    }

    draw_field(g_layout.ch_v_x, ty, g_layout.ch_val_w, 16, vbuf, kFontSmall, vcol, pal.bg);
    draw_field(g_layout.ch_i_x, ty, g_layout.ch_val_w, 16, ibuf, kFontSmall, icol, pal.bg);

    uint16_t sqc = pal.green;
    if (!valid || i >= red_th) sqc = pal.red;
    tft.fillRect(g_layout.ch_sq_x, ry + (g_layout.row_h - 12) / 2, 12, 12, sqc);
  }
}

void refresh_info(const SensorSnapshot &snap, const AppConfig &cfg, const NetworkStatus &net) {
  char buf[64];
  uint8_t fm = snap.fault_mask;

  uint16_t c0;
  if (fm) {
    snprintf(buf, sizeof(buf), "FAULT 0x%02X", (unsigned)fm);
    c0 = pal.red;
  } else if (snap.ch_valid == 0) {
    snprintf(buf, sizeof(buf), "NO SENSOR DATA");
    c0 = pal.orange;
  } else {
    snprintf(buf, sizeof(buf), "SENSORS OK");
    c0 = pal.green;
  }
  draw_field(g_layout.info_x, g_layout.info_y[0], g_layout.info_w, 16, buf, kFontSmall,
             c0, pal.bg);

  uint16_t c1 = pal.dim;
  if (fm) {
    char detail[32];
    format_fault_detail(fm, detail, sizeof(detail));
    snprintf(buf, sizeof(buf), "FAULT: %s", detail);
    c1 = pal.red;
  } else if (snap.test_warning || snap.test_protection) {
    if (snap.test_warning && snap.test_protection) snprintf(buf, sizeof(buf), "TEST WARN + PROT");
    else if (snap.test_warning) snprintf(buf, sizeof(buf), "TEST WARNING");
    else snprintf(buf, sizeof(buf), "TEST PROTECTION");
    c1 = pal.yellow;
  } else if (snap.sense_cut) {
    snprintf(buf, sizeof(buf), "SENSE CUT");
    c1 = pal.red;
  } else {
    snprintf(buf, sizeof(buf), "SENSE OK");
    c1 = pal.dim_green;
  }
  draw_field(g_layout.info_x, g_layout.info_y[1], g_layout.info_w, 16, buf, kFontSmall, c1, pal.bg);

  uint16_t c2 = pal.bg;
  if (cfg.ap_always && net.mode == WF_WIFI_AP_STA && !net.provisioning_ap) {
    const char *ssid = net.ap_ssid[0] ? net.ap_ssid : "WingForce";
    snprintf(buf, sizeof(buf), "AP DIRECT %.13s", ssid);
    c2 = pal.cyan;
  } else {
    buf[0] = '\0';
  }
  draw_field(g_layout.info_x, g_layout.info_y[2], g_layout.info_w, 16, buf, kFontSmall, c2, pal.bg);
}

void refresh_panel_summary(const SensorSnapshot &snap, const AppConfig &cfg) {
  char buf[48];
  int lx = g_layout.panel_x + 8;
  int vx = g_layout.panel_x + 64;
  int vw = g_layout.panel_x + g_layout.panel_w - 6 - vx;

  uint16_t pcol = pal.fg;
  if (snap.p_total >= 675.0f) pcol = pal.red;
  else if (snap.p_total >= 600.0f) pcol = pal.orange;
  snprintf(buf, sizeof(buf), "%.2f W", (double)snap.p_total);
  draw_field(lx, g_layout.p_total_val_y, g_layout.panel_w - 16, 26, buf, kFontLarge, pcol, pal.panel);

  bool cable_ok = (snap.temp_valid & 0x01) && std::isfinite(snap.t_cable);
  if (cable_ok) {
    snprintf(buf, sizeof(buf), "%.2f C", (double)snap.t_cable);
    draw_field(vx, g_layout.p_rows[0], vw, 16, buf, kFontSmall,
               temp_color(snap.t_cable, cfg.alarm_tmp), pal.panel);
  } else {
    draw_field(vx, g_layout.p_rows[0], vw, 16, "--", kFontSmall, pal.dim, pal.panel);
  }

  bool board_ok = (snap.temp_valid & 0x02) && std::isfinite(snap.t_board);
  if (board_ok) {
    snprintf(buf, sizeof(buf), "%.2f C", (double)snap.t_board);
    draw_field(vx, g_layout.p_rows[1], vw, 16, buf, kFontSmall,
               temp_color(snap.t_board, cfg.alarm_tmp), pal.panel);
  } else {
    draw_field(vx, g_layout.p_rows[1], vw, 16, "--", kFontSmall, pal.dim, pal.panel);
  }

  int fy = g_layout.p_rows[2];
  uint16_t fan_col = snap.fan_on ? pal.green : pal.gray;
  tft.fillRect(vx, fy + 2, 12, 12, fan_col);
  draw_field(vx + 18, fy, 32, 16, snap.fan_on ? "ON" : "OFF", kFontSmall,
             snap.fan_on ? pal.green : pal.dim, pal.panel);
  const char *mode;
  if (cfg.fan_control_type == FAN_ALWAYS_OFF) mode = "FORCED OFF";
  else if (cfg.fan_control_type == FAN_ALWAYS_ON) mode = "FORCED ON";
  else mode = "AUTO";
  draw_field(vx + 56, fy, vw - 56, 16, mode, kFontSmall, pal.dim, pal.panel);

  bool cut = snap.sense_cut != 0;
  draw_field(vx, g_layout.p_rows[3], vw, 16, cut ? "CUT" : "OK", kFontSmall,
             cut ? pal.red : pal.green, pal.panel);

  const char *st;
  uint16_t stc;
  if (snap.state == STATE_PROTECTED) {
    st = "PROTECTED";
    stc = pal.red;
  } else if (snap.state == STATE_WARNING || snap.alarm_flags != 0) {
    st = "WARNING";
    stc = pal.orange;
  } else {
    st = "NORMAL";
    stc = pal.green;
  }
  draw_field(vx, g_layout.p_rows[4], vw, 16, st, kFontSmall, stc, pal.panel);
}

void refresh_panel_provision(const NetworkStatus &net) {
  char buf[48];
  int lx = g_layout.panel_x + 8;
  int vx = g_layout.panel_x + 64;
  int vw = g_layout.panel_x + g_layout.panel_w - 6 - vx;

  const char *ssid = net.ap_ssid[0] ? net.ap_ssid : "WingForce-XXXX";
  snprintf(buf, sizeof(buf), "%.20s", ssid);
  draw_field(vx, g_layout.prov_ssid_y, vw, 16, buf, kFontSmall, pal.cyan, pal.panel);

  const char *pass = net.ap_password[0] ? net.ap_password : "--------";
  snprintf(buf, sizeof(buf), "%.15s", pass);
  draw_field(vx, g_layout.prov_pass_y, vw, 16, buf, kFontSmall, pal.fg, pal.panel);

  snprintf(buf, sizeof(buf), "http://192.168.4.1");
  draw_field(vx, g_layout.prov_url_y, vw, 16, buf, kFontSmall, pal.fg, pal.panel);

  unsigned secs = (unsigned)net.ap_window_remaining_s;
  uint16_t col = pal.cyan;
  if (secs <= 15 || !net.ap_window_open) col = pal.red;
  else if (secs <= 60) col = pal.orange;
  snprintf(buf, sizeof(buf), "LEFT %us", secs);
  draw_field(lx, g_layout.prov_left_y, g_layout.panel_w - 16, 26, buf, kFontLarge, col, pal.panel);
}

void refresh_footer(const SensorSnapshot &snap, const AppConfig &cfg, const NetworkStatus &net) {
  char wifi[64];
  format_wifi_line(net, wifi, sizeof(wifi));
  char mdns[40];
  build_mdns_text(net, cfg, mdns, sizeof(mdns));
  char smp[48];
  build_smp_line(snap, smp, sizeof(smp));
  char alm[24];
  build_alm_line(snap, alm, sizeof(alm));

  uint16_t wcol = pal.fg;
  if (net.mode == WF_WIFI_OFF) wcol = pal.dim;
  else if (net.provisioning_ap) wcol = pal.orange;
  else if (net.mode == WF_WIFI_STA && !net.connected) wcol = pal.orange;

  uint16_t acol = pal.dim;
  if (snap.state == STATE_PROTECTED || (snap.alarm_flags & AF_PROTECTION)) acol = pal.red;
  else if (snap.alarm_flags != 0) acol = pal.orange;

  if (g_layout.landscape) {
    draw_field(4, g_layout.footer_y[0], 290, 16, wifi, kFontSmall, wcol, pal.bg);
    draw_field_right(298, g_layout.footer_y[0], 176, 16, mdns, kFontSmall, pal.cyan, pal.bg);
    draw_field(4, g_layout.footer_y[1], 220, 16, smp, kFontSmall, pal.fg, pal.bg);
    draw_field(228, g_layout.footer_y[1], 246, 16, alm, kFontSmall, acol, pal.bg);
  } else {
    draw_field(2, g_layout.footer_y[0], g_layout.w - 4, 16, wifi, kFontSmall, wcol, pal.bg);
    draw_field(2, g_layout.footer_y[1], g_layout.w - 4, 16, mdns, kFontSmall, pal.cyan, pal.bg);
    draw_field(2, g_layout.footer_y[2], 214, 16, smp, kFontSmall, pal.fg, pal.bg);
    draw_field(218, g_layout.footer_y[2], 98, 16, alm, kFontSmall, acol, pal.bg);
  }
}

void render_frame(const SensorSnapshot &snap, const AppConfig &cfg, const NetworkStatus &net,
                  bool overlay, bool panel_dirty) {
  if (panel_dirty) draw_panel_static(overlay);
  refresh_strip(snap, g_frame);
  refresh_channels(snap, cfg);
  refresh_info(snap, cfg, net);
  if (overlay) refresh_panel_provision(net);
  else refresh_panel_summary(snap, cfg);
  refresh_footer(snap, cfg, net);
  refresh_border(snap, g_frame);
}

void display_task_entry(void *arg) {
  (void)arg;
  tft.init();
  pinMode(TFT_CS, OUTPUT);
  digitalWrite(TFT_CS, HIGH);
  pinMode(TFT_DC, OUTPUT);
  palette_init();
  tft.setTextSize(1);

  AppConfig cfg = config_snapshot();
  g_rotation = normalize_rotation(cfg.screen_rotation);
  tft.setRotation(g_rotation);

  tft.fillScreen(pal.bg);
  draw_boot_screen();
  vTaskDelay(pdMS_TO_TICKS(1200));

  tft.fillScreen(pal.bg);
  compute_layout(tft.width(), tft.height());
  draw_static_all();
  g_overlay_valid = false;
  g_overlay_active = false;

  bool first = true;
  for (;;) {
    if (!first) {
      if (xSemaphoreTake(s_cap_req_sem, pdMS_TO_TICKS(250)) == pdTRUE) {
        capture_service_loop();
      }
    }
    first = false;
    g_frame++;

    cfg = config_snapshot();
    uint8_t rot = normalize_rotation(cfg.screen_rotation);
    if (rot != g_rotation) {
      g_rotation = rot;
      tft.setRotation(g_rotation);
      tft.fillScreen(pal.bg);
      compute_layout(tft.width(), tft.height());
      g_overlay_valid = false;
      draw_static_all();
    }

    SensorSnapshot snap = snapshot_read();
    NetworkStatus net = network_status();
    bool overlay = net.provisioning_ap;
    bool panel_dirty = (!g_overlay_valid) || (overlay != g_overlay_active);
    if (panel_dirty) {
      g_overlay_active = overlay;
      g_overlay_valid = true;
    }
    render_frame(snap, cfg, net, overlay, panel_dirty);
  }
}

}  // namespace

void task_display_start() {
  if (!s_cap_req_sem) s_cap_req_sem = xSemaphoreCreateBinary();
  if (!s_cap_done_sem) s_cap_done_sem = xSemaphoreCreateBinary();
  xTaskCreatePinnedToCore(display_task_entry, "display", 8192, nullptr, 4, nullptr, 0);
}

bool display_capture_is_busy() {
  bool busy = false;
  portENTER_CRITICAL(&s_cap_client_mux);
  busy = s_cap_client_active;
  portEXIT_CRITICAL(&s_cap_client_mux);
  return busy;
}

bool display_capture_begin(uint16_t *width, uint16_t *height, uint32_t timeout_ms) {
  if (!width || !height || !s_cap_req_sem || !s_cap_done_sem) return false;
  portENTER_CRITICAL(&s_cap_client_mux);
  if (s_cap_client_active) {
    portEXIT_CRITICAL(&s_cap_client_mux);
    return false;
  }
  s_cap_client_active = true;
  portEXIT_CRITICAL(&s_cap_client_mux);

  while (xSemaphoreTake(s_cap_done_sem, 0) == pdTRUE) {
  }
  s_cap_cmd = CAP_CMD_START;
  xSemaphoreGive(s_cap_req_sem);
  if (xSemaphoreTake(s_cap_done_sem, pdMS_TO_TICKS(timeout_ms ? timeout_ms : 1500)) != pdTRUE ||
      !s_cap_ok || s_cap_w == 0 || s_cap_h == 0) {
    portENTER_CRITICAL(&s_cap_client_mux);
    s_cap_client_active = false;
    portEXIT_CRITICAL(&s_cap_client_mux);
    return false;
  }
  *width = s_cap_w;
  *height = s_cap_h;
  return true;
}

bool display_capture_next(const uint8_t **rgb24, size_t *len, uint32_t timeout_ms) {
  if (!rgb24 || !len) return false;
  *rgb24 = nullptr;
  *len = 0;
  if (!s_cap_req_sem || !s_cap_done_sem) return false;
  bool active = false;
  portENTER_CRITICAL(&s_cap_client_mux);
  active = s_cap_client_active;
  portEXIT_CRITICAL(&s_cap_client_mux);
  if (!active) return false;

  while (xSemaphoreTake(s_cap_done_sem, 0) == pdTRUE) {
  }
  s_cap_cmd = CAP_CMD_NEXT;
  xSemaphoreGive(s_cap_req_sem);
  if (xSemaphoreTake(s_cap_done_sem, pdMS_TO_TICKS(timeout_ms ? timeout_ms : 2500)) != pdTRUE) return false;
  if (!s_cap_ok) return false;
  *rgb24 = s_cap_buf;
  *len = s_cap_len;
  return true;
}

void display_capture_end() {
  bool active = false;
  portENTER_CRITICAL(&s_cap_client_mux);
  active = s_cap_client_active;
  s_cap_client_active = false;
  portEXIT_CRITICAL(&s_cap_client_mux);
  if (!active || !s_cap_req_sem || !s_cap_done_sem) return;
  while (xSemaphoreTake(s_cap_done_sem, 0) == pdTRUE) {
  }
  s_cap_cmd = CAP_CMD_END;
  xSemaphoreGive(s_cap_req_sem);
  xSemaphoreTake(s_cap_done_sem, pdMS_TO_TICKS(1000));
}
