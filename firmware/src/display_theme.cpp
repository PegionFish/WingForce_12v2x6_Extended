#include "display_theme.h"

#include "board.h"
#include "app_state.h"
#include "config.h"
#include "network.h"

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <esp_chip_info.h>

#include "display_theme_data.h"
#include "cjk_font_data.h"

namespace {

// ---------------------------------------------------------------- registry
// Handwritten theme registry (names from tft-theme-contract.md section 2).
// Theme 0 boot screen reads the name from here; no generated data involved.
struct TftThemeName {
  const char *en;
  const char *zh;
};

const TftThemeName kThemeRegistry[TFT_THEME_COUNT] = {
    {"CLASSIC DARK", "深色工业"},
    {"PAPER LIGHT", "浅色纸感"},
    {"HIGH CONTRAST", "高对比"},
    {"GRAY ALARM", "灰阶告警"},
    {"NIGHT AMBER", "夜视琥珀"},
    {"MONO E-PAPER", "单色电子纸"},
};

// >>> THEME 0 HANDWRITTEN SECTION (must not reference generated data) >>>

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
uint32_t g_frame = 0;
bool g_overlay_valid = false;
bool g_overlay_active = false;

const uint8_t kFontSmall = 2;
const uint8_t kFontLarge = 4;

void palette_init(TFT_eSPI &tft) {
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

// ---------------------------------------------------------------- mixed text
// ASCII runs use the TFT_eSPI bitmap fonts (1/2/4/6, TL datum at a computed
// origin); non-ASCII characters are looked up in cjk_font_data.h (binary
// search), expanded into one static 16x16 RGB565 buffer with fg/bg and
// pushed with pushImage().  No dynamic allocation.
uint16_t s_cjk_pixels[CJK_FONT_WIDTH * CJK_FONT_HEIGHT];  // 512 B static frame buffer

int mixed_font_height(uint8_t font) {
  switch (font) {
    case 1: return 8;
    case 2: return 16;
    case 4: return 26;
    case 6: return 48;
    default: return 8;
  }
}

const uint16_t *cjk_find_bitmap(uint16_t cp) {
  int lo = 0;
  int hi = (int)CJK_FONT_COUNT - 1;
  while (lo <= hi) {
    int mid = (lo + hi) >> 1;
    uint16_t v = kCjkCodepoints[mid];
    if (v == cp) return &kCjkBitmaps[kCjkOffsets[mid]];
    if (v < cp) lo = mid + 1;
    else hi = mid - 1;
  }
  return nullptr;
}

const char *mixed_utf8_next(const char *p, uint32_t &cp) {
  uint8_t c = (uint8_t)*p;
  if (c < 0x80) {
    cp = c;
    return p + 1;
  }
  uint32_t v = 0;
  int extra = 0;
  if ((c & 0xE0u) == 0xC0u) {
    v = c & 0x1Fu;
    extra = 1;
  } else if ((c & 0xF0u) == 0xE0u) {
    v = c & 0x0Fu;
    extra = 2;
  } else if ((c & 0xF8u) == 0xF0u) {
    v = c & 0x07u;
    extra = 3;
  } else {
    cp = 0xFFFDu;
    return p + 1;
  }
  for (int i = 0; i < extra; ++i) {
    uint8_t n = (uint8_t)p[1 + i];
    if ((n & 0xC0u) != 0x80u) {
      cp = 0xFFFDu;
      return p + 1 + i;
    }
    v = (v << 6) | (n & 0x3Fu);
  }
  cp = v;
  return p + 1 + extra;
}

// Width = sum of ASCII run textWidth() + CJK_FONT_WIDTH per non-ASCII char.
int mixed_text_width(TFT_eSPI &tft, const char *s, uint8_t font) {
  if (!s) return 0;
  if (font == 0) font = 2;
  char seg[96];
  int total = 0;
  const char *p = s;
  while (*p) {
    uint8_t c = (uint8_t)*p;
    if (c < 0x80) {
      size_t n = 0;
      while (n < sizeof(seg) - 1) {
        uint8_t cc = (uint8_t)p[n];
        if (cc < 0x20 || cc >= 0x80) break;
        n++;
      }
      if (n == 0) {
        p++;
        continue;
      }
      std::memcpy(seg, p, n);
      seg[n] = '\0';
      total += (int)tft.textWidth(seg, font);
      p += n;
    } else {
      uint32_t cp = 0;
      p = mixed_utf8_next(p, cp);
      total += CJK_FONT_WIDTH;
    }
  }
  return total;
}

void mixed_draw_text(TFT_eSPI &tft, int x, int y, const char *s, uint8_t font, uint16_t fg, uint16_t bg) {
  if (!s) return;
  if (font == 0) font = 2;
  char seg[96];
  int cx = x;
  const char *p = s;
  while (*p) {
    uint8_t c = (uint8_t)*p;
    if (c < 0x80) {
      size_t n = 0;
      while (n < sizeof(seg) - 1) {
        uint8_t cc = (uint8_t)p[n];
        if (cc < 0x20 || cc >= 0x80) break;
        n++;
      }
      if (n == 0) {
        p++;
        continue;
      }
      std::memcpy(seg, p, n);
      seg[n] = '\0';
      tft.setTextFont(font);
      tft.setTextColor(fg, bg);
      tft.setTextDatum(TL_DATUM);
      tft.drawString(seg, cx, y);
      cx += (int)tft.textWidth(seg, font);
      p += n;
    } else {
      uint32_t cp = 0;
      p = mixed_utf8_next(p, cp);
      const uint16_t *bm = (cp <= 0xFFFFu) ? cjk_find_bitmap((uint16_t)cp) : nullptr;
      for (int row = 0; row < CJK_FONT_HEIGHT; ++row) {
        uint16_t bits = bm ? bm[row] : 0;
        for (int col = 0; col < CJK_FONT_WIDTH; ++col) {
          s_cjk_pixels[row * CJK_FONT_WIDTH + col] =
              (bits & (uint16_t)(0x8000u >> col)) ? fg : bg;
        }
      }
      // Font 4 baseline is 19, CJK baseline is 13 -> +6 px (vertically centred
      // for the 26 px row, same as the design mockups); font 2 is top-aligned.
      int top = (font == 4) ? (y + 6) : y;
      bool prevSwap = tft.getSwapBytes();
      tft.setSwapBytes(true);
      tft.pushImage(cx, top, CJK_FONT_WIDTH, CJK_FONT_HEIGHT, s_cjk_pixels);
      tft.setSwapBytes(prevSwap);
      cx += CJK_FONT_WIDTH;
    }
  }
}

void text_tl(TFT_eSPI &tft, int x, int y, const char *s, uint8_t font, uint16_t fg, uint16_t bg) {
  mixed_draw_text(tft, x, y, s, font, fg, bg);
}

void text_mc(TFT_eSPI &tft, int x, int y, const char *s, uint8_t font, uint16_t fg, uint16_t bg) {
  int tw = mixed_text_width(tft, s, font);
  int th = mixed_font_height(font);
  mixed_draw_text(tft, x - tw / 2, y - th / 2, s, font, fg, bg);
}

void draw_field(TFT_eSPI &tft, int x, int y, int w, int h, const char *s, uint8_t font, uint16_t fg, uint16_t bg) {
  tft.fillRect(x, y, w, h, bg);
  text_tl(tft, x + 1, y, s, font, fg, bg);
}

void draw_field_right(TFT_eSPI &tft, int x, int y, int w, int h, const char *s, uint8_t font, uint16_t fg, uint16_t bg) {
  tft.fillRect(x, y, w, h, bg);
  int tw = mixed_text_width(tft, s, font);
  mixed_draw_text(tft, x + w - 1 - tw, y, s, font, fg, bg);
}

const char *t0_str(uint8_t lang, TftClassicKey key) {
  uint8_t l = tft_lang_normalize((int32_t)lang);
  return kTftClassicStrings[l][key];
}

const char *t0_profile_name(uint8_t lang, uint8_t prof) {
  switch (prof) {
    case PROFILE_COMPAT: return t0_str(lang, TFT_CLASSIC_PROF_COMPAT);
    case PROFILE_PERFORMANCE: return t0_str(lang, TFT_CLASSIC_PROF_PERFORMANCE);
    case PROFILE_EXPERIMENTAL: return t0_str(lang, TFT_CLASSIC_PROF_EXPERIMENTAL);
    case PROFILE_BALANCED:
    default: return t0_str(lang, TFT_CLASSIC_PROF_BALANCED);
  }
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

void draw_boot_screen(TFT_eSPI &tft, uint8_t lang) {
  esp_chip_info_t info;
  std::memset(&info, 0, sizeof(info));
  esp_chip_info(&info);

  int cx = tft.width() / 2;
  int h = tft.height();
  int y = h / 2 - (h > 400 ? 80 : 100);
  char buf[72];

  text_mc(tft, cx, y, t0_str(lang, TFT_CLASSIC_BOOT_BRAND), kFontLarge, pal.cyan, pal.bg);
  y += 36;
  text_mc(tft, cx, y, t0_str(lang, TFT_CLASSIC_BOOT_PRODUCT_ID), kFontSmall, pal.fg, pal.bg);
  y += 22;
  text_mc(tft, cx, y, t0_str(lang, TFT_CLASSIC_BOOT_PRODUCT), kFontSmall, pal.cyan, pal.bg);
  y += 24;
  snprintf(buf, sizeof(buf), t0_str(lang, TFT_CLASSIC_BOOT_VERSION_FMT), WF_FIRMWARE_VERSION);
  text_mc(tft, cx, y, buf, kFontSmall, pal.fg, pal.bg);
  y += 22;
  snprintf(buf, sizeof(buf), t0_str(lang, TFT_CLASSIC_BOOT_CHIP_FMT),
           chip_model_name(info.model), (unsigned)info.revision, (unsigned)info.cores);
  text_mc(tft, cx, y, buf, kFontSmall, pal.fg, pal.bg);
  y += 22;
  snprintf(buf, sizeof(buf), t0_str(lang, TFT_CLASSIC_BOOT_FLASH_FMT),
           (double)ESP.getFlashChipSize() / (1024.0 * 1024.0),
           (double)ESP.getPsramSize() / (1024.0 * 1024.0));
  text_mc(tft, cx, y, buf, kFontSmall, pal.fg, pal.bg);
  y += 22;
  snprintf(buf, sizeof(buf), t0_str(lang, TFT_CLASSIC_BOOT_HEAP_FMT), (unsigned)ESP.getFreeHeap());
  text_mc(tft, cx, y, buf, kFontSmall, pal.fg, pal.bg);
  y += 24;
  text_mc(tft, cx, y, t0_str(lang, TFT_CLASSIC_BOOT_STARTING), kFontSmall, pal.dim, pal.bg);
  y += 40;
  const char *theme_name = (tft_lang_normalize((int32_t)lang) == 0) ? tft_theme_name_zh(0)
                                                                    : tft_theme_name_en(0);
  text_mc(tft, cx, y, theme_name, kFontSmall, pal.cyan, pal.bg);
}

void draw_static_all(TFT_eSPI &tft, uint8_t lang) {
  tft.fillRect(0, 0, g_layout.w, g_layout.strip_y, pal.header);
  text_tl(tft, 6, 1, t0_str(lang, TFT_CLASSIC_TITLE), kFontLarge, pal.fg, pal.header);
  char ver[24];
  snprintf(ver, sizeof(ver), "v%s", WF_FIRMWARE_VERSION);
  int vw = mixed_text_width(tft, ver, kFontSmall);
  mixed_draw_text(tft, g_layout.w - 6 - vw, 6, ver, kFontSmall, pal.cyan, pal.header);

  for (int i = 0; i < 6; ++i) {
    char lbl[8];
    snprintf(lbl, sizeof(lbl), t0_str(lang, TFT_CLASSIC_CH_LABEL_FMT), (char)('A' + i));
    int ty = g_layout.row_y0 + i * g_layout.row_h + (g_layout.row_h - 16) / 2;
    text_tl(tft, g_layout.ch_label_x, ty, lbl, kFontSmall, pal.dim, pal.bg);
  }
}

void draw_panel_static(TFT_eSPI &tft, bool overlay, uint8_t lang) {
  tft.fillRect(g_layout.panel_x, g_layout.panel_y, g_layout.panel_w, g_layout.panel_h, pal.panel);
  int lx = g_layout.panel_x + 8;
  if (overlay) {
    text_tl(tft, lx, g_layout.prov_title_y, t0_str(lang, TFT_CLASSIC_PROV_TITLE), kFontLarge, pal.cyan, pal.panel);
    text_tl(tft, lx, g_layout.prov_ssid_y, t0_str(lang, TFT_CLASSIC_PROV_SSID), kFontSmall, pal.dim, pal.panel);
    text_tl(tft, lx, g_layout.prov_pass_y, t0_str(lang, TFT_CLASSIC_PROV_PASS), kFontSmall, pal.dim, pal.panel);
    text_tl(tft, lx, g_layout.prov_url_y, t0_str(lang, TFT_CLASSIC_PROV_URL), kFontSmall, pal.dim, pal.panel);
    text_tl(tft, lx, g_layout.prov_note_y, t0_str(lang, TFT_CLASSIC_PROV_NOTE), kFontSmall, pal.dim, pal.panel);
  } else {
    text_tl(tft, lx, g_layout.p_total_label_y, t0_str(lang, TFT_CLASSIC_PANEL_TOTAL), kFontSmall, pal.dim, pal.panel);
    text_tl(tft, lx, g_layout.p_rows[0], t0_str(lang, TFT_CLASSIC_PANEL_CABLE), kFontSmall, pal.dim, pal.panel);
    text_tl(tft, lx, g_layout.p_rows[1], t0_str(lang, TFT_CLASSIC_PANEL_BOARD), kFontSmall, pal.dim, pal.panel);
    text_tl(tft, lx, g_layout.p_rows[2], t0_str(lang, TFT_CLASSIC_PANEL_FAN), kFontSmall, pal.dim, pal.panel);
    text_tl(tft, lx, g_layout.p_rows[3], t0_str(lang, TFT_CLASSIC_PANEL_SENSE), kFontSmall, pal.dim, pal.panel);
    text_tl(tft, lx, g_layout.p_rows[4], t0_str(lang, TFT_CLASSIC_PANEL_STATE), kFontSmall, pal.dim, pal.panel);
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

void format_wifi_line(const NetworkStatus &ns, uint8_t lang, char *buf, size_t len) {
  if (ns.mode == WF_WIFI_STA || ns.mode == WF_WIFI_AP_STA) {
    if (ns.connected) {
      const char *ip = ns.ip[0] ? ns.ip : "0.0.0.0";
      if (ns.rssi_valid) {
        snprintf(buf, len, t0_str(lang, TFT_CLASSIC_WIFI_STA_FMT), ip, (int)ns.rssi_dbm);
      } else {
        snprintf(buf, len, t0_str(lang, TFT_CLASSIC_WIFI_STA_NORSSI_FMT), ip);
      }
      return;
    }
  }
  switch (ns.mode) {
    case WF_WIFI_STA:
      if (ns.last_error[0]) {
        snprintf(buf, len, t0_str(lang, TFT_CLASSIC_WIFI_STA_ERR_FMT), ns.last_error);
      } else {
        snprintf(buf, len, "%s", t0_str(lang, TFT_CLASSIC_WIFI_STA_CONNECTING));
      }
      break;
    case WF_WIFI_AP:
    case WF_WIFI_AP_STA: {
      const char *ip = ns.ip[0] ? ns.ip : "192.168.4.1";
      snprintf(buf, len, t0_str(lang, TFT_CLASSIC_WIFI_AP_FMT), ip);
      break;
    }
    case WF_WIFI_OFF:
    default:
      snprintf(buf, len, "%s", t0_str(lang, TFT_CLASSIC_WIFI_OFF));
      break;
  }
}

void build_mdns_text(const NetworkStatus &ns, const AppConfig &cfg, char *buf, size_t len) {
  const char *name = ns.mdns[0] ? ns.mdns : (cfg.mdns_name[0] ? cfg.mdns_name : "wingforce-xxxx");
  if (std::strstr(name, ".local") != nullptr) snprintf(buf, len, "%.23s", name);
  else snprintf(buf, len, "%.23s.local", name);
}

void build_smp_line(const SensorSnapshot &snap, uint8_t lang, char *buf, size_t len) {
  uint8_t prof = snap.profile;
  if (prof >= PROFILE_COUNT) prof = PROFILE_BALANCED;
  const ProfileSpec *spec = profile_spec(prof);
  unsigned target = spec ? (unsigned)spec->target_hz : 0u;
  snprintf(buf, len, t0_str(lang, TFT_CLASSIC_SMP_FMT), t0_profile_name(lang, prof),
           (unsigned)snap.rate_hz, target);
}

void build_alm_line(const SensorSnapshot &snap, uint8_t lang, char *buf, size_t len) {
  snprintf(buf, len, t0_str(lang, TFT_CLASSIC_ALM_FMT), (unsigned)(snap.alarm_flags & 0xFFFFu));
}

void refresh_strip(TFT_eSPI &tft, const SensorSnapshot &snap, uint32_t frame, uint8_t lang) {
  bool prot = snap.state == STATE_PROTECTED;
  bool warn = snap.state == STATE_WARNING || snap.alarm_flags != 0;
  uint16_t bg = pal.panel;
  uint16_t fg = pal.dim_green;
  const char *txt = t0_str(lang, TFT_CLASSIC_STRIP_NORMAL);
  if (prot) {
    bg = pal.red;
    fg = pal.fg;
    txt = t0_str(lang, TFT_CLASSIC_STRIP_PROTECTED);
  } else if (warn) {
    if ((frame & 1u) == 0u) {
      bg = pal.red;
      fg = pal.fg;
    } else {
      bg = pal.maroon;
      fg = pal.orange;
    }
    txt = t0_str(lang, TFT_CLASSIC_STRIP_WARNING);
  }
  tft.fillRect(0, g_layout.strip_y, g_layout.w, g_layout.body_y - g_layout.strip_y, bg);
  text_tl(tft, 6, g_layout.strip_y + 1, txt, kFontSmall, fg, bg);
}

void refresh_border(TFT_eSPI &tft, const SensorSnapshot &snap, uint32_t frame) {
  bool prot = snap.state == STATE_PROTECTED;
  bool warn = prot || snap.state == STATE_WARNING || snap.alarm_flags != 0;
  uint16_t col = pal.border;
  if (prot) col = pal.red;
  else if (warn) col = (frame & 1u) ? pal.border : pal.red;
  tft.drawRect(0, 0, g_layout.w, g_layout.h, col);
  tft.drawRect(1, 1, g_layout.w - 2, g_layout.h - 2, col);
}

void refresh_channels(TFT_eSPI &tft, const SensorSnapshot &snap, const AppConfig &cfg, uint8_t lang) {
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
      snprintf(vbuf, sizeof(vbuf), t0_str(lang, TFT_CLASSIC_VAL_V_FMT), (double)v);
      snprintf(ibuf, sizeof(ibuf), t0_str(lang, TFT_CLASSIC_VAL_I_FMT), (double)i);
      vcol = voltage_color(v);
      icol = current_color(i, avg, red_th, orange_th);
    } else {
      snprintf(vbuf, sizeof(vbuf), "%s", t0_str(lang, TFT_CLASSIC_VAL_V_NA));
      snprintf(ibuf, sizeof(ibuf), "%s", t0_str(lang, TFT_CLASSIC_VAL_I_NA));
      vcol = pal.dim;
      icol = pal.dim;
    }

    draw_field(tft, g_layout.ch_v_x, ty, g_layout.ch_val_w, 16, vbuf, kFontSmall, vcol, pal.bg);
    draw_field(tft, g_layout.ch_i_x, ty, g_layout.ch_val_w, 16, ibuf, kFontSmall, icol, pal.bg);

    uint16_t sqc = pal.green;
    if (!valid || i >= red_th) sqc = pal.red;
    tft.fillRect(g_layout.ch_sq_x, ry + (g_layout.row_h - 12) / 2, 12, 12, sqc);
  }
}

void refresh_info(TFT_eSPI &tft, const SensorSnapshot &snap, const AppConfig &cfg, const NetworkStatus &net,
                  uint8_t lang) {
  char buf[64];
  uint8_t fm = snap.fault_mask;

  uint16_t c0;
  if (fm) {
    snprintf(buf, sizeof(buf), t0_str(lang, TFT_CLASSIC_INFO_FAULT_FMT), (unsigned)fm);
    c0 = pal.red;
  } else if (snap.ch_valid == 0) {
    snprintf(buf, sizeof(buf), "%s", t0_str(lang, TFT_CLASSIC_INFO_NO_DATA));
    c0 = pal.orange;
  } else {
    snprintf(buf, sizeof(buf), "%s", t0_str(lang, TFT_CLASSIC_INFO_SENSORS_OK));
    c0 = pal.green;
  }
  draw_field(tft, g_layout.info_x, g_layout.info_y[0], g_layout.info_w, 16, buf, kFontSmall,
             c0, pal.bg);

  uint16_t c1 = pal.dim;
  if (fm) {
    char detail[32];
    format_fault_detail(fm, detail, sizeof(detail));
    snprintf(buf, sizeof(buf), t0_str(lang, TFT_CLASSIC_INFO2_FAULT_FMT), detail);
    c1 = pal.red;
  } else if (snap.test_warning || snap.test_protection) {
    if (snap.test_warning && snap.test_protection) {
      snprintf(buf, sizeof(buf), "%s", t0_str(lang, TFT_CLASSIC_INFO2_TEST_BOTH));
    } else if (snap.test_warning) {
      snprintf(buf, sizeof(buf), "%s", t0_str(lang, TFT_CLASSIC_INFO2_TEST_WARNING));
    } else {
      snprintf(buf, sizeof(buf), "%s", t0_str(lang, TFT_CLASSIC_INFO2_TEST_PROTECTION));
    }
    c1 = pal.yellow;
  } else if (snap.sense_cut) {
    snprintf(buf, sizeof(buf), "%s", t0_str(lang, TFT_CLASSIC_INFO2_SENSE_CUT));
    c1 = pal.red;
  } else {
    snprintf(buf, sizeof(buf), "%s", t0_str(lang, TFT_CLASSIC_INFO2_SENSE_OK));
    c1 = pal.dim_green;
  }
  draw_field(tft, g_layout.info_x, g_layout.info_y[1], g_layout.info_w, 16, buf, kFontSmall, c1, pal.bg);

  uint16_t c2 = pal.bg;
  if (cfg.ap_always && net.mode == WF_WIFI_AP_STA && !net.provisioning_ap) {
    const char *ssid = net.ap_ssid[0] ? net.ap_ssid : "WingForce";
    snprintf(buf, sizeof(buf), t0_str(lang, TFT_CLASSIC_INFO3_AP_DIRECT_FMT), ssid);
    c2 = pal.cyan;
  } else {
    buf[0] = '\0';
  }
  draw_field(tft, g_layout.info_x, g_layout.info_y[2], g_layout.info_w, 16, buf, kFontSmall, c2, pal.bg);
}

void refresh_panel_summary(TFT_eSPI &tft, const SensorSnapshot &snap, const AppConfig &cfg, uint8_t lang) {
  char buf[48];
  int lx = g_layout.panel_x + 8;
  int vx = g_layout.panel_x + 64;
  int vw = g_layout.panel_x + g_layout.panel_w - 6 - vx;

  uint16_t pcol = pal.fg;
  if (snap.p_total >= 675.0f) pcol = pal.red;
  else if (snap.p_total >= 600.0f) pcol = pal.orange;
  snprintf(buf, sizeof(buf), t0_str(lang, TFT_CLASSIC_P_TOTAL_FMT), (double)snap.p_total);
  draw_field(tft, lx, g_layout.p_total_val_y, g_layout.panel_w - 16, 26, buf, kFontLarge, pcol, pal.panel);

  bool cable_ok = (snap.temp_valid & 0x01) && std::isfinite(snap.t_cable);
  if (cable_ok) {
    snprintf(buf, sizeof(buf), "%.2f C", (double)snap.t_cable);
    draw_field(tft, vx, g_layout.p_rows[0], vw, 16, buf, kFontSmall,
               temp_color(snap.t_cable, cfg.alarm_tmp), pal.panel);
  } else {
    draw_field(tft, vx, g_layout.p_rows[0], vw, 16, t0_str(lang, TFT_CLASSIC_P_NA), kFontSmall,
               pal.dim, pal.panel);
  }

  bool board_ok = (snap.temp_valid & 0x02) && std::isfinite(snap.t_board);
  if (board_ok) {
    snprintf(buf, sizeof(buf), "%.2f C", (double)snap.t_board);
    draw_field(tft, vx, g_layout.p_rows[1], vw, 16, buf, kFontSmall,
               temp_color(snap.t_board, cfg.alarm_tmp), pal.panel);
  } else {
    draw_field(tft, vx, g_layout.p_rows[1], vw, 16, t0_str(lang, TFT_CLASSIC_P_NA), kFontSmall,
               pal.dim, pal.panel);
  }

  int fy = g_layout.p_rows[2];
  uint16_t fan_col = snap.fan_on ? pal.green : pal.gray;
  tft.fillRect(vx, fy + 2, 12, 12, fan_col);
  draw_field(tft, vx + 18, fy, 32, 16,
             snap.fan_on ? t0_str(lang, TFT_CLASSIC_FAN_ON) : t0_str(lang, TFT_CLASSIC_FAN_OFF),
             kFontSmall, snap.fan_on ? pal.green : pal.dim, pal.panel);
  const char *mode;
  if (cfg.fan_control_type == FAN_ALWAYS_OFF) mode = t0_str(lang, TFT_CLASSIC_FAN_MODE_FORCED_OFF);
  else if (cfg.fan_control_type == FAN_ALWAYS_ON) mode = t0_str(lang, TFT_CLASSIC_FAN_MODE_FORCED_ON);
  else mode = t0_str(lang, TFT_CLASSIC_FAN_MODE_AUTO);
  draw_field(tft, vx + 56, fy, vw - 56, 16, mode, kFontSmall, pal.dim, pal.panel);

  bool cut = snap.sense_cut != 0;
  draw_field(tft, vx, g_layout.p_rows[3], vw, 16,
             cut ? t0_str(lang, TFT_CLASSIC_SENSE_CUT) : t0_str(lang, TFT_CLASSIC_SENSE_OK),
             kFontSmall, cut ? pal.red : pal.green, pal.panel);

  const char *st;
  uint16_t stc;
  if (snap.state == STATE_PROTECTED) {
    st = t0_str(lang, TFT_CLASSIC_STATE_PROTECTED);
    stc = pal.red;
  } else if (snap.state == STATE_WARNING || snap.alarm_flags != 0) {
    st = t0_str(lang, TFT_CLASSIC_STATE_WARNING);
    stc = pal.orange;
  } else {
    st = t0_str(lang, TFT_CLASSIC_STATE_NORMAL);
    stc = pal.green;
  }
  draw_field(tft, vx, g_layout.p_rows[4], vw, 16, st, kFontSmall, stc, pal.panel);
}

void refresh_panel_provision(TFT_eSPI &tft, const NetworkStatus &net, uint8_t lang) {
  char buf[48];
  int lx = g_layout.panel_x + 8;
  int vx = g_layout.panel_x + 64;
  int vw = g_layout.panel_x + g_layout.panel_w - 6 - vx;

  const char *ssid = net.ap_ssid[0] ? net.ap_ssid : "WingForce-XXXX";
  snprintf(buf, sizeof(buf), "%.20s", ssid);
  draw_field(tft, vx, g_layout.prov_ssid_y, vw, 16, buf, kFontSmall, pal.cyan, pal.panel);

  const char *pass = net.ap_password[0] ? net.ap_password : "--------";
  snprintf(buf, sizeof(buf), "%.15s", pass);
  draw_field(tft, vx, g_layout.prov_pass_y, vw, 16, buf, kFontSmall, pal.fg, pal.panel);

  snprintf(buf, sizeof(buf), "http://192.168.4.1");
  draw_field(tft, vx, g_layout.prov_url_y, vw, 16, buf, kFontSmall, pal.fg, pal.panel);

  unsigned secs = (unsigned)net.ap_window_remaining_s;
  uint16_t col = pal.cyan;
  if (secs <= 15 || !net.ap_window_open) col = pal.red;
  else if (secs <= 60) col = pal.orange;
  snprintf(buf, sizeof(buf), t0_str(lang, TFT_CLASSIC_PROV_LEFT_FMT), secs);
  draw_field(tft, lx, g_layout.prov_left_y, g_layout.panel_w - 16, 26, buf, kFontLarge, col, pal.panel);
}

void refresh_footer(TFT_eSPI &tft, const SensorSnapshot &snap, const AppConfig &cfg, const NetworkStatus &net,
                    uint8_t lang) {
  char wifi[64];
  format_wifi_line(net, lang, wifi, sizeof(wifi));
  char mdns[40];
  build_mdns_text(net, cfg, mdns, sizeof(mdns));
  char smp[48];
  build_smp_line(snap, lang, smp, sizeof(smp));
  char alm[24];
  build_alm_line(snap, lang, alm, sizeof(alm));

  uint16_t wcol = pal.fg;
  if (net.mode == WF_WIFI_OFF) wcol = pal.dim;
  else if (net.provisioning_ap) wcol = pal.orange;
  else if (net.mode == WF_WIFI_STA && !net.connected) wcol = pal.orange;

  uint16_t acol = pal.dim;
  if (snap.state == STATE_PROTECTED || (snap.alarm_flags & AF_PROTECTION)) acol = pal.red;
  else if (snap.alarm_flags != 0) acol = pal.orange;

  if (g_layout.landscape) {
    draw_field(tft, 4, g_layout.footer_y[0], 290, 16, wifi, kFontSmall, wcol, pal.bg);
    draw_field_right(tft, 298, g_layout.footer_y[0], 176, 16, mdns, kFontSmall, pal.cyan, pal.bg);
    draw_field(tft, 4, g_layout.footer_y[1], 220, 16, smp, kFontSmall, pal.fg, pal.bg);
    draw_field(tft, 228, g_layout.footer_y[1], 246, 16, alm, kFontSmall, acol, pal.bg);
  } else {
    draw_field(tft, 2, g_layout.footer_y[0], g_layout.w - 4, 16, wifi, kFontSmall, wcol, pal.bg);
    draw_field(tft, 2, g_layout.footer_y[1], g_layout.w - 4, 16, mdns, kFontSmall, pal.cyan, pal.bg);
    draw_field(tft, 2, g_layout.footer_y[2], 214, 16, smp, kFontSmall, pal.fg, pal.bg);
    draw_field(tft, 218, g_layout.footer_y[2], 98, 16, alm, kFontSmall, acol, pal.bg);
  }
}

void render_frame(TFT_eSPI &tft, const SensorSnapshot &snap, const AppConfig &cfg, const NetworkStatus &net,
                  bool overlay, bool panel_dirty, uint8_t lang) {
  if (panel_dirty) draw_panel_static(tft, overlay, lang);
  refresh_strip(tft, snap, g_frame, lang);
  refresh_channels(tft, snap, cfg, lang);
  refresh_info(tft, snap, cfg, net, lang);
  if (overlay) refresh_panel_provision(tft, net, lang);
  else refresh_panel_summary(tft, snap, cfg, lang);
  refresh_footer(tft, snap, cfg, net, lang);
  refresh_border(tft, snap, g_frame);
}

// <<< THEME 0 HANDWRITTEN SECTION <<<

}  // namespace

// display_theme_data.h is included at the top, but the handwritten theme 0
// path below references only TftClassicKey / kTftClassicStrings - never any
// generated element array, source, template or theme table.

namespace {

// ---------------------------------------------------------------- generic runtime (themes 1-5)
struct TftBootInfo {
  char chip[16];
  char flash[8];
  char psram[8];
  uint32_t heap;
  uint8_t rev;
  uint8_t cores;
};

struct TftCtx {
  const SensorSnapshot *snap;
  const AppConfig *cfg;
  const NetworkStatus *net;
  const TftBootInfo *boot;
  float alarm_current;
  uint8_t state;
  uint8_t phase;
  uint8_t lang;
};

struct TftFieldCache {
  uint32_t hash;
  uint16_t len;
  uint16_t fg;
  uint16_t bg;
  int16_t x0;
  int16_t y0;
  int16_t w;
  int16_t h;
  uint8_t shape;
  uint8_t valid;
};

struct TftGenericState {
  uint8_t theme;
  uint8_t orient;
  uint8_t overlay_valid;
  uint8_t overlay_active;
  uint8_t lang;
  TftFieldCache cache[TFT_LANG_COUNT][TFT_DATA_MAX_DYN];
};

TftGenericState s_gen;
uint8_t s_active_theme = 0;
uint8_t s_active_lang = 0;

const char *tft_str(uint8_t lang, uint16_t idx) {
  if (idx == TFT_NONE16) return "";
  const uint16_t n = (uint16_t)(sizeof(kTftStringsZh) / sizeof(kTftStringsZh[0]));
  if (idx >= n) return "";
  const char *const *tbl = (tft_lang_normalize((int32_t)lang) == 0) ? kTftStringsZh : kTftStringsEn;
  return tbl[idx];
}

uint16_t tft_role_rgb(uint8_t theme, uint8_t role) {
  if (theme >= TFT_THEME_COUNT || role >= TFT_ROLE_COUNT) return 0;
  return kTftPalettes[theme][role];
}

int16_t tft_font_height(uint8_t font) {
  switch (font) {
    case 1: return 8;
    case 2: return 16;
    case 4: return 26;
    case 6: return 48;
    default: return 8;
  }
}

uint8_t tft_state_of(const SensorSnapshot &snap) {
  if (snap.state == STATE_PROTECTED) return 2;
  if (snap.state == STATE_WARNING || snap.alarm_flags != 0) return 1;
  return 0;
}

bool tft_ch_valid(const TftCtx &ctx, uint8_t idx) {
  if (!ctx.snap || idx >= 6) return false;
  if ((ctx.snap->ch_valid & (1u << idx)) == 0) return false;
  if (!std::isfinite(ctx.snap->v[idx]) || !std::isfinite(ctx.snap->i[idx])) return false;
  return true;
}

float tft_elem_temp(const TftCtx &ctx, const TftElem &el) {
  if (!ctx.snap) return NAN;
  uint8_t ts = (el.flags >> 2) & 0x03u;
  if (ts == 1) return ctx.snap->t_cable;
  if (ts == 2) return ctx.snap->t_board;
  return NAN;
}

bool tft_eval_cond(uint8_t cond, const TftCtx &ctx, uint8_t index, float temp) {
  const SensorSnapshot *sn = ctx.snap;
  const AppConfig *cf = ctx.cfg;
  const NetworkStatus *nt = ctx.net;
  switch (cond) {
    case TFT_COND_INVALID:
      return !tft_ch_valid(ctx, index);
    case TFT_COND_CH_VALID_ZERO:
      return sn ? (sn->ch_valid == 0) : false;
    case TFT_COND_I_GE_ALARM_CURRENT:
      return sn && index < 6 && sn->i[index] >= ctx.alarm_current;
    case TFT_COND_I_GE_075_ALARM_CURRENT:
      return sn && index < 6 && sn->i[index] >= ctx.alarm_current * 0.75f;
    case TFT_COND_I_LT_HALF_AVG:
      return sn && index < 6 && sn->avg_i > 0.1f && sn->i[index] < sn->avg_i * 0.5f;
    case TFT_COND_V_LT_112:
      return sn && index < 6 && sn->v[index] < 11.2f;
    case TFT_COND_V_GT_127:
      return sn && index < 6 && sn->v[index] > 12.7f;
    case TFT_COND_T_GE_ALARM_TMP:
      return cf && temp >= cf->alarm_tmp;
    case TFT_COND_T_GE_ALARM_TMP_M10:
      return cf && temp >= cf->alarm_tmp - 10.0f;
    case TFT_COND_P_TOTAL_GE_675:
      return sn && sn->p_total >= 675.0f;
    case TFT_COND_P_TOTAL_GE_600:
      return sn && sn->p_total >= 600.0f;
    case TFT_COND_STATE_PROTECTED:
      return ctx.state == 2;
    case TFT_COND_STATE_WARNING:
      return ctx.state == 1;
    case TFT_COND_ALARM_FLAGS_NE_ZERO:
      return sn && sn->alarm_flags != 0;
    case TFT_COND_PROTECTION_FLAG:
      return sn && (sn->alarm_flags & AF_PROTECTION) != 0;
    case TFT_COND_FAULT_NE_ZERO:
      return sn && sn->fault_mask != 0;
    case TFT_COND_SENSE_CUT:
      return sn && sn->sense_cut != 0;
    case TFT_COND_FAN_ON:
      return sn && sn->fan_on != 0;
    case TFT_COND_FAN_FORCED_ON:
      return cf && cf->fan_control_type == FAN_ALWAYS_ON;
    case TFT_COND_FAN_FORCED_OFF:
      return cf && cf->fan_control_type == FAN_ALWAYS_OFF;
    case TFT_COND_TEST_WARNING:
      return sn && sn->test_warning != 0;
    case TFT_COND_TEST_PROTECTION:
      return sn && sn->test_protection != 0;
    case TFT_COND_TEST_BOTH:
      return sn && sn->test_warning != 0 && sn->test_protection != 0;
    case TFT_COND_WIFI_OFF:
      return nt && nt->mode == WF_WIFI_OFF;
    case TFT_COND_WIFI_PROVISIONING:
      return nt && nt->provisioning_ap;
    case TFT_COND_WIFI_CONNECTING:
      return nt && nt->mode == WF_WIFI_STA && !nt->connected;
    case TFT_COND_WIFI_CONNECTED:
      return nt && (nt->mode == WF_WIFI_STA || nt->mode == WF_WIFI_AP_STA) && nt->connected;
    case TFT_COND_WIFI_AP:
      return nt && (nt->mode == WF_WIFI_AP || (nt->mode == WF_WIFI_AP_STA && !nt->connected));
    case TFT_COND_AP_DIRECT:
      return cf && nt && cf->ap_always && nt->mode == WF_WIFI_AP_STA && !nt->provisioning_ap;
    case TFT_COND_SECS_LE_15:
      return nt && (nt->ap_window_remaining_s <= 15 || !nt->ap_window_open);
    case TFT_COND_SECS_LE_60:
      return nt && nt->ap_window_remaining_s <= 60;
    case TFT_COND_TEMP_INVALID_CABLE:
      return !sn || !(sn->temp_valid & 0x01) || !std::isfinite(sn->t_cable);
    case TFT_COND_TEMP_INVALID_BOARD:
      return !sn || !(sn->temp_valid & 0x02) || !std::isfinite(sn->t_board);
    case TFT_COND_BLINK:
      return ctx.phase == 0;
    default:
      return false;
  }
}

float tft_field_value(const TftCtx &ctx, uint8_t field, uint8_t index) {
  const SensorSnapshot *sn = ctx.snap;
  if (!sn) return 0.0f;
  switch (field) {
    case TFT_FIELD_V: return index < 6 ? sn->v[index] : 0.0f;
    case TFT_FIELD_I: return index < 6 ? sn->i[index] : 0.0f;
    case TFT_FIELD_P_TOTAL: return sn->p_total;
    case TFT_FIELD_T_CABLE: return sn->t_cable;
    case TFT_FIELD_T_BOARD: return sn->t_board;
    default: return 0.0f;
  }
}

void tft_buf_append(char *buf, size_t cap, size_t &used, const char *s) {
  if (!s) return;
  while (*s && used + 1 < cap) buf[used++] = *s++;
  buf[used] = '\0';
}

void tft_append_var(char *buf, size_t cap, size_t &used, uint8_t var, uint8_t fmt, const TftCtx &ctx,
                    uint8_t index, bool profile_zh) {
  (void)index;
  char tmp[48];
  const SensorSnapshot *sn = ctx.snap;
  const AppConfig *cf = ctx.cfg;
  const NetworkStatus *nt = ctx.net;
  uint32_t uval = 0;
  int32_t ival = 0;
  const char *str = nullptr;
  switch (fmt) {
    case TFT_VFMT_STR:
      switch (var) {
        case TFT_VAR_VERSION: str = WF_FIRMWARE_VERSION; break;
        case TFT_VAR_FAULT_DETAIL:
          if (sn) { format_fault_detail(sn->fault_mask, tmp, sizeof(tmp)); str = tmp; }
          else str = "";
          break;
        case TFT_VAR_AP_SSID13: {
          const char *base = (nt && nt->ap_ssid[0]) ? nt->ap_ssid : "WingForce-XXXX";
          snprintf(tmp, sizeof(tmp), "%.13s", base);
          str = tmp;
          break;
        }
        case TFT_VAR_AP_SSID20: {
          const char *base = (nt && nt->ap_ssid[0]) ? nt->ap_ssid : "WingForce-XXXX";
          snprintf(tmp, sizeof(tmp), "%.20s", base);
          str = tmp;
          break;
        }
        case TFT_VAR_AP_PASS15: {
          const char *base = (nt && nt->ap_password[0]) ? nt->ap_password : "--------";
          snprintf(tmp, sizeof(tmp), "%.15s", base);
          str = tmp;
          break;
        }
        case TFT_VAR_IP: {
          const char *ip = (nt && nt->ip[0]) ? nt->ip : "";
          if (nt) {
            bool sta_conn = (nt->mode == WF_WIFI_STA || nt->mode == WF_WIFI_AP_STA) && nt->connected;
            if (sta_conn) {
              if (!ip[0]) ip = "0.0.0.0";
            } else if (nt->mode == WF_WIFI_AP || nt->mode == WF_WIFI_AP_STA) {
              if (!ip[0]) ip = "192.168.4.1";
            }
          }
          str = ip;
          break;
        }
        case TFT_VAR_MDNS:
        case TFT_VAR_MDNS15: {
          const char *name = (nt && nt->mdns[0]) ? nt->mdns : ((cf && cf->mdns_name[0]) ? cf->mdns_name : "wingforce-xxxx");
          size_t n = strlen(name);
          if (n > 6 && strcmp(name + n - 6, ".local") == 0) n -= 6;
          size_t k = (var == TFT_VAR_MDNS15 && n > 15) ? 15 : n;
          if (k > sizeof(tmp) - 1) k = sizeof(tmp) - 1;
          memcpy(tmp, name, k);
          tmp[k] = '\0';
          str = tmp;
          break;
        }
        case TFT_VAR_PROFILE: {
          uint8_t prof = sn ? sn->profile : PROFILE_BALANCED;
          if (prof >= PROFILE_COUNT) prof = PROFILE_BALANCED;
          if (profile_zh) {
            switch (prof) {
              case PROFILE_COMPAT: str = kTftClassicStrings[0][TFT_CLASSIC_PROF_COMPAT]; break;
              case PROFILE_PERFORMANCE: str = kTftClassicStrings[0][TFT_CLASSIC_PROF_PERFORMANCE]; break;
              case PROFILE_EXPERIMENTAL: str = kTftClassicStrings[0][TFT_CLASSIC_PROF_EXPERIMENTAL]; break;
              case PROFILE_BALANCED:
              default: str = kTftClassicStrings[0][TFT_CLASSIC_PROF_BALANCED]; break;
            }
          } else {
            str = profile_name(prof);
          }
          break;
        }
        case TFT_VAR_CHIP: str = (ctx.boot && ctx.boot->chip[0]) ? ctx.boot->chip : ""; break;
        case TFT_VAR_FLASH: str = ctx.boot ? ctx.boot->flash : ""; break;
        case TFT_VAR_PSRAM: str = ctx.boot ? ctx.boot->psram : ""; break;
        default: str = ""; break;
      }
      tft_buf_append(buf, cap, used, str ? str : "");
      return;
    case TFT_VFMT_UINT:
      switch (var) {
        case TFT_VAR_RATE_HZ: uval = sn ? sn->rate_hz : 0; break;
        case TFT_VAR_TARGET_HZ: {
          uint8_t prof = sn ? sn->profile : PROFILE_BALANCED;
          if (prof >= PROFILE_COUNT) prof = PROFILE_BALANCED;
          const ProfileSpec *spec = profile_spec(prof);
          uval = spec ? (uint32_t)spec->target_hz : 0u;
          break;
        }
        case TFT_VAR_SECS: uval = nt ? nt->ap_window_remaining_s : 0; break;
        case TFT_VAR_REV: uval = ctx.boot ? ctx.boot->rev : 0; break;
        case TFT_VAR_CORES: uval = ctx.boot ? ctx.boot->cores : 0; break;
        case TFT_VAR_HEAP: uval = ctx.boot ? ctx.boot->heap : 0; break;
        default: uval = 0; break;
      }
      snprintf(tmp, sizeof(tmp), "%lu", (unsigned long)uval);
      tft_buf_append(buf, cap, used, tmp);
      return;
    case TFT_VFMT_INT:
      if (var == TFT_VAR_RSSI && !(nt && nt->rssi_valid)) {
        // 无 RSSI 读数时不输出 0dBm（会误读成真实信号），用 -- 表示未知。
        tft_buf_append(buf, cap, used, "--");
        return;
      }
      ival = (var == TFT_VAR_RSSI) ? (int32_t)nt->rssi_dbm : 0;
      snprintf(tmp, sizeof(tmp), "%ld", (long)ival);
      tft_buf_append(buf, cap, used, tmp);
      return;
    case TFT_VFMT_HEX2:
      uval = (var == TFT_VAR_FAULT_MASK && sn) ? (uint32_t)(sn->fault_mask & 0xFFu) : 0;
      snprintf(tmp, sizeof(tmp), "%02X", (unsigned)uval);
      tft_buf_append(buf, cap, used, tmp);
      return;
    case TFT_VFMT_HEX4:
      uval = (var == TFT_VAR_ALARM_FLAGS && sn) ? (uint32_t)(sn->alarm_flags & 0xFFFFu) : 0;
      snprintf(tmp, sizeof(tmp), "%04X", (unsigned)uval);
      tft_buf_append(buf, cap, used, tmp);
      return;
    default:
      return;
  }
}

void tft_format_template(uint8_t tpl_idx, const TftCtx &ctx, uint8_t index, char *buf, size_t cap,
                          uint8_t lang) {
  buf[0] = '\0';
  size_t used = 0;
  if (tpl_idx >= (uint8_t)(sizeof(kTftTemplates) / sizeof(kTftTemplates[0]))) return;
  const TftTemplate &tpl = kTftTemplates[tpl_idx];
  // {profile}: use the Chinese profile name (classic prof_*) only when the
  // selected Chinese template itself contains non-ASCII text; ASCII templates
  // (e.g. "SMP {profile} ...") keep the English profile_name() (render.py rule).
  bool profile_zh = false;
  if (tft_lang_normalize((int32_t)lang) == 0) {
    for (uint8_t i = 0; i < tpl.part_cnt && !profile_zh; ++i) {
      const TftTplPart &p = kTftTplParts[tpl.part_first + i];
      if (p.lit_idx == TFT_NONE16) continue;
      const char *lit = tft_str(0, p.lit_idx);
      for (const char *q = lit; *q; ++q) {
        if ((uint8_t)*q >= 0x80) {
          profile_zh = true;
          break;
        }
      }
    }
  }
  for (uint8_t i = 0; i < tpl.part_cnt; ++i) {
    const TftTplPart &p = kTftTplParts[tpl.part_first + i];
    if (p.lit_idx != TFT_NONE16) tft_buf_append(buf, cap, used, tft_str(lang, p.lit_idx));
    if (p.var != TFT_VAR_NONE) tft_append_var(buf, cap, used, p.var, p.fmt, ctx, index, profile_zh);
  }
}

void tft_source_text(uint16_t src_idx, const TftCtx &ctx, uint8_t index, char *buf, size_t cap,
                     uint8_t lang) {
  buf[0] = '\0';
  if (src_idx >= (uint16_t)(sizeof(kTftSources) / sizeof(kTftSources[0]))) return;
  const TftSource &s = kTftSources[src_idx];
  switch (s.kind) {
    case TFT_SRC_LITERAL:
      snprintf(buf, cap, "%s", tft_str(lang, s.str_a));
      return;
    case TFT_SRC_TEMPLATE:
      tft_format_template((uint8_t)s.tpl_idx, ctx, index, buf, cap, lang);
      return;
    case TFT_SRC_STATE_TEXT: {
      const uint16_t *trip = kTftStateTexts[s.states_idx];
      uint8_t st = ctx.state < 3 ? ctx.state : 0;
      snprintf(buf, cap, "%s", tft_str(lang, trip[st]));
      return;
    }
    case TFT_SRC_CHANNEL:
      if (!tft_ch_valid(ctx, index)) {
        snprintf(buf, cap, "%s", tft_str(lang, s.str_b));
        return;
      }
      if (!ctx.snap) return;
      snprintf(buf, cap, tft_str(lang, s.str_a), (double)tft_field_value(ctx, s.field, index));
      return;
    case TFT_SRC_CHANNEL_STATUS:
      snprintf(buf, cap, "%s", tft_str(lang, tft_ch_valid(ctx, index) ? s.str_a : s.str_b));
      return;
    case TFT_SRC_CHANNEL_VALID:
      snprintf(buf, cap, "%s", tft_ch_valid(ctx, index) ? "1" : "0");
      return;
    case TFT_SRC_SCALAR:
      if (s.invalid_cond != TFT_COND_NONE && tft_eval_cond(s.invalid_cond, ctx, index, NAN)) {
        snprintf(buf, cap, "%s", tft_str(lang, s.str_b));
        return;
      }
      if (!ctx.snap) return;
      snprintf(buf, cap, tft_str(lang, s.str_a), (double)tft_field_value(ctx, s.field, index));
      return;
    case TFT_SRC_ENUM:
    case TFT_SRC_COMPOSITE: {
      for (uint8_t i = 0; i < s.case_cnt; ++i) {
        const TftSrcCase &c = kTftSrcCases[s.case_first + i];
        if (tft_eval_cond(c.cond, ctx, index, NAN)) {
          if (c.is_tpl) tft_format_template((uint8_t)c.tpl_idx, ctx, index, buf, cap, lang);
          else snprintf(buf, cap, "%s", tft_str(lang, c.text_idx));
          return;
        }
      }
      snprintf(buf, cap, "%s", tft_str(lang, s.str_c));
      return;
    }
    default:
      return;
  }
}

float tft_source_ratio(uint16_t src_idx, const TftCtx &ctx, uint8_t index) {
  if (src_idx >= (uint16_t)(sizeof(kTftSources) / sizeof(kTftSources[0]))) return 0.0f;
  const TftSource &s = kTftSources[src_idx];
  if (s.kind != TFT_SRC_CHANNEL_RATIO || !ctx.snap || index >= 6) return 0.0f;
  float denom = ctx.alarm_current;
  if (!(denom > 0.0f)) return 0.0f;
  float r = ctx.snap->i[index] / denom;
  if (!std::isfinite(r)) r = 0.0f;
  if (r < 0.0f) r = 0.0f;
  if (r > 1.0f) r = 1.0f;
  return r;
}

uint8_t tft_resolve_color(uint16_t spec_idx, const TftCtx &ctx, const TftElem &el) {
  if (spec_idx == TFT_NONE16) return TFT_ROLE_FG;
  const TftValueSpec &sp = kTftColorSpecs[spec_idx];
  float temp = tft_elem_temp(ctx, el);
  for (uint8_t i = 0; i < sp.count; ++i) {
    const TftRule &r = kTftColorRules[sp.first + i];
    if (tft_eval_cond(r.cond, ctx, el.index, temp)) return r.val;
  }
  return sp.def;
}

uint8_t tft_resolve_shape(uint16_t spec_idx, const TftCtx &ctx, const TftElem &el) {
  if (spec_idx == TFT_NONE16) return TFT_SHAPE_NONE;
  const TftValueSpec &sp = kTftShapeSpecs[spec_idx];
  float temp = tft_elem_temp(ctx, el);
  for (uint8_t i = 0; i < sp.count; ++i) {
    const TftRule &r = kTftShapeRules[sp.first + i];
    if (tft_eval_cond(r.cond, ctx, el.index, temp)) return (uint8_t)r.val;
  }
  return (uint8_t)sp.def;
}

void tft_draw_string(TFT_eSPI &tft, const char *s, const TftElem &el, uint16_t fg, uint16_t bg,
                     int16_t x0, int16_t y0) {
  mixed_draw_text(tft, x0, y0, s, el.font ? el.font : 2, fg, bg);
}

void tft_text_bbox(const TftElem &el, int16_t tw, int16_t &x0, int16_t &y0, int16_t &th) {
  th = tft_font_height(el.font);
  if (el.align == TFT_ALIGN_TR) {
    x0 = (int16_t)(el.ax - tw);
    y0 = el.ay;
  } else if (el.align == TFT_ALIGN_MC) {
    x0 = (int16_t)(el.ax - tw / 2);
    y0 = (int16_t)(el.ay - th / 2);
  } else {
    x0 = el.ax;
    y0 = el.ay;
  }
}

void tft_fill_clipped(TFT_eSPI &tft, const TftElem &el, int x, int y, int w, int h, uint16_t color) {
  if (w <= 0 || h <= 0) return;
  int cx0 = x < (int)el.x ? (int)el.x : x;
  int cy0 = y < (int)el.y ? (int)el.y : y;
  int x1 = x + w;
  int y1 = y + h;
  int cx1 = x1 > (int)el.x + (int)el.w ? (int)el.x + (int)el.w : x1;
  int cy1 = y1 > (int)el.y + (int)el.h ? (int)el.y + (int)el.h : y1;
  if (cx1 > cx0 && cy1 > cy0) tft.fillRect(cx0, cy0, cx1 - cx0, cy1 - cy0, color);
}

void tft_draw_pattern(TFT_eSPI &tft, int16_t x, int16_t y, int16_t w, int16_t h, uint16_t fg,
                      uint16_t bg, uint8_t pattern) {
  tft.fillRect(x, y, w, h, bg);
  if (pattern == TFT_PAT_HSTRIPE) {
    for (int yy = 0; yy < h; yy += 2) tft.fillRect(x, (int16_t)(y + yy), w, 1, fg);
  } else if (pattern == TFT_PAT_VSTRIPE) {
    for (int xx = 0; xx < w; xx += 2) tft.fillRect((int16_t)(x + xx), y, 1, h, fg);
  } else if (pattern == TFT_PAT_CHECKER) {
    for (int yy = 0; yy < h; ++yy) {
      for (int xx = (yy & 1); xx < w; xx += 2) {
        tft.fillRect((int16_t)(x + xx), (int16_t)(y + yy), 1, 1, fg);
      }
    }
  }
}

void tft_draw_indicator(TFT_eSPI &tft, int16_t x, int16_t y, int16_t w, int16_t h, uint16_t rgb, uint8_t shape) {
  switch (shape) {
    case TFT_SHAPE_SQUARE:
      tft.fillRect(x, y, w, h, rgb);
      break;
    case TFT_SHAPE_HOLLOW_SQUARE:
      tft.drawRect(x, y, w, h, rgb);
      break;
    case TFT_SHAPE_CROSS:
      tft.drawLine(x, y, x + w - 1, y + h - 1, rgb);
      tft.drawLine(x, y + h - 1, x + w - 1, y, rgb);
      break;
    case TFT_SHAPE_TRIANGLE:
      tft.fillTriangle(x, y + h - 1, x + w - 1, y + h - 1, x + w / 2, y, rgb);
      break;
    default:
      break;
  }
}

void tft_draw_line_shape(TFT_eSPI &tft, const TftElem &el, uint16_t rgb) {
  if (el.line_shape == TFT_LINE_FRAME) {
    int t = el.thickness > 0 ? (int)el.thickness : 1;
    for (int k = 0; k < t; ++k) {
      int ww = (int)el.w - 2 * k;
      int hh = (int)el.h - 2 * k;
      if (ww > 0 && hh > 0) {
        tft.drawRect((int16_t)(el.x + k), (int16_t)(el.y + k), (int16_t)ww, (int16_t)hh, rgb);
      }
    }
  } else if (el.line_shape == TFT_LINE_H) {
    tft.drawFastHLine(el.x, el.y, el.w, rgb);
  } else {
    tft.drawFastVLine(el.x, el.y, el.h, rgb);
  }
}

void tft_draw_static_elem(TFT_eSPI &tft, const TftElem &el, const TftCtx &ctx, uint8_t theme, uint8_t phase) {
  const uint8_t state_ref = el.flags & 0x03u;
  switch (el.kind) {
    case TFT_KIND_RECT: {
      uint8_t role = tft_resolve_color(el.color_spec, ctx, el);
      uint16_t rgb = tft_role_rgb(theme, role);
      if (el.pattern != TFT_PAT_NONE) {
        tft_draw_pattern(tft, el.x, el.y, el.w, el.h, rgb, tft_role_rgb(theme, TFT_ROLE_BG), el.pattern);
      } else {
        tft.fillRect(el.x, el.y, el.w, el.h, rgb);
      }
      break;
    }
    case TFT_KIND_LINE: {
      uint16_t rgb;
      if (state_ref == 2) {
        const TftStateStyle &ss = kTftThemeDataTable[theme].state[ctx.state < 3 ? ctx.state : 0];
        rgb = tft_role_rgb(theme, phase ? ss.border[1] : ss.border[0]);
      } else {
        rgb = tft_role_rgb(theme, tft_resolve_color(el.color_spec, ctx, el));
      }
      tft_draw_line_shape(tft, el, rgb);
      break;
    }
    case TFT_KIND_TEXT: {
      char text[96];
      if (el.source != TFT_NONE16) tft_source_text(el.source, ctx, el.index, text, sizeof(text), ctx.lang);
      else snprintf(text, sizeof(text), "%s", tft_str(ctx.lang, el.text_idx));
      uint16_t fg;
      uint16_t bg;
      if (state_ref == 1) {
        const TftStateStyle &ss = kTftThemeDataTable[theme].state[ctx.state < 3 ? ctx.state : 0];
        bg = tft_role_rgb(theme, phase ? ss.strip_bg[1] : ss.strip_bg[0]);
        fg = tft_role_rgb(theme, phase ? ss.strip_fg[1] : ss.strip_fg[0]);
      } else {
        fg = tft_role_rgb(theme, tft_resolve_color(el.color_spec, ctx, el));
        bg = tft_role_rgb(theme, tft_resolve_color(el.bg_spec, ctx, el));
      }
      uint8_t font = el.font ? el.font : 2;
      int16_t tw = (int16_t)mixed_text_width(tft, text, font);
      int16_t nx;
      int16_t ny;
      int16_t th;
      tft_text_bbox(el, tw, nx, ny, th);
      tft_draw_string(tft, text, el, fg, bg, nx, ny);
      break;
    }
    case TFT_KIND_INDICATOR: {
      uint16_t bg = tft_role_rgb(theme, tft_resolve_color(el.bg_spec, ctx, el));
      uint16_t fg = tft_role_rgb(theme, tft_resolve_color(el.color_spec, ctx, el));
      uint8_t shape = tft_resolve_shape(el.shape_spec, ctx, el);
      tft.fillRect(el.x, el.y, el.w, el.h, bg);
      tft_draw_indicator(tft, el.x, el.y, el.w, el.h, fg, shape);
      break;
    }
    case TFT_KIND_BAR: {
      uint16_t bg = tft_role_rgb(theme, tft_resolve_color(el.bg_spec, ctx, el));
      uint16_t fg = tft_role_rgb(theme, tft_resolve_color(el.color_spec, ctx, el));
      float r = tft_source_ratio(el.source, ctx, el.index);
      int fw = (int)(r * (float)el.w + 0.5f);
      if (fw < 0) fw = 0;
      if (fw > (int)el.w) fw = el.w;
      tft.fillRect(el.x, el.y, el.w, el.h, bg);
      if (fw > 0) tft.fillRect(el.x, el.y, (int16_t)fw, el.h, fg);
      if (el.tick_color != TFT_NONE16) {
        int tx = (int)el.x + (int)((float)el.w * (float)el.tick_permille / 1000.0f + 0.5f);
        tft.drawFastVLine((int16_t)tx, el.y, el.h, tft_role_rgb(theme, (uint8_t)el.tick_color));
      }
      break;
    }
    default:
      break;
  }
}

void tft_draw_static_list(TFT_eSPI &tft, const TftElem *elems, uint16_t n, const TftCtx &ctx, uint8_t theme) {
  for (uint16_t i = 0; i < n; ++i) tft_draw_static_elem(tft, elems[i], ctx, theme, ctx.phase);
}

void tft_draw_dynamic_elem(TFT_eSPI &tft, const TftElem &el, const TftCtx &ctx, uint8_t theme, TftFieldCache &cache) {
  const uint8_t state_ref = el.flags & 0x03u;
  switch (el.kind) {
    case TFT_KIND_TEXT: {
      char text[96];
      if (el.source != TFT_NONE16) tft_source_text(el.source, ctx, el.index, text, sizeof(text), ctx.lang);
      else snprintf(text, sizeof(text), "%s", tft_str(ctx.lang, el.text_idx));
      uint16_t fg;
      uint16_t bg;
      if (state_ref == 1) {
        const TftStateStyle &ss = kTftThemeDataTable[theme].state[ctx.state < 3 ? ctx.state : 0];
        bg = tft_role_rgb(theme, ctx.phase ? ss.strip_bg[1] : ss.strip_bg[0]);
        fg = tft_role_rgb(theme, ctx.phase ? ss.strip_fg[1] : ss.strip_fg[0]);
      } else {
        fg = tft_role_rgb(theme, tft_resolve_color(el.color_spec, ctx, el));
        bg = tft_role_rgb(theme, tft_resolve_color(el.bg_spec, ctx, el));
      }
      uint32_t hash = 2166136261u;
      size_t len = 0;
      for (const char *p = text; *p; ++p) {
        hash ^= (uint8_t)*p;
        hash *= 16777619u;
        len++;
      }
      if (cache.valid && cache.hash == hash && cache.len == (uint16_t)len &&
          cache.fg == fg && cache.bg == bg) {
        return;
      }
      uint8_t font = el.font ? el.font : 2;
      int16_t tw = (int16_t)mixed_text_width(tft, text, font);
      int16_t nx;
      int16_t ny;
      int16_t th;
      tft_text_bbox(el, tw, nx, ny, th);
      bool had_old = cache.valid != 0;
      if (!had_old || cache.bg != bg) {
        tft.fillRect(el.x, el.y, el.w, el.h, bg);
        had_old = false;
      }
      if (had_old && el.align == TFT_ALIGN_MC && cache.w != tw) {
        tft_fill_clipped(tft, el, cache.x0, cache.y0, cache.w, cache.h, bg);
      }
      tft_draw_string(tft, text, el, fg, bg, nx, ny);
      if (had_old && cache.w > tw && el.align != TFT_ALIGN_MC) {
        int16_t rx;
        int16_t ry;
        if (el.align == TFT_ALIGN_TR) {
          rx = cache.x0;
          ry = cache.y0;
        } else {
          rx = (int16_t)(nx + tw);
          ry = ny;
        }
        tft_fill_clipped(tft, el, rx, ry, (int16_t)(cache.w - tw), th, bg);
      }
      cache.hash = hash;
      cache.len = (uint16_t)len;
      cache.fg = fg;
      cache.bg = bg;
      cache.x0 = nx;
      cache.y0 = ny;
      cache.w = tw;
      cache.h = th;
      cache.shape = 0;
      cache.valid = 1;
      return;
    }
    case TFT_KIND_INDICATOR: {
      uint16_t bg = tft_role_rgb(theme, tft_resolve_color(el.bg_spec, ctx, el));
      uint16_t fg = tft_role_rgb(theme, tft_resolve_color(el.color_spec, ctx, el));
      uint8_t shape = tft_resolve_shape(el.shape_spec, ctx, el);
      if (cache.valid && cache.fg == fg && cache.shape == shape && cache.bg == bg) return;
      tft.fillRect(el.x, el.y, el.w, el.h, bg);
      tft_draw_indicator(tft, el.x, el.y, el.w, el.h, fg, shape);
      cache.fg = fg;
      cache.bg = bg;
      cache.shape = shape;
      cache.hash = 0;
      cache.len = 0;
      cache.valid = 1;
      return;
    }
    case TFT_KIND_BAR: {
      uint16_t bg = tft_role_rgb(theme, tft_resolve_color(el.bg_spec, ctx, el));
      uint16_t fg = tft_role_rgb(theme, tft_resolve_color(el.color_spec, ctx, el));
      float r = tft_source_ratio(el.source, ctx, el.index);
      int fw = (int)(r * (float)el.w + 0.5f);
      if (fw < 0) fw = 0;
      if (fw > (int)el.w) fw = el.w;
      bool changed = false;
      if (!cache.valid || cache.fg != fg || cache.bg != bg) {
        tft.fillRect(el.x, el.y, el.w, el.h, bg);
        if (fw > 0) tft.fillRect(el.x, el.y, (int16_t)fw, el.h, fg);
        changed = true;
      } else if (fw != (int)cache.w) {
        int old_w = cache.w;
        if (fw > old_w) tft.fillRect((int16_t)(el.x + old_w), el.y, (int16_t)(fw - old_w), el.h, fg);
        else if (fw < old_w) tft.fillRect((int16_t)(el.x + fw), el.y, (int16_t)(old_w - fw), el.h, bg);
        changed = true;
      }
      if (changed && el.tick_color != TFT_NONE16) {
        int tx = (int)el.x + (int)((float)el.w * (float)el.tick_permille / 1000.0f + 0.5f);
        tft.drawFastVLine((int16_t)tx, el.y, el.h, tft_role_rgb(theme, (uint8_t)el.tick_color));
      }
      cache.fg = fg;
      cache.bg = bg;
      cache.w = (int16_t)fw;
      cache.x0 = 0;
      cache.y0 = 0;
      cache.h = 0;
      cache.shape = 0;
      cache.hash = 0;
      cache.len = 0;
      cache.valid = 1;
      return;
    }
    case TFT_KIND_RECT: {
      uint8_t role = tft_resolve_color(el.color_spec, ctx, el);
      uint16_t rgb = tft_role_rgb(theme, role);
      if (cache.valid && cache.fg == rgb) return;
      if (el.pattern != TFT_PAT_NONE) {
        tft_draw_pattern(tft, el.x, el.y, el.w, el.h, rgb, tft_role_rgb(theme, TFT_ROLE_BG), el.pattern);
      } else {
        tft.fillRect(el.x, el.y, el.w, el.h, rgb);
      }
      cache.fg = rgb;
      cache.valid = 1;
      return;
    }
    case TFT_KIND_LINE: {
      uint16_t rgb;
      if (state_ref == 2) {
        const TftStateStyle &ss = kTftThemeDataTable[theme].state[ctx.state < 3 ? ctx.state : 0];
        rgb = tft_role_rgb(theme, ctx.phase ? ss.border[1] : ss.border[0]);
      } else {
        rgb = tft_role_rgb(theme, tft_resolve_color(el.color_spec, ctx, el));
      }
      if (cache.valid && cache.fg == rgb) return;
      tft_draw_line_shape(tft, el, rgb);
      cache.fg = rgb;
      cache.valid = 1;
      return;
    }
    default:
      return;
  }
}

void tft_generic_draw_boot(TFT_eSPI &tft, uint8_t theme, uint8_t lang) {
  TftBootInfo bi;
  std::memset(&bi, 0, sizeof(bi));
  esp_chip_info_t info;
  std::memset(&info, 0, sizeof(info));
  esp_chip_info(&info);
  snprintf(bi.chip, sizeof(bi.chip), "%s", chip_model_name(info.model));
  bi.rev = (uint8_t)info.revision;
  bi.cores = (uint8_t)info.cores;
  snprintf(bi.flash, sizeof(bi.flash), "%.1f", (double)ESP.getFlashChipSize() / (1024.0 * 1024.0));
  snprintf(bi.psram, sizeof(bi.psram), "%.1f", (double)ESP.getPsramSize() / (1024.0 * 1024.0));
  bi.heap = (uint32_t)ESP.getFreeHeap();

  TftCtx ctx;
  std::memset(&ctx, 0, sizeof(ctx));
  ctx.boot = &bi;
  ctx.alarm_current = 12.0f;
  ctx.state = 0;
  ctx.phase = 0;
  ctx.lang = tft_lang_normalize((int32_t)lang);

  uint8_t orient = (tft.width() > tft.height()) ? 0 : 1;
  const TftThemeData &td = kTftThemeDataTable[theme];
  const TftThemeOrient &o = td.orient[orient];
  const TftElemList &boot = o.boot[ctx.lang];
  for (uint16_t i = 0; i < boot.count; ++i) {
    tft_draw_static_elem(tft, boot.elems[i], ctx, theme, 0);
  }
}

void tft_generic_begin(TFT_eSPI &tft, uint8_t theme, uint8_t lang) {
  s_gen.theme = theme;
  s_gen.orient = (tft.width() > tft.height()) ? 0 : 1;
  s_gen.lang = tft_lang_normalize((int32_t)lang);
  s_gen.overlay_valid = 0;
  s_gen.overlay_active = 0;
  for (uint8_t l = 0; l < TFT_LANG_COUNT; ++l) {
    for (uint16_t i = 0; i < TFT_DATA_MAX_DYN; ++i) s_gen.cache[l][i].valid = 0;
  }
}

void tft_generic_render(TFT_eSPI &tft, const SensorSnapshot &snap, const AppConfig &cfg,
                        const NetworkStatus &net, uint32_t frame) {
  const uint8_t theme = s_gen.theme;
  const TftThemeData &td = kTftThemeDataTable[theme];
  const TftThemeOrient &o = td.orient[s_gen.orient];
  uint8_t lang = tft_lang_normalize((int32_t)cfg.tft_lang);
  bool lang_changed = (lang != s_gen.lang);
  if (lang_changed) {
    s_gen.lang = lang;
    s_gen.overlay_valid = 0;
    for (uint8_t l = 0; l < TFT_LANG_COUNT; ++l) {
      for (uint16_t i = 0; i < TFT_DATA_MAX_DYN; ++i) s_gen.cache[l][i].valid = 0;
    }
  }

  TftCtx ctx;
  ctx.snap = &snap;
  ctx.cfg = &cfg;
  ctx.net = &net;
  ctx.boot = nullptr;
  ctx.alarm_current = (cfg.alarm_current > 0.5f) ? cfg.alarm_current : 12.0f;
  ctx.state = tft_state_of(snap);
  ctx.phase = (uint8_t)(frame & 1u);
  ctx.lang = lang;

  bool overlay = net.provisioning_ap;
  bool changed = (!s_gen.overlay_valid) || (overlay != (s_gen.overlay_active != 0));
  if (changed) {
    bool was_active = s_gen.overlay_active != 0;
    s_gen.overlay_valid = 1;
    s_gen.overlay_active = overlay ? 1 : 0;
    if (overlay) {
      tft.fillRect(o.clear_x, o.clear_y, o.clear_w, o.clear_h, tft_role_rgb(theme, o.clear_role));
      tft.fillRect(o.panel_x, o.panel_y, o.panel_w, o.panel_h, tft_role_rgb(theme, o.panel_role));
      const TftElemList &ps = o.prov_static[lang];
      tft_draw_static_list(tft, ps.elems, ps.count, ctx, theme);
    } else if (was_active || lang_changed) {
      tft.fillScreen(tft_role_rgb(theme, TFT_ROLE_BG));
      const TftElemList &ls = o.layout_static[lang];
      tft_draw_static_list(tft, ls.elems, ls.count, ctx, theme);
    }
    for (uint8_t l = 0; l < TFT_LANG_COUNT; ++l) {
      for (uint16_t i = 0; i < TFT_DATA_MAX_DYN; ++i) s_gen.cache[l][i].valid = 0;
    }
  }

  uint16_t slot = 0;
  const TftElemList &ld = o.layout_dynamic[lang];
  if (overlay) {
    for (uint16_t i = 0; i < ld.count; ++i) {
      const TftElem &el = ld.elems[i];
      if ((el.flags & 0x10u) != 0) {
        if (slot < TFT_DATA_MAX_DYN) tft_draw_dynamic_elem(tft, el, ctx, theme, s_gen.cache[lang][slot]);
        slot++;
      }
    }
    const TftElemList &pd = o.prov_dynamic[lang];
    for (uint16_t i = 0; i < pd.count; ++i) {
      if (slot < TFT_DATA_MAX_DYN) tft_draw_dynamic_elem(tft, pd.elems[i], ctx, theme, s_gen.cache[lang][slot]);
      slot++;
    }
  } else {
    for (uint16_t i = 0; i < ld.count; ++i) {
      if (slot < TFT_DATA_MAX_DYN) tft_draw_dynamic_elem(tft, ld.elems[i], ctx, theme, s_gen.cache[lang][slot]);
      slot++;
    }
  }
}

}  // namespace

// ---------------------------------------------------------------- public API
uint8_t tft_theme_normalize(int32_t id) {
  if (id < 0 || id >= TFT_THEME_COUNT) return 0;
  return (uint8_t)id;
}

const char *tft_theme_name_en(uint8_t id) {
  return kThemeRegistry[tft_theme_normalize((int32_t)id)].en;
}

const char *tft_theme_name_zh(uint8_t id) {
  return kThemeRegistry[tft_theme_normalize((int32_t)id)].zh;
}

uint8_t tft_lang_normalize(int32_t id) {
  if (id < 0 || id >= TFT_LANG_COUNT) return 0;
  return (uint8_t)id;
}

void display_theme_init(TFT_eSPI &tft) {
  palette_init(tft);
  s_active_theme = 0;
  s_active_lang = 0;
  s_gen.theme = 0;
  s_gen.orient = 0;
  s_gen.lang = 0;
  s_gen.overlay_valid = 0;
  s_gen.overlay_active = 0;
  for (uint8_t l = 0; l < TFT_LANG_COUNT; ++l) {
    for (uint16_t i = 0; i < TFT_DATA_MAX_DYN; ++i) s_gen.cache[l][i].valid = 0;
  }
}

uint16_t display_theme_bg(uint8_t theme_id) {
  uint8_t id = tft_theme_normalize((int32_t)theme_id);
  if (id == 0) return pal.bg;
  return kTftPalettes[id][TFT_ROLE_BG];
}

void display_theme_boot(TFT_eSPI &tft, uint8_t theme_id, uint8_t lang) {
  uint8_t id = tft_theme_normalize((int32_t)theme_id);
  uint8_t l = tft_lang_normalize((int32_t)lang);
  if (id == 0) {
    draw_boot_screen(tft, l);
    return;
  }
  tft_generic_draw_boot(tft, id, l);
}

void display_theme_begin(TFT_eSPI &tft, uint8_t theme_id, uint8_t lang) {
  uint8_t id = tft_theme_normalize((int32_t)theme_id);
  uint8_t l = tft_lang_normalize((int32_t)lang);
  s_active_theme = id;
  s_active_lang = l;
  if (id == 0) {
    compute_layout(tft.width(), tft.height());
    g_overlay_valid = false;
    g_overlay_active = false;
    return;
  }
  tft_generic_begin(tft, id, l);
}

void display_theme_draw_static(TFT_eSPI &tft) {
  if (s_active_theme == 0) {
    draw_static_all(tft, s_active_lang);
    return;
  }
  const TftThemeData &td = kTftThemeDataTable[s_active_theme];
  const TftThemeOrient &o = td.orient[s_gen.orient];
  TftCtx ctx;
  std::memset(&ctx, 0, sizeof(ctx));
  ctx.alarm_current = 12.0f;
  ctx.state = 0;
  ctx.phase = 0;
  ctx.lang = s_active_lang;
  const TftElemList &ls = o.layout_static[s_active_lang];
  tft_draw_static_list(tft, ls.elems, ls.count, ctx, s_active_theme);
}

void display_theme_render(TFT_eSPI &tft, const SensorSnapshot &snap, const AppConfig &cfg,
                          const NetworkStatus &net, uint32_t frame) {
  if (s_active_theme == 0) {
    uint8_t lang = tft_lang_normalize((int32_t)cfg.tft_lang);
    s_active_lang = lang;
    g_frame = frame;
    bool overlay = net.provisioning_ap;
    bool panel_dirty = (!g_overlay_valid) || (overlay != g_overlay_active);
    if (panel_dirty) {
      g_overlay_active = overlay;
      g_overlay_valid = true;
    }
    render_frame(tft, snap, cfg, net, overlay, panel_dirty, lang);
    return;
  }
  tft_generic_render(tft, snap, cfg, net, frame);
}
