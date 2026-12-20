// AUTO-GENERATED FILE - DO NOT EDIT BY HAND.
// Source: .workbuddy/design/tft-themes.json (schema wingforce.tft-themes/1)
// Generator: tools/gen_tft_themes.py
// Source SHA-256: 8286ad3a3805f7687ccbb1b13041ff38e9f46182ccb9c03256b928ddf0355710 (deterministic output: no timestamp)
// Scope: themes 1-5 (PAPER LIGHT / HIGH CONTRAST / GRAY ALARM / NIGHT AMBER / MONO E-PAPER).
// Theme 0 (CLASSIC DARK) layout stays handwritten in display_theme.cpp; only kTftClassicStrings is generated for it.
// Bilingual: kTftStringsZh[] / kTftStringsEn[] are parallel (same index = same slot); template literals, state texts,
// branch texts and format strings all index that pair pool. Element arrays kTftElems_*_zh exist only for groups with lang_geom.zh.
#pragma once
#include <stdint.h>
#include "display_theme.h"

#define TFT_NONE16 0xFFFFu
#define TFT_COND_NONE 0xFFu
#define TFT_DATA_MAX_DYN 40u

enum TftRole : uint8_t {
  TFT_ROLE_BG = 0,
  TFT_ROLE_HEADER = 1,
  TFT_ROLE_PANEL = 2,
  TFT_ROLE_FG = 3,
  TFT_ROLE_DIM = 4,
  TFT_ROLE_DIM_OK = 5,
  TFT_ROLE_BORDER = 6,
  TFT_ROLE_RULE = 7,
  TFT_ROLE_OK = 8,
  TFT_ROLE_ALARM = 9,
  TFT_ROLE_WARN = 10,
  TFT_ROLE_TEST = 11,
  TFT_ROLE_LOW = 12,
  TFT_ROLE_OFF = 13,
  TFT_ROLE_ACCENT = 14,
  TFT_ROLE_WARN_DIM = 15,
  TFT_ROLE_COUNT = 16
};

enum TftElemKind : uint8_t { TFT_KIND_RECT = 0, TFT_KIND_TEXT = 1, TFT_KIND_BAR = 2, TFT_KIND_INDICATOR = 3, TFT_KIND_LINE = 4 };
enum TftAlign : uint8_t { TFT_ALIGN_TL = 0, TFT_ALIGN_TR = 1, TFT_ALIGN_MC = 2 };
enum TftPattern : uint8_t { TFT_PAT_NONE = 0, TFT_PAT_HSTRIPE = 1, TFT_PAT_VSTRIPE = 2, TFT_PAT_CHECKER = 3 };
enum TftLineShape : uint8_t { TFT_LINE_FRAME = 0, TFT_LINE_H = 1, TFT_LINE_V = 2 };
enum TftShape : uint8_t { TFT_SHAPE_NONE = 0, TFT_SHAPE_SQUARE = 1, TFT_SHAPE_HOLLOW_SQUARE = 2, TFT_SHAPE_CROSS = 3, TFT_SHAPE_TRIANGLE = 4 };
enum TftCond : uint8_t {
  TFT_COND_INVALID = 0,  // invalid
  TFT_COND_CH_VALID_ZERO = 1,  // ch_valid==0
  TFT_COND_I_GE_ALARM_CURRENT = 2,  // i>=alarm_current
  TFT_COND_I_GE_075_ALARM_CURRENT = 3,  // i>=0.75*alarm_current
  TFT_COND_I_LT_HALF_AVG = 4,  // i<0.5*avg_i
  TFT_COND_V_LT_112 = 5,  // v<11.2
  TFT_COND_V_GT_127 = 6,  // v>12.7
  TFT_COND_T_GE_ALARM_TMP = 7,  // t>=alarm_tmp
  TFT_COND_T_GE_ALARM_TMP_M10 = 8,  // t>=alarm_tmp-10
  TFT_COND_P_TOTAL_GE_675 = 9,  // p_total>=675
  TFT_COND_P_TOTAL_GE_600 = 10,  // p_total>=600
  TFT_COND_STATE_PROTECTED = 11,  // state==protected
  TFT_COND_STATE_WARNING = 12,  // state==warning
  TFT_COND_ALARM_FLAGS_NE_ZERO = 13,  // alarm_flags!=0
  TFT_COND_PROTECTION_FLAG = 14,  // protection_flag
  TFT_COND_FAULT_NE_ZERO = 15,  // fault!=0
  TFT_COND_SENSE_CUT = 16,  // sense_cut
  TFT_COND_FAN_ON = 17,  // fan_on
  TFT_COND_FAN_FORCED_ON = 18,  // fan_forced_on
  TFT_COND_FAN_FORCED_OFF = 19,  // fan_forced_off
  TFT_COND_TEST_WARNING = 20,  // test_warning
  TFT_COND_TEST_PROTECTION = 21,  // test_protection
  TFT_COND_TEST_BOTH = 22,  // test_both
  TFT_COND_WIFI_OFF = 23,  // wifi_off
  TFT_COND_WIFI_PROVISIONING = 24,  // wifi_provisioning
  TFT_COND_WIFI_CONNECTING = 25,  // wifi_connecting
  TFT_COND_WIFI_CONNECTED = 26,  // wifi_connected
  TFT_COND_WIFI_AP = 27,  // wifi_ap
  TFT_COND_AP_DIRECT = 28,  // ap_direct
  TFT_COND_SECS_LE_15 = 29,  // secs<=15
  TFT_COND_SECS_LE_60 = 30,  // secs<=60
  TFT_COND_TEMP_INVALID_CABLE = 31,  // temp_invalid_cable
  TFT_COND_TEMP_INVALID_BOARD = 32,  // temp_invalid_board
  TFT_COND_BLINK = 33,  // blink
  TFT_COND_COUNT = 34
};
enum TftSrcKind : uint8_t {
  TFT_SRC_LITERAL = 0,
  TFT_SRC_TEMPLATE = 1,
  TFT_SRC_STATE_TEXT = 2,
  TFT_SRC_CHANNEL = 3,
  TFT_SRC_CHANNEL_STATUS = 4,
  TFT_SRC_CHANNEL_VALID = 5,
  TFT_SRC_CHANNEL_RATIO = 6,
  TFT_SRC_SCALAR = 7,
  TFT_SRC_ENUM = 8,
  TFT_SRC_COMPOSITE = 9,
  TFT_SRC_COUNT = 10
};
enum TftSrcField : uint8_t { TFT_FIELD_NONE = 0, TFT_FIELD_V = 1, TFT_FIELD_I = 2, TFT_FIELD_P_TOTAL = 3, TFT_FIELD_T_CABLE = 4, TFT_FIELD_T_BOARD = 5 };
enum TftVar : uint8_t {
  TFT_VAR_NONE = 0xFF,
  TFT_VAR_VERSION = 0,
  TFT_VAR_FAULT_MASK = 1,
  TFT_VAR_FAULT_DETAIL = 2,
  TFT_VAR_AP_SSID13 = 3,
  TFT_VAR_AP_SSID20 = 4,
  TFT_VAR_AP_PASS15 = 5,
  TFT_VAR_IP = 6,
  TFT_VAR_RSSI = 7,
  TFT_VAR_MDNS = 8,
  TFT_VAR_MDNS15 = 9,
  TFT_VAR_PROFILE = 10,
  TFT_VAR_RATE_HZ = 11,
  TFT_VAR_TARGET_HZ = 12,
  TFT_VAR_ALARM_FLAGS = 13,
  TFT_VAR_SECS = 14,
  TFT_VAR_CHIP = 15,
  TFT_VAR_REV = 16,
  TFT_VAR_CORES = 17,
  TFT_VAR_FLASH = 18,
  TFT_VAR_PSRAM = 19,
  TFT_VAR_HEAP = 20,
  TFT_VAR_COUNT = 21
};
enum TftVarFmt : uint8_t { TFT_VFMT_STR = 0, TFT_VFMT_UINT = 1, TFT_VFMT_INT = 2, TFT_VFMT_HEX2 = 3, TFT_VFMT_HEX4 = 4 };

// Theme 0 (handwritten) string table keys, in .workbuddy/design/tft-themes.json classic order.
enum TftClassicKey : uint8_t {
  TFT_CLASSIC_TITLE = 0,
  TFT_CLASSIC_CH_LABEL_FMT = 1,
  TFT_CLASSIC_STRIP_NORMAL = 2,
  TFT_CLASSIC_STRIP_WARNING = 3,
  TFT_CLASSIC_STRIP_PROTECTED = 4,
  TFT_CLASSIC_PANEL_TOTAL = 5,
  TFT_CLASSIC_PANEL_CABLE = 6,
  TFT_CLASSIC_PANEL_BOARD = 7,
  TFT_CLASSIC_PANEL_FAN = 8,
  TFT_CLASSIC_PANEL_SENSE = 9,
  TFT_CLASSIC_PANEL_STATE = 10,
  TFT_CLASSIC_PROV_TITLE = 11,
  TFT_CLASSIC_PROV_SSID = 12,
  TFT_CLASSIC_PROV_PASS = 13,
  TFT_CLASSIC_PROV_URL = 14,
  TFT_CLASSIC_PROV_NOTE = 15,
  TFT_CLASSIC_PROV_LEFT_FMT = 16,
  TFT_CLASSIC_VAL_V_FMT = 17,
  TFT_CLASSIC_VAL_V_NA = 18,
  TFT_CLASSIC_VAL_I_FMT = 19,
  TFT_CLASSIC_VAL_I_NA = 20,
  TFT_CLASSIC_INFO_FAULT_FMT = 21,
  TFT_CLASSIC_INFO_NO_DATA = 22,
  TFT_CLASSIC_INFO_SENSORS_OK = 23,
  TFT_CLASSIC_INFO2_FAULT_FMT = 24,
  TFT_CLASSIC_INFO2_TEST_BOTH = 25,
  TFT_CLASSIC_INFO2_TEST_WARNING = 26,
  TFT_CLASSIC_INFO2_TEST_PROTECTION = 27,
  TFT_CLASSIC_INFO2_SENSE_CUT = 28,
  TFT_CLASSIC_INFO2_SENSE_OK = 29,
  TFT_CLASSIC_INFO3_AP_DIRECT_FMT = 30,
  TFT_CLASSIC_P_TOTAL_FMT = 31,
  TFT_CLASSIC_P_NA = 32,
  TFT_CLASSIC_FAN_ON = 33,
  TFT_CLASSIC_FAN_OFF = 34,
  TFT_CLASSIC_FAN_MODE_AUTO = 35,
  TFT_CLASSIC_FAN_MODE_FORCED_OFF = 36,
  TFT_CLASSIC_FAN_MODE_FORCED_ON = 37,
  TFT_CLASSIC_SENSE_OK = 38,
  TFT_CLASSIC_SENSE_CUT = 39,
  TFT_CLASSIC_STATE_NORMAL = 40,
  TFT_CLASSIC_STATE_WARNING = 41,
  TFT_CLASSIC_STATE_PROTECTED = 42,
  TFT_CLASSIC_WIFI_STA_FMT = 43,
  TFT_CLASSIC_WIFI_STA_NORSSI_FMT = 44,
  TFT_CLASSIC_WIFI_STA_ERR_FMT = 45,
  TFT_CLASSIC_WIFI_STA_CONNECTING = 46,
  TFT_CLASSIC_WIFI_AP_FMT = 47,
  TFT_CLASSIC_WIFI_OFF = 48,
  TFT_CLASSIC_SMP_FMT = 49,
  TFT_CLASSIC_ALM_FMT = 50,
  TFT_CLASSIC_PROF_COMPAT = 51,
  TFT_CLASSIC_PROF_BALANCED = 52,
  TFT_CLASSIC_PROF_PERFORMANCE = 53,
  TFT_CLASSIC_PROF_EXPERIMENTAL = 54,
  TFT_CLASSIC_BOOT_BRAND = 55,
  TFT_CLASSIC_BOOT_PRODUCT_ID = 56,
  TFT_CLASSIC_BOOT_PRODUCT = 57,
  TFT_CLASSIC_BOOT_VERSION_FMT = 58,
  TFT_CLASSIC_BOOT_CHIP_FMT = 59,
  TFT_CLASSIC_BOOT_FLASH_FMT = 60,
  TFT_CLASSIC_BOOT_HEAP_FMT = 61,
  TFT_CLASSIC_BOOT_STARTING = 62,
  TFT_CLASSIC_KEY_COUNT = 63
};

struct TftRule { uint8_t cond; uint8_t val; };
struct TftValueSpec { uint16_t first; uint8_t def; uint8_t count; };
struct TftSrcCase { uint16_t tpl_idx; uint16_t text_idx; uint8_t cond; uint8_t is_tpl; };
struct TftSource {
  uint16_t str_a;
  uint16_t str_b;
  uint16_t str_c;
  uint16_t case_first;
  uint16_t tpl_idx;
  uint16_t states_idx;
  uint8_t kind;
  uint8_t field;
  uint8_t invalid_cond;
  uint8_t case_cnt;
};
struct TftTplPart { uint16_t lit_idx; uint8_t var; uint8_t fmt; };
struct TftTemplate { uint16_t part_first; uint8_t part_cnt; uint8_t pad; };
struct TftStateStyle { uint8_t strip_bg[2]; uint8_t strip_fg[2]; uint8_t border[2]; uint8_t border_thickness; };
struct TftElem {
  int16_t x, y, w, h;
  int16_t ax, ay;
  uint16_t color_spec;
  uint16_t bg_spec;
  uint16_t shape_spec;
  uint16_t tick_color;
  uint16_t tick_permille;
  uint16_t source;
  uint16_t text_idx;
  uint8_t kind;
  uint8_t font;
  uint8_t align;
  uint8_t index;
  uint8_t flags;
  uint8_t pattern;
  uint8_t line_shape;
  uint8_t thickness;
};
struct TftElemList { const TftElem *elems; uint16_t count; };
struct TftThemeOrient {
  TftElemList layout_static[2];
  TftElemList layout_dynamic[2];
  TftElemList prov_static[2];
  TftElemList prov_dynamic[2];
  TftElemList boot[2];
  int16_t clear_x, clear_y, clear_w, clear_h;
  int16_t panel_x, panel_y, panel_w, panel_h;
  uint8_t clear_role;
  uint8_t panel_role;
};
struct TftThemeData { TftThemeOrient orient[2]; TftStateStyle state[3]; };

// Theme 0 string table: kTftClassicStrings[lang][TftClassicKey], lang 0 = zh, lang 1 = en.
static const char *const kTftClassicStrings[2][TFT_CLASSIC_KEY_COUNT] = {
  {  // 0 zh
    "WINGFORCE 12V-2X6",  // TFT_CLASSIC_TITLE
    "CH-%c",  // TFT_CLASSIC_CH_LABEL_FMT
    "正常",  // TFT_CLASSIC_STRIP_NORMAL
    "警告",  // TFT_CLASSIC_STRIP_WARNING
    "已触发保护",  // TFT_CLASSIC_STRIP_PROTECTED
    "总功率",  // TFT_CLASSIC_PANEL_TOTAL
    "接头",  // TFT_CLASSIC_PANEL_CABLE
    "主板",  // TFT_CLASSIC_PANEL_BOARD
    "风扇",  // TFT_CLASSIC_PANEL_FAN
    "信号",  // TFT_CLASSIC_PANEL_SENSE
    "状态",  // TFT_CLASSIC_PANEL_STATE
    "WiFi 配网",  // TFT_CLASSIC_PROV_TITLE
    "名称",  // TFT_CLASSIC_PROV_SSID
    "密码",  // TFT_CLASSIC_PROV_PASS
    "地址",  // TFT_CLASSIC_PROV_URL
    "连热点打开地址",  // TFT_CLASSIC_PROV_NOTE
    "剩余 %us",  // TFT_CLASSIC_PROV_LEFT_FMT
    "%.2f V",  // TFT_CLASSIC_VAL_V_FMT
    "--.-- V",  // TFT_CLASSIC_VAL_V_NA
    "%.2f A",  // TFT_CLASSIC_VAL_I_FMT
    "--.-- A",  // TFT_CLASSIC_VAL_I_NA
    "故障 0x%02X",  // TFT_CLASSIC_INFO_FAULT_FMT
    "无传感器数据",  // TFT_CLASSIC_INFO_NO_DATA
    "传感器正常",  // TFT_CLASSIC_INFO_SENSORS_OK
    "故障 %s",  // TFT_CLASSIC_INFO2_FAULT_FMT
    "测试 警告+保护",  // TFT_CLASSIC_INFO2_TEST_BOTH
    "测试警告",  // TFT_CLASSIC_INFO2_TEST_WARNING
    "测试保护",  // TFT_CLASSIC_INFO2_TEST_PROTECTION
    "信号已切断",  // TFT_CLASSIC_INFO2_SENSE_CUT
    "信号正常",  // TFT_CLASSIC_INFO2_SENSE_OK
    "热点直连 %.13s",  // TFT_CLASSIC_INFO3_AP_DIRECT_FMT
    "%.2f W",  // TFT_CLASSIC_P_TOTAL_FMT
    "--",  // TFT_CLASSIC_P_NA
    "开",  // TFT_CLASSIC_FAN_ON
    "关",  // TFT_CLASSIC_FAN_OFF
    "自动",  // TFT_CLASSIC_FAN_MODE_AUTO
    "常关",  // TFT_CLASSIC_FAN_MODE_FORCED_OFF
    "常开",  // TFT_CLASSIC_FAN_MODE_FORCED_ON
    "正常",  // TFT_CLASSIC_SENSE_OK
    "切断",  // TFT_CLASSIC_SENSE_CUT
    "正常",  // TFT_CLASSIC_STATE_NORMAL
    "警告",  // TFT_CLASSIC_STATE_WARNING
    "保护",  // TFT_CLASSIC_STATE_PROTECTED
    "已连接 %.15s %ddBm",  // TFT_CLASSIC_WIFI_STA_FMT
    "已连接 %.15s",  // TFT_CLASSIC_WIFI_STA_NORSSI_FMT
    "断开 %.31s",  // TFT_CLASSIC_WIFI_STA_ERR_FMT
    "连接中",  // TFT_CLASSIC_WIFI_STA_CONNECTING
    "热点 %.15s",  // TFT_CLASSIC_WIFI_AP_FMT
    "WiFi 已关闭",  // TFT_CLASSIC_WIFI_OFF
    "采样 %s %uHz/%uHz",  // TFT_CLASSIC_SMP_FMT
    "告警 0x%04X",  // TFT_CLASSIC_ALM_FMT
    "兼容",  // TFT_CLASSIC_PROF_COMPAT
    "均衡",  // TFT_CLASSIC_PROF_BALANCED
    "性能",  // TFT_CLASSIC_PROF_PERFORMANCE
    "实验",  // TFT_CLASSIC_PROF_EXPERIMENTAL
    "WingForce",  // TFT_CLASSIC_BOOT_BRAND
    "WingForce_12v2x6_Extended",  // TFT_CLASSIC_BOOT_PRODUCT_ID
    "WingForce 12v2x6 Extended",  // TFT_CLASSIC_BOOT_PRODUCT
    "版本 %s",  // TFT_CLASSIC_BOOT_VERSION_FMT
    "芯片 %s rev %u 核 %u",  // TFT_CLASSIC_BOOT_CHIP_FMT
    "闪存 %.1f MB  PSRAM %.1f MB",  // TFT_CLASSIC_BOOT_FLASH_FMT
    "空闲内存 %u B",  // TFT_CLASSIC_BOOT_HEAP_FMT
    "启动中...",  // TFT_CLASSIC_BOOT_STARTING
  },
  {  // 1 en
    "WINGFORCE 12V-2X6",  // TFT_CLASSIC_TITLE
    "CH-%c",  // TFT_CLASSIC_CH_LABEL_FMT
    "NORMAL",  // TFT_CLASSIC_STRIP_NORMAL
    "WARNING",  // TFT_CLASSIC_STRIP_WARNING
    "PROTECTION TRIGGERED",  // TFT_CLASSIC_STRIP_PROTECTED
    "TOTAL POWER",  // TFT_CLASSIC_PANEL_TOTAL
    "CABLE",  // TFT_CLASSIC_PANEL_CABLE
    "BOARD",  // TFT_CLASSIC_PANEL_BOARD
    "FAN",  // TFT_CLASSIC_PANEL_FAN
    "SENSE",  // TFT_CLASSIC_PANEL_SENSE
    "STATE",  // TFT_CLASSIC_PANEL_STATE
    "WIFI SETUP",  // TFT_CLASSIC_PROV_TITLE
    "SSID",  // TFT_CLASSIC_PROV_SSID
    "PASS",  // TFT_CLASSIC_PROV_PASS
    "URL",  // TFT_CLASSIC_PROV_URL
    "Join AP, open URL",  // TFT_CLASSIC_PROV_NOTE
    "LEFT %us",  // TFT_CLASSIC_PROV_LEFT_FMT
    "%.2f V",  // TFT_CLASSIC_VAL_V_FMT
    "--.-- V",  // TFT_CLASSIC_VAL_V_NA
    "%.2f A",  // TFT_CLASSIC_VAL_I_FMT
    "--.-- A",  // TFT_CLASSIC_VAL_I_NA
    "FAULT 0x%02X",  // TFT_CLASSIC_INFO_FAULT_FMT
    "NO SENSOR DATA",  // TFT_CLASSIC_INFO_NO_DATA
    "SENSORS OK",  // TFT_CLASSIC_INFO_SENSORS_OK
    "FAULT: %s",  // TFT_CLASSIC_INFO2_FAULT_FMT
    "TEST WARN + PROT",  // TFT_CLASSIC_INFO2_TEST_BOTH
    "TEST WARNING",  // TFT_CLASSIC_INFO2_TEST_WARNING
    "TEST PROTECTION",  // TFT_CLASSIC_INFO2_TEST_PROTECTION
    "SENSE CUT",  // TFT_CLASSIC_INFO2_SENSE_CUT
    "SENSE OK",  // TFT_CLASSIC_INFO2_SENSE_OK
    "AP DIRECT %.13s",  // TFT_CLASSIC_INFO3_AP_DIRECT_FMT
    "%.2f W",  // TFT_CLASSIC_P_TOTAL_FMT
    "--",  // TFT_CLASSIC_P_NA
    "ON",  // TFT_CLASSIC_FAN_ON
    "OFF",  // TFT_CLASSIC_FAN_OFF
    "AUTO",  // TFT_CLASSIC_FAN_MODE_AUTO
    "FORCED OFF",  // TFT_CLASSIC_FAN_MODE_FORCED_OFF
    "FORCED ON",  // TFT_CLASSIC_FAN_MODE_FORCED_ON
    "OK",  // TFT_CLASSIC_SENSE_OK
    "CUT",  // TFT_CLASSIC_SENSE_CUT
    "NORMAL",  // TFT_CLASSIC_STATE_NORMAL
    "WARNING",  // TFT_CLASSIC_STATE_WARNING
    "PROTECTED",  // TFT_CLASSIC_STATE_PROTECTED
    "STA %.15s %ddBm",  // TFT_CLASSIC_WIFI_STA_FMT
    "STA %.15s",  // TFT_CLASSIC_WIFI_STA_NORSSI_FMT
    "STA %.31s",  // TFT_CLASSIC_WIFI_STA_ERR_FMT
    "STA connecting",  // TFT_CLASSIC_WIFI_STA_CONNECTING
    "AP %.15s",  // TFT_CLASSIC_WIFI_AP_FMT
    "WiFi OFF",  // TFT_CLASSIC_WIFI_OFF
    "SMP %s %uHz/%uHz",  // TFT_CLASSIC_SMP_FMT
    "ALM 0x%04X",  // TFT_CLASSIC_ALM_FMT
    "compat",  // TFT_CLASSIC_PROF_COMPAT
    "balanced",  // TFT_CLASSIC_PROF_BALANCED
    "performance",  // TFT_CLASSIC_PROF_PERFORMANCE
    "experimental",  // TFT_CLASSIC_PROF_EXPERIMENTAL
    "WingForce",  // TFT_CLASSIC_BOOT_BRAND
    "WingForce_12v2x6_Extended",  // TFT_CLASSIC_BOOT_PRODUCT_ID
    "WingForce 12v2x6 Extended",  // TFT_CLASSIC_BOOT_PRODUCT
    "Version %s",  // TFT_CLASSIC_BOOT_VERSION_FMT
    "Chip %s rev %u cores %u",  // TFT_CLASSIC_BOOT_CHIP_FMT
    "Flash %.1f MB  PSRAM %.1f MB",  // TFT_CLASSIC_BOOT_FLASH_FMT
    "Free heap %u B",  // TFT_CLASSIC_BOOT_HEAP_FMT
    "Starting dashboard...",  // TFT_CLASSIC_BOOT_STARTING
  }
};

// RGB565 palettes for all 6 themes (theme 0 row is informational; theme 0 uses handwritten palette_init).
static const uint16_t kTftPalettes[TFT_THEME_COUNT][TFT_ROLE_COUNT] = {
  { 0x0000, 0x0128, 0x0883, 0xEF9E, 0x8472, 0x04A8, 0x2987, 0x2987, 0x06EB, 0xF945, 0xFC60, 0xFEE0, 0x451F, 0x52AB, 0x069B, 0x5800 },  // 0 CLASSIC DARK
  { 0xF7BE, 0xEF3B, 0xFFFF, 0x18E4, 0x5B0D, 0x13C7, 0xCE78, 0xCE78, 0x13C7, 0xC8C3, 0xBAE0, 0x9320, 0x1AEF, 0x8C50, 0x1AEF, 0xF6F8 },  // 1 PAPER LIGHT
  { 0x0000, 0x0000, 0x0000, 0xFFFF, 0xAD55, 0xFFFF, 0xFFFF, 0xAD55, 0xFFFF, 0xF800, 0xF800, 0xFFFF, 0xAD55, 0xAD55, 0xFFFF, 0x0000 },  // 2 HIGH CONTRAST
  { 0x1082, 0x18E3, 0x2945, 0xE73C, 0x8C71, 0xA514, 0x5ACB, 0x39E7, 0xCE59, 0xF9E7, 0xFD40, 0xFEEA, 0x8C71, 0x5ACB, 0xB5B6, 0x2945 },  // 3 GRAY ALARM
  { 0x0820, 0x1060, 0x1880, 0xFD84, 0xAB62, 0xCC02, 0x59C1, 0x3921, 0xCC02, 0xFE47, 0xCC02, 0xE4C5, 0x8AC2, 0x59C1, 0xFD84, 0x28C0 },  // 4 NIGHT AMBER
  { 0xFFFF, 0xFFFF, 0xFFFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFFFF },  // 5 MONO E-PAPER
};

// Parallel bilingual string tables: kTftStringsZh[i] <-> kTftStringsEn[i] (same index).
static const char *const kTftStringsZh[] = {
  "v",  // 0
  "正常",  // 1
  "警告",  // 2
  "已触发保护",  // 3
  "%.2f V",  // 4
  "--.-- V",  // 5
  "%.2f A",  // 6
  "--.-- A",  // 7
  "%.2f",  // 8
  "--.--",  // 9
  "%.2f W",  // 10
  "%.1f",  // 11
  "%.2f C",  // 12
  "--",  // 13
  "开",  // 14
  "关",  // 15
  "常关",  // 16
  "常开",  // 17
  "自动",  // 18
  "切断",  // 19
  "正常",  // 20
  "故障 0x",  // 21
  "无传感器数据",  // 22
  "传感器正常",  // 23
  "",  // 24
  "故障 ",  // 25
  "测试 警告+保护",  // 26
  "测试警告",  // 27
  "测试保护",  // 28
  "信号已切断",  // 29
  "信号正常",  // 30
  "热点直连 ",  // 31
  "已连接 ",  // 32
  " ",  // 33
  "dBm",  // 34
  "连接中",  // 35
  "热点 ",  // 36
  "WiFi 已关闭",  // 37
  ".local",  // 38
  "采样 ",  // 39
  "Hz/",  // 40
  "Hz",  // 41
  "/",  // 42
  "告警 0x",  // 43
  "http://192.168.4.1",  // 44
  "剩余 ",  // 45
  "s",  // 46
  "保护",  // 47
  "版本 ",  // 48
  "芯片 ",  // 49
  " rev ",  // 50
  " 核 ",  // 51
  "闪存 ",  // 52
  " MB  PSRAM ",  // 53
  " MB",  // 54
  "空闲内存 ",  // 55
  " B",  // 56
  "OK",  // 57
  "NA",  // 58
  "已切断",  // 59
  "WINGFORCE 12V-2X6",  // 60
  "CH-A",  // 61
  "CH-B",  // 62
  "CH-C",  // 63
  "CH-D",  // 64
  "CH-E",  // 65
  "CH-F",  // 66
  "总功率",  // 67
  "接头",  // 68
  "主板",  // 69
  "风扇",  // 70
  "信号",  // 71
  "状态",  // 72
  "WiFi 配网",  // 73
  "名称",  // 74
  "密码",  // 75
  "地址",  // 76
  "连热点打开地址",  // 77
  "WingForce",  // 78
  "WingForce_12v2x6_Extended",  // 79
  "WingForce 12v2x6 Extended",  // 80
  "启动中...",  // 81
  "深色工业",  // 82
  "通道",  // 83
  "电压",  // 84
  "电流",  // 85
  "V",  // 86
  "A",  // 87
  "TOTAL POWER",  // 88
  "W",  // 89
  "接头温度",  // 90
  "C",  // 91
  "账页 6 通道 / 汇总在下",  // 92
  "浅色纸感",  // 93
  "主板温度",  // 94
  "高对比",  // 95
  "",  // 96
  "条形 = 电流 / 告警阈值  刻度 = 75%",  // 97
  "灰阶告警",  // 98
  "BOARD",  // 99
  "FAN",  // 100
  "夜视琥珀",  // 101
  "状态",  // 102
  "状态 正常/无效  保护 = 反白块",  // 103
  "单色电子纸",  // 104
};

static const char *const kTftStringsEn[] = {
  "v",  // 0
  "NORMAL",  // 1
  "WARNING",  // 2
  "PROTECTION TRIGGERED",  // 3
  "%.2f V",  // 4
  "--.-- V",  // 5
  "%.2f A",  // 6
  "--.-- A",  // 7
  "%.2f",  // 8
  "--.--",  // 9
  "%.2f W",  // 10
  "%.1f",  // 11
  "%.2f C",  // 12
  "--",  // 13
  "ON",  // 14
  "OFF",  // 15
  "FORCED OFF",  // 16
  "FORCED ON",  // 17
  "AUTO",  // 18
  "CUT",  // 19
  "OK",  // 20
  "FAULT 0x",  // 21
  "NO SENSOR DATA",  // 22
  "SENSORS OK",  // 23
  "",  // 24
  "FAULT: ",  // 25
  "TEST WARN + PROT",  // 26
  "TEST WARNING",  // 27
  "TEST PROTECTION",  // 28
  "SENSE CUT",  // 29
  "SENSE OK",  // 30
  "AP DIRECT ",  // 31
  "STA ",  // 32
  " ",  // 33
  "dBm",  // 34
  "STA connecting",  // 35
  "AP ",  // 36
  "WiFi OFF",  // 37
  ".local",  // 38
  "SMP ",  // 39
  "Hz/",  // 40
  "Hz",  // 41
  "/",  // 42
  "ALM 0x",  // 43
  "http://192.168.4.1",  // 44
  "LEFT ",  // 45
  "s",  // 46
  "PROTECTED",  // 47
  "Version ",  // 48
  "Chip ",  // 49
  " rev ",  // 50
  " cores ",  // 51
  "Flash ",  // 52
  " MB  PSRAM ",  // 53
  " MB",  // 54
  "Free heap ",  // 55
  " B",  // 56
  "OK",  // 57
  "NA",  // 58
  "CUT",  // 59
  "WINGFORCE 12V-2X6",  // 60
  "CH-A",  // 61
  "CH-B",  // 62
  "CH-C",  // 63
  "CH-D",  // 64
  "CH-E",  // 65
  "CH-F",  // 66
  "TOTAL POWER",  // 67
  "CABLE",  // 68
  "BOARD",  // 69
  "FAN",  // 70
  "SENSE",  // 71
  "STATE",  // 72
  "WIFI SETUP",  // 73
  "SSID",  // 74
  "PASS",  // 75
  "URL",  // 76
  "Join AP, open URL",  // 77
  "WingForce",  // 78
  "WingForce_12v2x6_Extended",  // 79
  "WingForce 12v2x6 Extended",  // 80
  "Starting dashboard...",  // 81
  "CLASSIC DARK",  // 82
  "CH",  // 83
  "VOLTAGE",  // 84
  "CURRENT",  // 85
  "V",  // 86
  "A",  // 87
  "TOTAL POWER",  // 88
  "W",  // 89
  "CABLE",  // 90
  "C",  // 91
  "PAPER LEDGER  6 CHANNELS  /  TOTALS BELOW",  // 92
  "PAPER LIGHT",  // 93
  "BOARD",  // 94
  "HIGH CONTRAST",  // 95
  "SENSORS",  // 96
  "BAR = I / ALARM CURRENT   TICK = 75%",  // 97
  "GRAY ALARM",  // 98
  "BOARD",  // 99
  "FAN",  // 100
  "NIGHT AMBER",  // 101
  "STATUS",  // 102
  "STATUS OK / NA   PROTECTION = INVERTED BLOCK",  // 103
  "MONO E-PAPER",  // 104
};

// State texts: indices into kTftStringsZh/En for normal, warning, protected (same index both languages).
static const uint16_t kTftStateTexts[][3] = {
  { 1, 2, 3 },  // 0
  { 1, 2, 47 },  // 1
};

static const TftTplPart kTftTplParts[] = {
  { 0, TFT_VAR_NONE, TFT_VFMT_STR },  // 0
  { TFT_NONE16, TFT_VAR_VERSION, TFT_VFMT_STR },  // 1
  { 21, TFT_VAR_NONE, TFT_VFMT_STR },  // 2
  { TFT_NONE16, TFT_VAR_FAULT_MASK, TFT_VFMT_HEX2 },  // 3
  { TFT_NONE16, TFT_VAR_FAULT_DETAIL, TFT_VFMT_STR },  // 4
  { 25, TFT_VAR_NONE, TFT_VFMT_STR },  // 5
  { TFT_NONE16, TFT_VAR_FAULT_DETAIL, TFT_VFMT_STR },  // 6
  { 31, TFT_VAR_NONE, TFT_VFMT_STR },  // 7
  { TFT_NONE16, TFT_VAR_AP_SSID13, TFT_VFMT_STR },  // 8
  { 32, TFT_VAR_NONE, TFT_VFMT_STR },  // 9
  { TFT_NONE16, TFT_VAR_IP, TFT_VFMT_STR },  // 10
  { 33, TFT_VAR_NONE, TFT_VFMT_STR },  // 11
  { TFT_NONE16, TFT_VAR_RSSI, TFT_VFMT_INT },  // 12
  { 34, TFT_VAR_NONE, TFT_VFMT_STR },  // 13
  { 36, TFT_VAR_NONE, TFT_VFMT_STR },  // 14
  { TFT_NONE16, TFT_VAR_IP, TFT_VFMT_STR },  // 15
  { TFT_NONE16, TFT_VAR_MDNS, TFT_VFMT_STR },  // 16
  { 38, TFT_VAR_NONE, TFT_VFMT_STR },  // 17
  { TFT_NONE16, TFT_VAR_MDNS15, TFT_VFMT_STR },  // 18
  { 38, TFT_VAR_NONE, TFT_VFMT_STR },  // 19
  { 39, TFT_VAR_NONE, TFT_VFMT_STR },  // 20
  { TFT_NONE16, TFT_VAR_PROFILE, TFT_VFMT_STR },  // 21
  { 33, TFT_VAR_NONE, TFT_VFMT_STR },  // 22
  { TFT_NONE16, TFT_VAR_RATE_HZ, TFT_VFMT_UINT },  // 23
  { 40, TFT_VAR_NONE, TFT_VFMT_STR },  // 24
  { TFT_NONE16, TFT_VAR_TARGET_HZ, TFT_VFMT_UINT },  // 25
  { 41, TFT_VAR_NONE, TFT_VFMT_STR },  // 26
  { 39, TFT_VAR_NONE, TFT_VFMT_STR },  // 27
  { TFT_NONE16, TFT_VAR_PROFILE, TFT_VFMT_STR },  // 28
  { 33, TFT_VAR_NONE, TFT_VFMT_STR },  // 29
  { TFT_NONE16, TFT_VAR_RATE_HZ, TFT_VFMT_UINT },  // 30
  { 42, TFT_VAR_NONE, TFT_VFMT_STR },  // 31
  { TFT_NONE16, TFT_VAR_TARGET_HZ, TFT_VFMT_UINT },  // 32
  { 41, TFT_VAR_NONE, TFT_VFMT_STR },  // 33
  { 43, TFT_VAR_NONE, TFT_VFMT_STR },  // 34
  { TFT_NONE16, TFT_VAR_ALARM_FLAGS, TFT_VFMT_HEX4 },  // 35
  { TFT_NONE16, TFT_VAR_AP_SSID20, TFT_VFMT_STR },  // 36
  { TFT_NONE16, TFT_VAR_AP_PASS15, TFT_VFMT_STR },  // 37
  { 45, TFT_VAR_NONE, TFT_VFMT_STR },  // 38
  { TFT_NONE16, TFT_VAR_SECS, TFT_VFMT_UINT },  // 39
  { 46, TFT_VAR_NONE, TFT_VFMT_STR },  // 40
  { 48, TFT_VAR_NONE, TFT_VFMT_STR },  // 41
  { TFT_NONE16, TFT_VAR_VERSION, TFT_VFMT_STR },  // 42
  { 49, TFT_VAR_NONE, TFT_VFMT_STR },  // 43
  { TFT_NONE16, TFT_VAR_CHIP, TFT_VFMT_STR },  // 44
  { 50, TFT_VAR_NONE, TFT_VFMT_STR },  // 45
  { TFT_NONE16, TFT_VAR_REV, TFT_VFMT_UINT },  // 46
  { 51, TFT_VAR_NONE, TFT_VFMT_STR },  // 47
  { TFT_NONE16, TFT_VAR_CORES, TFT_VFMT_UINT },  // 48
  { 52, TFT_VAR_NONE, TFT_VFMT_STR },  // 49
  { TFT_NONE16, TFT_VAR_FLASH, TFT_VFMT_STR },  // 50
  { 53, TFT_VAR_NONE, TFT_VFMT_STR },  // 51
  { TFT_NONE16, TFT_VAR_PSRAM, TFT_VFMT_STR },  // 52
  { 54, TFT_VAR_NONE, TFT_VFMT_STR },  // 53
  { 55, TFT_VAR_NONE, TFT_VFMT_STR },  // 54
  { TFT_NONE16, TFT_VAR_HEAP, TFT_VFMT_UINT },  // 55
  { 56, TFT_VAR_NONE, TFT_VFMT_STR },  // 56
};

static const TftTemplate kTftTemplates[] = {
  { 0, 2 },  // 0
  { 2, 2 },  // 1
  { 4, 1 },  // 2
  { 5, 2 },  // 3
  { 7, 2 },  // 4
  { 9, 5 },  // 5
  { 14, 2 },  // 6
  { 16, 2 },  // 7
  { 18, 2 },  // 8
  { 20, 7 },  // 9
  { 27, 7 },  // 10
  { 34, 2 },  // 11
  { 36, 1 },  // 12
  { 37, 1 },  // 13
  { 38, 3 },  // 14
  { 41, 2 },  // 15
  { 43, 6 },  // 16
  { 49, 5 },  // 17
  { 54, 3 },  // 18
};

static const TftSrcCase kTftSrcCases[] = {
  { TFT_NONE16, 14, TFT_COND_FAN_ON, 0 },  // 0
  { TFT_NONE16, 16, TFT_COND_FAN_FORCED_OFF, 0 },  // 1
  { TFT_NONE16, 17, TFT_COND_FAN_FORCED_ON, 0 },  // 2
  { TFT_NONE16, 19, TFT_COND_SENSE_CUT, 0 },  // 3
  { 1, TFT_NONE16, TFT_COND_FAULT_NE_ZERO, 1 },  // 4
  { TFT_NONE16, 22, TFT_COND_CH_VALID_ZERO, 0 },  // 5
  { 2, TFT_NONE16, TFT_COND_FAULT_NE_ZERO, 1 },  // 6
  { 3, TFT_NONE16, TFT_COND_FAULT_NE_ZERO, 1 },  // 7
  { TFT_NONE16, 26, TFT_COND_TEST_BOTH, 0 },  // 8
  { TFT_NONE16, 27, TFT_COND_TEST_WARNING, 0 },  // 9
  { TFT_NONE16, 28, TFT_COND_TEST_PROTECTION, 0 },  // 10
  { TFT_NONE16, 29, TFT_COND_SENSE_CUT, 0 },  // 11
  { 4, TFT_NONE16, TFT_COND_AP_DIRECT, 1 },  // 12
  { 5, TFT_NONE16, TFT_COND_WIFI_CONNECTED, 1 },  // 13
  { TFT_NONE16, 35, TFT_COND_WIFI_CONNECTING, 0 },  // 14
  { 6, TFT_NONE16, TFT_COND_WIFI_AP, 1 },  // 15
  { TFT_NONE16, 37, TFT_COND_WIFI_OFF, 0 },  // 16
  { 5, TFT_NONE16, TFT_COND_WIFI_CONNECTED, 1 },  // 17
  { TFT_NONE16, 35, TFT_COND_WIFI_CONNECTING, 0 },  // 18
  { 6, TFT_NONE16, TFT_COND_WIFI_AP, 1 },  // 19
  { TFT_NONE16, 37, TFT_COND_WIFI_OFF, 0 },  // 20
  { TFT_NONE16, 59, TFT_COND_SENSE_CUT, 0 },  // 21
};

static const TftSource kTftSources[] = {
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 0, TFT_SRC_STATE_TEXT, TFT_FIELD_NONE, 255, 0 },
  { 4, 5, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_CHANNEL, TFT_FIELD_V, 255, 0 },
  { 6, 7, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_CHANNEL, TFT_FIELD_I, 255, 0 },
  { 8, 9, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_CHANNEL, TFT_FIELD_V, 255, 0 },
  { 8, 9, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_CHANNEL, TFT_FIELD_I, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_CHANNEL_VALID, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_CHANNEL_RATIO, TFT_FIELD_I, 255, 0 },
  { 10, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_SCALAR, TFT_FIELD_P_TOTAL, 255, 0 },
  { 8, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_SCALAR, TFT_FIELD_P_TOTAL, 255, 0 },
  { 11, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_SCALAR, TFT_FIELD_P_TOTAL, 255, 0 },
  { 12, 13, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_SCALAR, TFT_FIELD_T_CABLE, 31, 0 },
  { 8, 13, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_SCALAR, TFT_FIELD_T_CABLE, 31, 0 },
  { 12, 13, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_SCALAR, TFT_FIELD_T_BOARD, 32, 0 },
  { 8, 13, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_SCALAR, TFT_FIELD_T_BOARD, 32, 0 },
  { TFT_NONE16, TFT_NONE16, 15, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_ENUM, TFT_FIELD_NONE, 255, 1 },
  { TFT_NONE16, TFT_NONE16, 18, 1, TFT_NONE16, TFT_NONE16, TFT_SRC_ENUM, TFT_FIELD_NONE, 255, 2 },
  { TFT_NONE16, TFT_NONE16, 20, 3, TFT_NONE16, TFT_NONE16, TFT_SRC_ENUM, TFT_FIELD_NONE, 255, 1 },
  { TFT_NONE16, TFT_NONE16, 23, 4, TFT_NONE16, TFT_NONE16, TFT_SRC_COMPOSITE, TFT_FIELD_NONE, 255, 2 },
  { TFT_NONE16, TFT_NONE16, 24, 6, TFT_NONE16, TFT_NONE16, TFT_SRC_COMPOSITE, TFT_FIELD_NONE, 255, 1 },
  { TFT_NONE16, TFT_NONE16, 30, 7, TFT_NONE16, TFT_NONE16, TFT_SRC_COMPOSITE, TFT_FIELD_NONE, 255, 5 },
  { TFT_NONE16, TFT_NONE16, 24, 12, TFT_NONE16, TFT_NONE16, TFT_SRC_COMPOSITE, TFT_FIELD_NONE, 255, 1 },
  { TFT_NONE16, TFT_NONE16, 37, 13, TFT_NONE16, TFT_NONE16, TFT_SRC_COMPOSITE, TFT_FIELD_NONE, 255, 4 },
  { TFT_NONE16, TFT_NONE16, 37, 17, TFT_NONE16, TFT_NONE16, TFT_SRC_COMPOSITE, TFT_FIELD_NONE, 255, 4 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 7, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 8, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 10, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 11, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 13, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { 44, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_LITERAL, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 1, TFT_SRC_STATE_TEXT, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
  { 57, 58, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_SRC_CHANNEL_STATUS, TFT_FIELD_NONE, 255, 0 },
  { TFT_NONE16, TFT_NONE16, 20, 21, TFT_NONE16, TFT_NONE16, TFT_SRC_ENUM, TFT_FIELD_NONE, 255, 1 },
  { TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 11, TFT_NONE16, TFT_SRC_TEMPLATE, TFT_FIELD_NONE, 255, 0 },
};

static const TftRule kTftColorRules[] = {
  { TFT_COND_INVALID, 4 },  // 0
  { TFT_COND_V_LT_112, 10 },  // 1
  { TFT_COND_V_GT_127, 10 },  // 2
  { TFT_COND_INVALID, 4 },  // 3
  { TFT_COND_I_GE_ALARM_CURRENT, 9 },  // 4
  { TFT_COND_I_GE_075_ALARM_CURRENT, 10 },  // 5
  { TFT_COND_I_LT_HALF_AVG, 12 },  // 6
  { TFT_COND_INVALID, 9 },  // 7
  { TFT_COND_I_GE_ALARM_CURRENT, 9 },  // 8
  { TFT_COND_FAULT_NE_ZERO, 9 },  // 9
  { TFT_COND_CH_VALID_ZERO, 10 },  // 10
  { TFT_COND_FAULT_NE_ZERO, 9 },  // 11
  { TFT_COND_TEST_WARNING, 11 },  // 12
  { TFT_COND_TEST_PROTECTION, 11 },  // 13
  { TFT_COND_SENSE_CUT, 9 },  // 14
  { TFT_COND_AP_DIRECT, 14 },  // 15
  { TFT_COND_P_TOTAL_GE_675, 9 },  // 16
  { TFT_COND_P_TOTAL_GE_600, 10 },  // 17
  { TFT_COND_TEMP_INVALID_CABLE, 4 },  // 18
  { TFT_COND_T_GE_ALARM_TMP, 9 },  // 19
  { TFT_COND_T_GE_ALARM_TMP_M10, 10 },  // 20
  { TFT_COND_TEMP_INVALID_BOARD, 4 },  // 21
  { TFT_COND_T_GE_ALARM_TMP, 9 },  // 22
  { TFT_COND_T_GE_ALARM_TMP_M10, 10 },  // 23
  { TFT_COND_FAN_ON, 8 },  // 24
  { TFT_COND_FAN_ON, 8 },  // 25
  { TFT_COND_SENSE_CUT, 9 },  // 26
  { TFT_COND_STATE_PROTECTED, 9 },  // 27
  { TFT_COND_STATE_WARNING, 10 },  // 28
  { TFT_COND_ALARM_FLAGS_NE_ZERO, 10 },  // 29
  { TFT_COND_WIFI_OFF, 4 },  // 30
  { TFT_COND_WIFI_PROVISIONING, 10 },  // 31
  { TFT_COND_WIFI_CONNECTING, 10 },  // 32
  { TFT_COND_STATE_PROTECTED, 9 },  // 33
  { TFT_COND_PROTECTION_FLAG, 9 },  // 34
  { TFT_COND_ALARM_FLAGS_NE_ZERO, 10 },  // 35
  { TFT_COND_SECS_LE_15, 9 },  // 36
  { TFT_COND_SECS_LE_60, 10 },  // 37
  { TFT_COND_STATE_WARNING, 10 },  // 38
  { TFT_COND_STATE_PROTECTED, 9 },  // 39
  { TFT_COND_FAULT_NE_ZERO, 9 },  // 40
  { TFT_COND_STATE_WARNING, 9 },  // 41
  { TFT_COND_STATE_PROTECTED, 9 },  // 42
  { TFT_COND_INVALID, 4 },  // 43
  { TFT_COND_I_GE_ALARM_CURRENT, 9 },  // 44
  { TFT_COND_I_GE_075_ALARM_CURRENT, 10 },  // 45
  { TFT_COND_STATE_WARNING, 3 },  // 46
  { TFT_COND_STATE_PROTECTED, 3 },  // 47
};
static const TftValueSpec kTftColorSpecs[] = {
  { 0, 0, 0 },  // 0
  { 0, 1, 0 },  // 1
  { 0, 3, 0 },  // 2
  { 0, 14, 0 },  // 3
  { 0, 4, 0 },  // 4
  { 0, 2, 0 },  // 5
  { 0, 3, 3 },  // 6
  { 3, 3, 4 },  // 7
  { 7, 8, 2 },  // 8
  { 9, 8, 2 },  // 9
  { 11, 5, 4 },  // 10
  { 15, 0, 1 },  // 11
  { 16, 3, 2 },  // 12
  { 18, 3, 3 },  // 13
  { 21, 3, 3 },  // 14
  { 24, 13, 1 },  // 15
  { 25, 4, 1 },  // 16
  { 26, 8, 1 },  // 17
  { 27, 8, 3 },  // 18
  { 30, 3, 3 },  // 19
  { 33, 4, 3 },  // 20
  { 36, 14, 2 },  // 21
  { 38, 6, 0 },  // 22
  { 38, 7, 0 },  // 23
  { 38, 4, 2 },  // 24
  { 40, 4, 1 },  // 25
  { 41, 4, 2 },  // 26
  { 43, 3, 3 },  // 27
  { 46, 3, 2 },  // 28
};
static const TftRule kTftShapeRules[] = {
  { TFT_COND_STATE_WARNING, TFT_SHAPE_TRIANGLE },  // 0
  { TFT_COND_STATE_PROTECTED, TFT_SHAPE_SQUARE },  // 1
  { TFT_COND_INVALID, TFT_SHAPE_CROSS },  // 2
  { TFT_COND_SENSE_CUT, TFT_SHAPE_SQUARE },  // 3
};
static const TftValueSpec kTftShapeSpecs[] = {
  { 0, TFT_SHAPE_SQUARE, 0 },  // 0
  { 0, TFT_SHAPE_NONE, 2 },  // 1
  { 2, TFT_SHAPE_SQUARE, 1 },  // 2
  { 3, TFT_SHAPE_HOLLOW_SQUARE, 1 },  // 3
};

static const TftElem kTftElems_t1_L_layoutStatic[] = {
  { 0, 0, 480, 320, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 480, 320, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 420, 4, 56, 16, 472, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 480, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 0, 44, 480, 1, 0, 44, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_strip
  { 8, 47, 12, 8, 8, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 83, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ch
  { 90, 47, 42, 8, 90, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 84, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_v
  { 210, 47, 42, 8, 210, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 85, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_i
  { 330, 47, 12, 8, 330, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 20, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ok
  { 8, 62, 30, 16, 8, 62, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 136, 66, 6, 8, 136, 66, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 256, 66, 6, 8, 256, 66, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 0, 82, 480, 1, 0, 82, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 8, 86, 30, 16, 8, 86, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 136, 90, 6, 8, 136, 90, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 256, 90, 6, 8, 256, 90, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 0, 106, 480, 1, 0, 106, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 8, 110, 30, 16, 8, 110, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 136, 114, 6, 8, 136, 114, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 256, 114, 6, 8, 256, 114, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 0, 130, 480, 1, 0, 130, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 8, 134, 30, 16, 8, 134, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 136, 138, 6, 8, 136, 138, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 256, 138, 6, 8, 256, 138, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 0, 154, 480, 1, 0, 154, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 8, 158, 30, 16, 8, 158, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 136, 162, 6, 8, 136, 162, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 256, 162, 6, 8, 256, 162, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 0, 178, 480, 1, 0, 178, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 8, 182, 30, 16, 8, 182, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 136, 186, 6, 8, 136, 186, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 256, 186, 6, 8, 256, 186, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 202, 480, 1, 0, 202, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 0, 224, 480, 1, 0, 224, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_band
  { 8, 228, 66, 8, 8, 228, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 104, 250, 10, 16, 104, 250, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 150, 230, 30, 8, 150, 230, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 90, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 238, 230, 6, 8, 238, 230, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 150, 250, 30, 8, 150, 250, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 238, 250, 6, 8, 238, 250, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 300, 230, 18, 8, 300, 230, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 300, 250, 30, 8, 300, 250, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 270, 480, 1, 0, 270, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 298, 246, 8, 8, 298, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 92, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t1_L_layoutDynamic[] = {
  { 20, 25, 456, 18, 26, 26, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 28, 12, 12, 4, 28, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 90, 62, 42, 16, 129, 62, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 210, 62, 42, 16, 249, 62, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 330, 65, 10, 10, 330, 65, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 90, 86, 42, 16, 129, 86, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 210, 86, 42, 16, 249, 86, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 330, 89, 10, 10, 330, 89, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 90, 110, 42, 16, 129, 110, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 210, 110, 42, 16, 249, 110, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 330, 113, 10, 10, 330, 113, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 90, 134, 42, 16, 129, 134, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 210, 134, 42, 16, 249, 134, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 330, 137, 10, 10, 330, 137, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 90, 158, 42, 16, 129, 158, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 210, 158, 42, 16, 249, 158, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 330, 161, 10, 10, 330, 161, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 90, 182, 42, 16, 129, 182, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 210, 182, 42, 16, 249, 182, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 330, 185, 10, 10, 330, 185, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 8, 238, 96, 26, 9, 238, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 186, 226, 50, 16, 233, 226, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 186, 246, 50, 16, 233, 246, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 324, 228, 12, 12, 324, 228, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 340, 226, 32, 16, 341, 226, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 376, 230, 64, 8, 377, 230, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 336, 246, 40, 16, 337, 246, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 382, 248, 12, 12, 382, 248, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 8, 206, 112, 16, 9, 206, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 210, 118, 8, 129, 210, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 274, 168, 8, 9, 274, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 180, 274, 132, 8, 181, 274, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 286, 172, 8, 9, 286, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 190, 286, 64, 8, 191, 286, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t1_L_provStatic[] = {
  { 102, 61, 150, 26, 102, 61, 3, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 73, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_title
  { 102, 97, 48, 16, 102, 97, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 74, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_ssid
  { 102, 119, 48, 16, 102, 119, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 75, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_pass
  { 102, 141, 48, 16, 102, 141, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 76, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_url
  { 102, 201, 116, 16, 102, 201, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 77, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_note
};

static const TftElem kTftElems_t1_L_provDynamic[] = {
  { 154, 97, 204, 16, 155, 97, 3, 5, TFT_NONE16, TFT_NONE16, 0, 34, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_ssid
  { 154, 119, 204, 16, 155, 119, 2, 5, TFT_NONE16, TFT_NONE16, 0, 30, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_pass
  { 154, 141, 204, 16, 155, 141, 2, 5, TFT_NONE16, TFT_NONE16, 0, 31, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_url
  { 102, 167, 204, 26, 103, 167, 21, 5, TFT_NONE16, TFT_NONE16, 0, 32, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_left
};

static const TftElem kTftElems_t1_L_boot[] = {
  { 177, 47, 126, 26, 240, 60, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 78, TFT_KIND_TEXT, 4, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_product
  { 148, 88, 184, 16, 240, 96, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 79, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_slug
  { 151, 110, 178, 16, 240, 118, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 80, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_title
  { 196, 134, 88, 16, 240, 142, 2, 0, TFT_NONE16, TFT_NONE16, 0, 35, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_version
  { 145, 156, 191, 16, 240, 164, 2, 0, TFT_NONE16, TFT_NONE16, 0, 36, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_chip
  { 145, 178, 190, 16, 240, 186, 2, 0, TFT_NONE16, TFT_NONE16, 0, 37, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_flash
  { 173, 200, 134, 16, 240, 208, 2, 0, TFT_NONE16, TFT_NONE16, 0, 38, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_heap
  { 173, 224, 134, 16, 240, 232, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 81, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_start
  { 199, 264, 83, 16, 240, 272, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 93, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_theme
};

static const TftElem kTftElems_t1_P_layoutStatic[] = {
  { 0, 0, 320, 480, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 320, 480, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 260, 4, 56, 16, 312, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 320, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 0, 44, 320, 1, 0, 44, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_strip
  { 8, 47, 12, 8, 8, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 83, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ch
  { 68, 47, 42, 8, 68, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 84, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_v
  { 148, 47, 42, 8, 148, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 85, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_i
  { 210, 47, 12, 8, 210, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 20, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ok
  { 8, 70, 30, 16, 8, 70, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 114, 74, 6, 8, 114, 74, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 194, 74, 6, 8, 194, 74, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 0, 98, 320, 1, 0, 98, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 8, 110, 30, 16, 8, 110, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 114, 114, 6, 8, 114, 114, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 194, 114, 6, 8, 194, 114, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 0, 138, 320, 1, 0, 138, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 8, 150, 30, 16, 8, 150, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 114, 154, 6, 8, 114, 154, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 194, 154, 6, 8, 194, 154, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 0, 178, 320, 1, 0, 178, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 8, 190, 30, 16, 8, 190, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 114, 194, 6, 8, 114, 194, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 194, 194, 6, 8, 194, 194, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 0, 218, 320, 1, 0, 218, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 8, 230, 30, 16, 8, 230, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 114, 234, 6, 8, 114, 234, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 194, 234, 6, 8, 194, 234, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 0, 258, 320, 1, 0, 258, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 8, 270, 30, 16, 8, 270, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 114, 274, 6, 8, 114, 274, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 194, 274, 6, 8, 194, 274, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 298, 320, 1, 0, 298, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 0, 320, 320, 1, 0, 320, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_band
  { 8, 324, 66, 8, 8, 324, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 104, 346, 10, 16, 104, 346, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 8, 366, 30, 8, 8, 366, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 96, 366, 6, 8, 96, 366, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 8, 386, 30, 8, 8, 386, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 96, 386, 6, 8, 96, 386, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 150, 326, 18, 8, 150, 326, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 150, 366, 30, 8, 150, 366, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 410, 320, 1, 0, 410, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 446, 246, 8, 8, 446, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 92, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t1_P_layoutDynamic[] = {
  { 20, 25, 296, 18, 26, 26, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 28, 12, 12, 4, 28, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 68, 70, 42, 16, 107, 70, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 148, 70, 42, 16, 187, 70, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 210, 73, 10, 10, 210, 73, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 68, 110, 42, 16, 107, 110, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 148, 110, 42, 16, 187, 110, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 210, 113, 10, 10, 210, 113, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 68, 150, 42, 16, 107, 150, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 148, 150, 42, 16, 187, 150, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 210, 153, 10, 10, 210, 153, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 68, 190, 42, 16, 107, 190, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 148, 190, 42, 16, 187, 190, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 210, 193, 10, 10, 210, 193, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 68, 230, 42, 16, 107, 230, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 148, 230, 42, 16, 187, 230, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 210, 233, 10, 10, 210, 233, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 68, 270, 42, 16, 107, 270, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 148, 270, 42, 16, 187, 270, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 210, 273, 10, 10, 210, 273, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 8, 334, 96, 26, 9, 334, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 44, 362, 50, 16, 91, 362, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 44, 382, 50, 16, 91, 382, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 174, 324, 12, 12, 174, 324, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 190, 322, 32, 16, 191, 322, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 226, 326, 64, 8, 227, 326, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 186, 362, 40, 16, 187, 362, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 230, 364, 12, 12, 230, 364, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 8, 302, 112, 16, 9, 302, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 306, 118, 8, 129, 306, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 414, 168, 8, 9, 414, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 180, 414, 132, 8, 181, 414, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 426, 172, 8, 9, 426, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 190, 426, 64, 8, 191, 426, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t1_P_provStatic[] = {
  { 22, 61, 150, 26, 22, 61, 3, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 73, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_title
  { 22, 97, 48, 16, 22, 97, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 74, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_ssid
  { 22, 119, 48, 16, 22, 119, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 75, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_pass
  { 22, 141, 48, 16, 22, 141, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 76, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_url
  { 22, 201, 116, 16, 22, 201, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 77, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_note
};

static const TftElem kTftElems_t1_P_provDynamic[] = {
  { 74, 97, 204, 16, 75, 97, 3, 5, TFT_NONE16, TFT_NONE16, 0, 34, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_ssid
  { 74, 119, 204, 16, 75, 119, 2, 5, TFT_NONE16, TFT_NONE16, 0, 30, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_pass
  { 74, 141, 204, 16, 75, 141, 2, 5, TFT_NONE16, TFT_NONE16, 0, 31, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_url
  { 22, 167, 204, 26, 23, 167, 21, 5, TFT_NONE16, TFT_NONE16, 0, 32, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_left
};

static const TftElem kTftElems_t1_P_boot[] = {
  { 97, 147, 126, 26, 160, 160, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 78, TFT_KIND_TEXT, 4, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_product
  { 68, 188, 184, 16, 160, 196, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 79, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_slug
  { 71, 210, 178, 16, 160, 218, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 80, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_title
  { 116, 234, 88, 16, 160, 242, 2, 0, TFT_NONE16, TFT_NONE16, 0, 35, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_version
  { 65, 256, 191, 16, 160, 264, 2, 0, TFT_NONE16, TFT_NONE16, 0, 36, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_chip
  { 65, 278, 190, 16, 160, 286, 2, 0, TFT_NONE16, TFT_NONE16, 0, 37, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_flash
  { 93, 300, 134, 16, 160, 308, 2, 0, TFT_NONE16, TFT_NONE16, 0, 38, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_heap
  { 93, 324, 134, 16, 160, 332, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 81, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_start
  { 119, 364, 83, 16, 160, 372, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 93, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_theme
};

static const TftElem kTftElems_t2_L_layoutStatic[] = {
  { 0, 0, 480, 320, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 480, 320, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 2 },  // page_frame
  { 8, 24, 130, 16, 8, 24, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 420, 24, 56, 16, 472, 24, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 240, 44, 1, 180, 240, 44, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_V, 1 },  // grid_v
  { 0, 104, 480, 1, 0, 104, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h1
  { 0, 164, 480, 1, 0, 164, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h2
  { 8, 48, 30, 16, 8, 48, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 112, 56, 8, 16, 112, 56, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_a
  { 174, 52, 8, 16, 174, 52, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 248, 48, 30, 16, 248, 48, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 352, 56, 8, 16, 352, 56, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_a
  { 414, 52, 8, 16, 414, 52, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 8, 108, 30, 16, 8, 108, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 112, 116, 8, 16, 112, 116, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_a
  { 174, 112, 8, 16, 174, 112, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 248, 108, 30, 16, 248, 108, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 352, 116, 8, 16, 352, 116, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_a
  { 414, 112, 8, 16, 414, 112, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 8, 168, 30, 16, 8, 168, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 112, 176, 8, 16, 112, 176, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_a
  { 174, 172, 8, 16, 174, 172, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 248, 168, 30, 16, 248, 168, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 352, 176, 8, 16, 352, 176, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_a
  { 414, 172, 8, 16, 414, 172, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 8, 250, 66, 8, 8, 250, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 104, 270, 10, 16, 104, 270, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 170, 252, 30, 8, 170, 252, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 90, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 258, 248, 8, 16, 258, 248, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 170, 272, 30, 8, 170, 272, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 94, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 258, 268, 8, 16, 258, 268, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 300, 252, 30, 8, 300, 252, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 300, 272, 18, 8, 300, 272, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 0, 288, 480, 1, 0, 288, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
};

static const TftElem kTftElems_t2_L_layoutDynamic[] = {
  { 20, 2, 456, 18, 26, 3, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 5, 12, 12, 4, 5, 26, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 8, 70, 10, 10, 8, 70, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 44, 46, 66, 26, 107, 46, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 128, 52, 44, 16, 169, 52, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 248, 70, 10, 10, 248, 70, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 284, 46, 66, 26, 347, 46, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 368, 52, 44, 16, 409, 52, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 8, 130, 10, 10, 8, 130, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 44, 106, 66, 26, 107, 106, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 128, 112, 44, 16, 169, 112, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 248, 130, 10, 10, 248, 130, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 284, 106, 66, 26, 347, 106, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 368, 112, 44, 16, 409, 112, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 8, 190, 10, 10, 8, 190, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 44, 166, 66, 26, 107, 166, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 128, 172, 44, 16, 169, 172, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 248, 190, 10, 10, 248, 190, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 284, 166, 66, 26, 347, 166, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 368, 172, 44, 16, 409, 172, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 8, 228, 112, 16, 9, 228, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 232, 118, 8, 129, 232, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 260, 96, 26, 9, 260, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 206, 248, 50, 16, 253, 248, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 206, 268, 50, 16, 253, 268, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 336, 248, 40, 16, 337, 248, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 382, 250, 12, 12, 382, 250, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 324, 270, 12, 12, 324, 270, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 340, 268, 32, 16, 341, 268, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 376, 272, 64, 8, 377, 272, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 8, 292, 168, 8, 9, 292, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 180, 292, 132, 8, 181, 292, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 304, 172, 8, 9, 304, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 190, 304, 64, 8, 191, 304, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t2_L_provStatic[] = {
  { 102, 37, 150, 26, 102, 37, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 73, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_title
  { 102, 73, 48, 16, 102, 73, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 74, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_ssid
  { 102, 95, 48, 16, 102, 95, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 75, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_pass
  { 102, 117, 48, 16, 102, 117, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 76, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_url
  { 102, 177, 116, 16, 102, 177, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 77, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_note
};

static const TftElem kTftElems_t2_L_provDynamic[] = {
  { 154, 73, 204, 16, 155, 73, 2, 5, TFT_NONE16, TFT_NONE16, 0, 34, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_ssid
  { 154, 95, 204, 16, 155, 95, 2, 5, TFT_NONE16, TFT_NONE16, 0, 30, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_pass
  { 154, 117, 204, 16, 155, 117, 2, 5, TFT_NONE16, TFT_NONE16, 0, 31, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_url
  { 102, 143, 204, 26, 103, 143, 21, 5, TFT_NONE16, TFT_NONE16, 0, 32, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_left
};

static const TftElem kTftElems_t2_L_boot[] = {
  { 177, 47, 126, 26, 240, 60, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 78, TFT_KIND_TEXT, 4, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_product
  { 148, 88, 184, 16, 240, 96, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 79, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_slug
  { 151, 110, 178, 16, 240, 118, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 80, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_title
  { 196, 134, 88, 16, 240, 142, 2, 0, TFT_NONE16, TFT_NONE16, 0, 35, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_version
  { 145, 156, 191, 16, 240, 164, 2, 0, TFT_NONE16, TFT_NONE16, 0, 36, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_chip
  { 145, 178, 190, 16, 240, 186, 2, 0, TFT_NONE16, TFT_NONE16, 0, 37, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_flash
  { 173, 200, 134, 16, 240, 208, 2, 0, TFT_NONE16, TFT_NONE16, 0, 38, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_heap
  { 173, 224, 134, 16, 240, 232, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 81, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_start
  { 190, 264, 100, 16, 240, 272, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 95, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_theme
};

static const TftElem kTftElems_t2_P_layoutStatic[] = {
  { 0, 0, 320, 480, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 320, 480, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 2 },  // page_frame
  { 8, 24, 130, 16, 8, 24, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 260, 24, 56, 16, 312, 24, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 160, 44, 1, 288, 160, 44, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_V, 1 },  // grid_v
  { 0, 140, 320, 1, 0, 140, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h1
  { 0, 236, 320, 1, 0, 236, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h2
  { 6, 50, 30, 16, 6, 50, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 74, 98, 8, 16, 74, 98, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_a
  { 136, 54, 8, 16, 136, 54, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 166, 50, 30, 16, 166, 50, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 234, 98, 8, 16, 234, 98, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_a
  { 296, 54, 8, 16, 296, 54, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 6, 146, 30, 16, 6, 146, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 74, 194, 8, 16, 74, 194, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_a
  { 136, 150, 8, 16, 136, 150, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 166, 146, 30, 16, 166, 146, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 234, 194, 8, 16, 234, 194, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_a
  { 296, 150, 8, 16, 296, 150, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 6, 242, 30, 16, 6, 242, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 74, 290, 8, 16, 74, 290, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_a
  { 136, 246, 8, 16, 136, 246, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 166, 242, 30, 16, 166, 242, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 234, 290, 8, 16, 234, 290, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_a
  { 296, 246, 8, 16, 296, 246, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 8, 358, 66, 8, 8, 358, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 104, 378, 10, 16, 104, 378, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 8, 402, 30, 8, 8, 402, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 96, 398, 8, 16, 96, 398, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 8, 422, 30, 8, 8, 422, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 96, 418, 8, 16, 96, 418, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 170, 402, 30, 8, 170, 402, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 170, 422, 18, 8, 170, 422, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 0, 440, 320, 1, 0, 440, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
};

static const TftElem kTftElems_t2_P_layoutDynamic[] = {
  { 20, 2, 296, 18, 26, 3, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 5, 12, 12, 4, 5, 26, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 6, 72, 10, 10, 6, 72, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 6, 88, 66, 26, 69, 88, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 90, 54, 44, 16, 131, 54, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 166, 72, 10, 10, 166, 72, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 166, 88, 66, 26, 229, 88, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 250, 54, 44, 16, 291, 54, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 6, 168, 10, 10, 6, 168, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 6, 184, 66, 26, 69, 184, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 90, 150, 44, 16, 131, 150, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 166, 168, 10, 10, 166, 168, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 166, 184, 66, 26, 229, 184, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 250, 150, 44, 16, 291, 150, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 6, 264, 10, 10, 6, 264, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 6, 280, 66, 26, 69, 280, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 90, 246, 44, 16, 131, 246, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 166, 264, 10, 10, 166, 264, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 166, 280, 66, 26, 229, 280, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 250, 246, 44, 16, 291, 246, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 8, 336, 112, 16, 9, 336, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 340, 118, 8, 129, 340, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 368, 96, 26, 9, 368, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 44, 398, 50, 16, 91, 398, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 44, 418, 50, 16, 91, 418, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 206, 398, 40, 16, 207, 398, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 252, 400, 12, 12, 252, 400, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 194, 420, 12, 12, 194, 420, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 210, 418, 32, 16, 211, 418, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 246, 422, 64, 8, 247, 422, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 8, 444, 168, 8, 9, 444, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 180, 444, 132, 8, 181, 444, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 456, 172, 8, 9, 456, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 190, 456, 64, 8, 191, 456, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t2_P_provStatic[] = {
  { 22, 37, 150, 26, 22, 37, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 73, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_title
  { 22, 73, 48, 16, 22, 73, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 74, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_ssid
  { 22, 95, 48, 16, 22, 95, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 75, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_pass
  { 22, 117, 48, 16, 22, 117, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 76, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_url
  { 22, 177, 116, 16, 22, 177, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 77, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_note
};

static const TftElem kTftElems_t2_P_provDynamic[] = {
  { 74, 73, 204, 16, 75, 73, 2, 5, TFT_NONE16, TFT_NONE16, 0, 34, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_ssid
  { 74, 95, 204, 16, 75, 95, 2, 5, TFT_NONE16, TFT_NONE16, 0, 30, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_pass
  { 74, 117, 204, 16, 75, 117, 2, 5, TFT_NONE16, TFT_NONE16, 0, 31, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_url
  { 22, 143, 204, 26, 23, 143, 21, 5, TFT_NONE16, TFT_NONE16, 0, 32, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_left
};

static const TftElem kTftElems_t2_P_boot[] = {
  { 97, 147, 126, 26, 160, 160, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 78, TFT_KIND_TEXT, 4, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_product
  { 68, 188, 184, 16, 160, 196, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 79, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_slug
  { 71, 210, 178, 16, 160, 218, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 80, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_title
  { 116, 234, 88, 16, 160, 242, 2, 0, TFT_NONE16, TFT_NONE16, 0, 35, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_version
  { 65, 256, 191, 16, 160, 264, 2, 0, TFT_NONE16, TFT_NONE16, 0, 36, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_chip
  { 65, 278, 190, 16, 160, 286, 2, 0, TFT_NONE16, TFT_NONE16, 0, 37, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_flash
  { 93, 300, 134, 16, 160, 308, 2, 0, TFT_NONE16, TFT_NONE16, 0, 38, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_heap
  { 93, 324, 134, 16, 160, 332, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 81, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_start
  { 110, 364, 100, 16, 160, 372, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 95, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_theme
};

static const TftElem kTftElems_t3_L_layoutStatic[] = {
  { 0, 0, 480, 320, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 480, 320, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 420, 4, 56, 16, 472, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 480, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 8, 55, 30, 16, 8, 55, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 94, 59, 6, 8, 94, 59, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 156, 59, 6, 8, 156, 59, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 8, 80, 312, 1, 8, 80, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 8, 89, 30, 16, 8, 89, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 94, 93, 6, 8, 94, 93, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 156, 93, 6, 8, 156, 93, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 8, 114, 312, 1, 8, 114, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 8, 123, 30, 16, 8, 123, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 94, 127, 6, 8, 94, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 156, 127, 6, 8, 156, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 8, 148, 312, 1, 8, 148, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 8, 157, 30, 16, 8, 157, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 94, 161, 6, 8, 94, 161, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 156, 161, 6, 8, 156, 161, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 8, 182, 312, 1, 8, 182, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 8, 191, 30, 16, 8, 191, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 94, 195, 6, 8, 94, 195, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 156, 195, 6, 8, 156, 195, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 8, 216, 312, 1, 8, 216, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 8, 225, 30, 16, 8, 225, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 94, 229, 6, 8, 94, 229, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 156, 229, 6, 8, 156, 229, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 250, 480, 1, 0, 250, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 330, 48, 66, 8, 330, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 426, 68, 10, 16, 426, 68, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 330, 92, 30, 8, 330, 92, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 418, 92, 6, 8, 418, 92, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 330, 112, 30, 8, 330, 112, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 418, 112, 6, 8, 418, 112, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 330, 132, 18, 8, 330, 132, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 330, 152, 30, 8, 330, 152, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 330, 176, 42, 8, 330, 176, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 96, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors_label
  { 0, 254, 480, 1, 0, 254, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 288, 216, 8, 8, 288, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 97, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t3_L_layoutDynamic[] = {
  { 20, 26, 456, 18, 26, 27, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 29, 12, 12, 4, 29, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 48, 55, 44, 16, 89, 55, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 110, 55, 44, 16, 151, 55, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 306, 58, 10, 10, 306, 58, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 176, 59, 120, 8, 176, 59, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_bar
  { 48, 89, 44, 16, 89, 89, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 110, 89, 44, 16, 151, 89, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 306, 92, 10, 10, 306, 92, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 176, 93, 120, 8, 176, 93, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_bar
  { 48, 123, 44, 16, 89, 123, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 110, 123, 44, 16, 151, 123, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 306, 126, 10, 10, 306, 126, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 176, 127, 120, 8, 176, 127, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_bar
  { 48, 157, 44, 16, 89, 157, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 110, 157, 44, 16, 151, 157, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 306, 160, 10, 10, 306, 160, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 176, 161, 120, 8, 176, 161, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_bar
  { 48, 191, 44, 16, 89, 191, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 110, 191, 44, 16, 151, 191, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 306, 194, 10, 10, 306, 194, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 176, 195, 120, 8, 176, 195, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_bar
  { 48, 225, 44, 16, 89, 225, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 110, 225, 44, 16, 151, 225, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 306, 228, 10, 10, 306, 228, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 176, 229, 120, 8, 176, 229, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_bar
  { 330, 58, 96, 26, 331, 58, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 366, 88, 50, 16, 413, 88, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 366, 108, 50, 16, 413, 108, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 354, 130, 12, 12, 354, 130, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 370, 128, 32, 16, 371, 128, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 406, 132, 62, 8, 407, 132, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 366, 148, 40, 16, 367, 148, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 412, 150, 12, 12, 412, 150, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 330, 186, 112, 16, 331, 186, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 330, 206, 118, 8, 331, 206, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 258, 168, 8, 9, 258, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 180, 258, 132, 8, 181, 258, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 270, 172, 8, 9, 270, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 190, 270, 64, 8, 191, 270, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t3_L_provStatic[] = {
  { 102, 61, 150, 26, 102, 61, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 73, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_title
  { 102, 97, 48, 16, 102, 97, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 74, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_ssid
  { 102, 119, 48, 16, 102, 119, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 75, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_pass
  { 102, 141, 48, 16, 102, 141, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 76, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_url
  { 102, 201, 116, 16, 102, 201, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 77, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_note
};

static const TftElem kTftElems_t3_L_provDynamic[] = {
  { 154, 97, 204, 16, 155, 97, 2, 5, TFT_NONE16, TFT_NONE16, 0, 34, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_ssid
  { 154, 119, 204, 16, 155, 119, 2, 5, TFT_NONE16, TFT_NONE16, 0, 30, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_pass
  { 154, 141, 204, 16, 155, 141, 2, 5, TFT_NONE16, TFT_NONE16, 0, 31, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_url
  { 102, 167, 204, 26, 103, 167, 21, 5, TFT_NONE16, TFT_NONE16, 0, 32, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_left
};

static const TftElem kTftElems_t3_L_boot[] = {
  { 177, 47, 126, 26, 240, 60, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 78, TFT_KIND_TEXT, 4, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_product
  { 148, 88, 184, 16, 240, 96, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 79, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_slug
  { 151, 110, 178, 16, 240, 118, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 80, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_title
  { 196, 134, 88, 16, 240, 142, 2, 0, TFT_NONE16, TFT_NONE16, 0, 35, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_version
  { 145, 156, 191, 16, 240, 164, 2, 0, TFT_NONE16, TFT_NONE16, 0, 36, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_chip
  { 145, 178, 190, 16, 240, 186, 2, 0, TFT_NONE16, TFT_NONE16, 0, 37, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_flash
  { 173, 200, 134, 16, 240, 208, 2, 0, TFT_NONE16, TFT_NONE16, 0, 38, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_heap
  { 173, 224, 134, 16, 240, 232, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 81, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_start
  { 200, 264, 81, 16, 240, 272, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 98, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_theme
};

static const TftElem kTftElems_t3_P_layoutStatic[] = {
  { 0, 0, 320, 480, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 320, 480, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 260, 4, 56, 16, 312, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 320, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 4, 50, 30, 16, 4, 50, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 86, 54, 6, 8, 86, 54, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 146, 54, 6, 8, 146, 54, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 0, 90, 320, 1, 0, 90, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 4, 94, 30, 16, 4, 94, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 86, 98, 6, 8, 86, 98, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 146, 98, 6, 8, 146, 98, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 0, 134, 320, 1, 0, 134, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 4, 138, 30, 16, 4, 138, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 86, 142, 6, 8, 86, 142, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 146, 142, 6, 8, 146, 142, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 0, 178, 320, 1, 0, 178, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 4, 182, 30, 16, 4, 182, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 86, 186, 6, 8, 86, 186, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 146, 186, 6, 8, 146, 186, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 0, 222, 320, 1, 0, 222, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 4, 226, 30, 16, 4, 226, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 86, 230, 6, 8, 86, 230, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 146, 230, 6, 8, 146, 230, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 0, 266, 320, 1, 0, 266, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 4, 270, 30, 16, 4, 270, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 86, 274, 6, 8, 86, 274, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 146, 274, 6, 8, 146, 274, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 310, 320, 1, 0, 310, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 0, 314, 320, 1, 0, 314, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_sum
  { 8, 318, 66, 8, 8, 318, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 104, 338, 10, 16, 104, 338, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 8, 362, 30, 8, 8, 362, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 96, 362, 6, 8, 96, 362, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 8, 382, 30, 8, 8, 382, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 96, 382, 6, 8, 96, 382, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 170, 362, 18, 8, 170, 362, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 170, 382, 30, 8, 170, 382, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 420, 320, 1, 0, 420, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 452, 216, 8, 8, 452, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 97, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t3_P_layoutDynamic[] = {
  { 20, 26, 296, 18, 26, 27, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 29, 12, 12, 4, 29, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 40, 50, 44, 16, 81, 50, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 100, 50, 44, 16, 141, 50, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 300, 52, 10, 10, 300, 52, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 4, 70, 200, 8, 4, 70, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_bar
  { 40, 94, 44, 16, 81, 94, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 100, 94, 44, 16, 141, 94, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 300, 96, 10, 10, 300, 96, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 4, 114, 200, 8, 4, 114, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_bar
  { 40, 138, 44, 16, 81, 138, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 100, 138, 44, 16, 141, 138, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 300, 140, 10, 10, 300, 140, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 4, 158, 200, 8, 4, 158, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_bar
  { 40, 182, 44, 16, 81, 182, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 100, 182, 44, 16, 141, 182, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 300, 184, 10, 10, 300, 184, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 4, 202, 200, 8, 4, 202, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_bar
  { 40, 226, 44, 16, 81, 226, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 100, 226, 44, 16, 141, 226, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 300, 228, 10, 10, 300, 228, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 4, 246, 200, 8, 4, 246, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_bar
  { 40, 270, 44, 16, 81, 270, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 100, 270, 44, 16, 141, 270, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 300, 272, 10, 10, 300, 272, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 4, 290, 200, 8, 4, 290, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_bar
  { 8, 328, 96, 26, 9, 328, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 44, 358, 50, 16, 91, 358, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 44, 378, 50, 16, 91, 378, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 194, 360, 12, 12, 194, 360, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 210, 358, 32, 16, 211, 358, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 246, 362, 64, 8, 247, 362, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 206, 378, 40, 16, 207, 378, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 252, 380, 12, 12, 252, 380, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 8, 398, 112, 16, 9, 398, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 402, 118, 8, 129, 402, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 424, 168, 8, 9, 424, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 180, 424, 132, 8, 181, 424, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 436, 172, 8, 9, 436, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 190, 436, 64, 8, 191, 436, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t3_P_provStatic[] = {
  { 22, 61, 150, 26, 22, 61, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 73, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_title
  { 22, 97, 48, 16, 22, 97, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 74, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_ssid
  { 22, 119, 48, 16, 22, 119, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 75, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_pass
  { 22, 141, 48, 16, 22, 141, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 76, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_url
  { 22, 201, 116, 16, 22, 201, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 77, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_note
};

static const TftElem kTftElems_t3_P_provDynamic[] = {
  { 74, 97, 204, 16, 75, 97, 2, 5, TFT_NONE16, TFT_NONE16, 0, 34, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_ssid
  { 74, 119, 204, 16, 75, 119, 2, 5, TFT_NONE16, TFT_NONE16, 0, 30, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_pass
  { 74, 141, 204, 16, 75, 141, 2, 5, TFT_NONE16, TFT_NONE16, 0, 31, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_url
  { 22, 167, 204, 26, 23, 167, 21, 5, TFT_NONE16, TFT_NONE16, 0, 32, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_left
};

static const TftElem kTftElems_t3_P_boot[] = {
  { 97, 147, 126, 26, 160, 160, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 78, TFT_KIND_TEXT, 4, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_product
  { 68, 188, 184, 16, 160, 196, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 79, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_slug
  { 71, 210, 178, 16, 160, 218, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 80, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_title
  { 116, 234, 88, 16, 160, 242, 2, 0, TFT_NONE16, TFT_NONE16, 0, 35, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_version
  { 65, 256, 191, 16, 160, 264, 2, 0, TFT_NONE16, TFT_NONE16, 0, 36, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_chip
  { 65, 278, 190, 16, 160, 286, 2, 0, TFT_NONE16, TFT_NONE16, 0, 37, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_flash
  { 93, 300, 134, 16, 160, 308, 2, 0, TFT_NONE16, TFT_NONE16, 0, 38, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_heap
  { 93, 324, 134, 16, 160, 332, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 81, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_start
  { 120, 364, 81, 16, 160, 372, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 98, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_theme
};

static const TftElem kTftElems_t4_L_layoutStatic[] = {
  { 0, 0, 480, 320, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 480, 320, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 420, 4, 56, 16, 472, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 480, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 8, 48, 66, 8, 8, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 166, 80, 23, 26, 166, 80, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 200, 52, 30, 8, 200, 52, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 90, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 288, 48, 8, 16, 288, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 200, 72, 30, 8, 200, 72, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 99, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 288, 68, 8, 16, 288, 68, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 200, 92, 30, 8, 200, 92, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 320, 52, 18, 8, 320, 52, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 100, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 0, 110, 480, 1, 0, 110, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_grid
  { 160, 114, 1, 144, 160, 114, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_V, 1 },  // grid_v1
  { 320, 114, 1, 144, 320, 114, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_V, 1 },  // grid_v2
  { 0, 186, 480, 1, 0, 186, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h
  { 6, 120, 30, 16, 6, 120, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 90, 126, 6, 8, 90, 126, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 90, 150, 6, 8, 90, 150, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_a
  { 166, 120, 30, 16, 166, 120, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 250, 126, 6, 8, 250, 126, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 250, 150, 6, 8, 250, 150, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_a
  { 326, 120, 30, 16, 326, 120, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 410, 126, 6, 8, 410, 126, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 410, 150, 6, 8, 410, 150, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_a
  { 6, 192, 30, 16, 6, 192, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 90, 198, 6, 8, 90, 198, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 90, 222, 6, 8, 90, 222, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_a
  { 166, 192, 30, 16, 166, 192, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 250, 198, 6, 8, 250, 198, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 250, 222, 6, 8, 250, 222, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_a
  { 326, 192, 30, 16, 326, 192, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 410, 198, 6, 8, 410, 198, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 410, 222, 6, 8, 410, 222, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_a
  { 0, 262, 480, 1, 0, 262, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
};

static const TftElem kTftElems_t4_L_layoutDynamic[] = {
  { 20, 26, 456, 18, 26, 27, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 29, 12, 12, 4, 29, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 8, 58, 154, 48, 9, 58, 12, 0, TFT_NONE16, TFT_NONE16, 0, 10, TFT_NONE16, TFT_KIND_TEXT, 6, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 236, 48, 50, 16, 283, 48, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 236, 68, 50, 16, 283, 68, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 236, 88, 40, 16, 237, 88, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 282, 90, 12, 12, 282, 90, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 344, 50, 12, 12, 344, 50, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 360, 48, 32, 16, 361, 48, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 396, 52, 64, 8, 397, 52, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 320, 68, 112, 16, 321, 68, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 320, 88, 118, 8, 321, 88, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 6, 142, 10, 10, 6, 142, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 44, 122, 44, 16, 85, 122, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 44, 146, 44, 16, 85, 146, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 166, 142, 10, 10, 166, 142, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 204, 122, 44, 16, 245, 122, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 204, 146, 44, 16, 245, 146, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 326, 142, 10, 10, 326, 142, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 364, 122, 44, 16, 405, 122, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 364, 146, 44, 16, 405, 146, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 6, 214, 10, 10, 6, 214, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 44, 194, 44, 16, 85, 194, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 44, 218, 44, 16, 85, 218, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 166, 214, 10, 10, 166, 214, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 204, 194, 44, 16, 245, 194, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 204, 218, 44, 16, 245, 218, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 326, 214, 10, 10, 326, 214, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 364, 194, 44, 16, 405, 194, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 364, 218, 44, 16, 405, 218, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 8, 266, 168, 8, 9, 266, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 180, 266, 132, 8, 181, 266, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 278, 172, 8, 9, 278, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 190, 278, 64, 8, 191, 278, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t4_L_provStatic[] = {
  { 102, 61, 150, 26, 102, 61, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 73, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_title
  { 102, 97, 48, 16, 102, 97, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 74, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_ssid
  { 102, 119, 48, 16, 102, 119, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 75, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_pass
  { 102, 141, 48, 16, 102, 141, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 76, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_url
  { 102, 201, 116, 16, 102, 201, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 77, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_note
};

static const TftElem kTftElems_t4_L_provDynamic[] = {
  { 154, 97, 204, 16, 155, 97, 2, 5, TFT_NONE16, TFT_NONE16, 0, 34, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_ssid
  { 154, 119, 204, 16, 155, 119, 2, 5, TFT_NONE16, TFT_NONE16, 0, 30, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_pass
  { 154, 141, 204, 16, 155, 141, 2, 5, TFT_NONE16, TFT_NONE16, 0, 31, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_url
  { 102, 167, 204, 26, 103, 167, 21, 5, TFT_NONE16, TFT_NONE16, 0, 32, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_left
};

static const TftElem kTftElems_t4_L_boot[] = {
  { 177, 47, 126, 26, 240, 60, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 78, TFT_KIND_TEXT, 4, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_product
  { 148, 88, 184, 16, 240, 96, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 79, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_slug
  { 151, 110, 178, 16, 240, 118, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 80, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_title
  { 196, 134, 88, 16, 240, 142, 2, 0, TFT_NONE16, TFT_NONE16, 0, 35, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_version
  { 145, 156, 191, 16, 240, 164, 2, 0, TFT_NONE16, TFT_NONE16, 0, 36, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_chip
  { 145, 178, 190, 16, 240, 186, 2, 0, TFT_NONE16, TFT_NONE16, 0, 37, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_flash
  { 173, 200, 134, 16, 240, 208, 2, 0, TFT_NONE16, TFT_NONE16, 0, 38, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_heap
  { 173, 224, 134, 16, 240, 232, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 81, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_start
  { 197, 264, 86, 16, 240, 272, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 101, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_theme
};

static const TftElem kTftElems_t4_P_layoutStatic[] = {
  { 0, 0, 320, 480, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 320, 480, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 260, 4, 56, 16, 312, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 320, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 8, 48, 66, 8, 8, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 166, 80, 23, 26, 166, 80, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 200, 52, 30, 8, 200, 52, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 90, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 288, 48, 8, 16, 288, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 200, 72, 30, 8, 200, 72, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 99, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 288, 68, 8, 16, 288, 68, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 200, 92, 30, 8, 200, 92, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 112, 320, 1, 0, 112, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_mid
  { 8, 120, 18, 8, 8, 120, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 100, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 0, 158, 320, 1, 0, 158, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_grid
  { 160, 162, 1, 240, 160, 162, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_V, 1 },  // grid_v
  { 0, 242, 320, 1, 0, 242, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h1
  { 0, 322, 320, 1, 0, 322, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h2
  { 6, 168, 30, 16, 6, 168, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 90, 174, 6, 8, 90, 174, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 90, 198, 6, 8, 90, 198, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_a
  { 166, 168, 30, 16, 166, 168, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 250, 174, 6, 8, 250, 174, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 250, 198, 6, 8, 250, 198, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_a
  { 6, 248, 30, 16, 6, 248, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 90, 254, 6, 8, 90, 254, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 90, 278, 6, 8, 90, 278, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_a
  { 166, 248, 30, 16, 166, 248, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 250, 254, 6, 8, 250, 254, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 250, 278, 6, 8, 250, 278, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_a
  { 6, 328, 30, 16, 6, 328, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 90, 334, 6, 8, 90, 334, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 90, 358, 6, 8, 90, 358, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_a
  { 166, 328, 30, 16, 166, 328, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 250, 334, 6, 8, 250, 334, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 250, 358, 6, 8, 250, 358, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_a
  { 0, 406, 320, 1, 0, 406, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
};

static const TftElem kTftElems_t4_P_layoutDynamic[] = {
  { 20, 26, 296, 18, 26, 27, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 29, 12, 12, 4, 29, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 8, 58, 154, 48, 9, 58, 12, 0, TFT_NONE16, TFT_NONE16, 0, 10, TFT_NONE16, TFT_KIND_TEXT, 6, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 236, 48, 50, 16, 283, 48, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 236, 68, 50, 16, 283, 68, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 236, 88, 40, 16, 237, 88, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 282, 90, 12, 12, 282, 90, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 32, 118, 12, 12, 32, 118, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 48, 116, 32, 16, 49, 116, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 84, 120, 64, 8, 85, 120, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 8, 136, 112, 16, 9, 136, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 140, 118, 8, 129, 140, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 6, 190, 10, 10, 6, 190, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 44, 170, 44, 16, 85, 170, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 44, 194, 44, 16, 85, 194, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 166, 190, 10, 10, 166, 190, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 204, 170, 44, 16, 245, 170, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 204, 194, 44, 16, 245, 194, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 6, 270, 10, 10, 6, 270, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 44, 250, 44, 16, 85, 250, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 44, 274, 44, 16, 85, 274, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 166, 270, 10, 10, 166, 270, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 204, 250, 44, 16, 245, 250, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 204, 274, 44, 16, 245, 274, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 6, 350, 10, 10, 6, 350, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 44, 330, 44, 16, 85, 330, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 44, 354, 44, 16, 85, 354, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 166, 350, 10, 10, 166, 350, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 204, 330, 44, 16, 245, 330, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 204, 354, 44, 16, 245, 354, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 8, 410, 168, 8, 9, 410, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 180, 410, 132, 8, 181, 410, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 422, 172, 8, 9, 422, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 190, 422, 64, 8, 191, 422, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t4_P_provStatic[] = {
  { 22, 61, 150, 26, 22, 61, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 73, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_title
  { 22, 97, 48, 16, 22, 97, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 74, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_ssid
  { 22, 119, 48, 16, 22, 119, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 75, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_pass
  { 22, 141, 48, 16, 22, 141, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 76, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_url
  { 22, 201, 116, 16, 22, 201, 4, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 77, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_note
};

static const TftElem kTftElems_t4_P_provDynamic[] = {
  { 74, 97, 204, 16, 75, 97, 2, 5, TFT_NONE16, TFT_NONE16, 0, 34, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_ssid
  { 74, 119, 204, 16, 75, 119, 2, 5, TFT_NONE16, TFT_NONE16, 0, 30, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_pass
  { 74, 141, 204, 16, 75, 141, 2, 5, TFT_NONE16, TFT_NONE16, 0, 31, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_url
  { 22, 167, 204, 26, 23, 167, 21, 5, TFT_NONE16, TFT_NONE16, 0, 32, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_left
};

static const TftElem kTftElems_t4_P_boot[] = {
  { 97, 147, 126, 26, 160, 160, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 78, TFT_KIND_TEXT, 4, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_product
  { 68, 188, 184, 16, 160, 196, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 79, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_slug
  { 71, 210, 178, 16, 160, 218, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 80, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_title
  { 116, 234, 88, 16, 160, 242, 2, 0, TFT_NONE16, TFT_NONE16, 0, 35, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_version
  { 65, 256, 191, 16, 160, 264, 2, 0, TFT_NONE16, TFT_NONE16, 0, 36, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_chip
  { 65, 278, 190, 16, 160, 286, 2, 0, TFT_NONE16, TFT_NONE16, 0, 37, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_flash
  { 93, 300, 134, 16, 160, 308, 2, 0, TFT_NONE16, TFT_NONE16, 0, 38, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_heap
  { 93, 324, 134, 16, 160, 332, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 81, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_start
  { 117, 364, 86, 16, 160, 372, 3, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 101, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_theme
};

static const TftElem kTftElems_t5_L_layoutStatic[] = {
  { 0, 0, 480, 320, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 480, 320, 0, 0, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 0, 0, 480, 3, 0, 0, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // masthead
  { 8, 6, 130, 16, 8, 6, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 436, 10, 40, 8, 472, 10, 2, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 8, 24, 464, 3, 8, 24, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_HSTRIPE, TFT_LINE_FRAME, 0 },  // hatch
  { 8, 50, 240, 16, 8, 50, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_bar
  { 12, 53, 12, 8, 12, 53, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 83, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ch
  { 68, 53, 42, 8, 68, 53, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 84, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_v
  { 148, 53, 42, 8, 148, 53, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 85, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_i
  { 210, 53, 36, 8, 210, 53, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 102, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_st
  { 8, 71, 30, 16, 8, 71, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 114, 75, 6, 8, 114, 75, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 194, 75, 6, 8, 194, 75, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 8, 92, 240, 1, 8, 92, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 8, 97, 30, 16, 8, 97, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 114, 101, 6, 8, 114, 101, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 194, 101, 6, 8, 194, 101, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 8, 118, 240, 1, 8, 118, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 8, 123, 30, 16, 8, 123, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 114, 127, 6, 8, 114, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 194, 127, 6, 8, 194, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 8, 144, 240, 1, 8, 144, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 8, 149, 30, 16, 8, 149, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 114, 153, 6, 8, 114, 153, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 194, 153, 6, 8, 194, 153, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 8, 170, 240, 1, 8, 170, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 8, 175, 30, 16, 8, 175, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 114, 179, 6, 8, 114, 179, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 194, 179, 6, 8, 194, 179, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 8, 196, 240, 1, 8, 196, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 8, 201, 30, 16, 8, 201, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 114, 205, 6, 8, 114, 205, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 194, 205, 6, 8, 194, 205, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 222, 480, 1, 0, 222, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 250, 50, 222, 172, 250, 50, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // sum_box
  { 258, 56, 66, 8, 258, 56, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 354, 76, 10, 16, 354, 76, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 258, 100, 30, 8, 258, 100, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 346, 100, 6, 8, 346, 100, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 258, 120, 30, 8, 258, 120, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 346, 120, 6, 8, 346, 120, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 258, 140, 18, 8, 258, 140, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 100, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 258, 160, 30, 8, 258, 160, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 226, 480, 1, 0, 226, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_sum
  { 0, 250, 480, 1, 0, 250, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 284, 264, 8, 8, 284, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 103, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t5_L_layoutDynamic[] = {
  { 20, 29, 456, 18, 26, 30, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 32, 12, 12, 4, 32, 28, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 68, 71, 42, 16, 107, 71, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 148, 71, 42, 16, 187, 71, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 240, 75, 8, 8, 240, 75, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 210, 75, 24, 8, 211, 75, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_status
  { 68, 97, 42, 16, 107, 97, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 148, 97, 42, 16, 187, 97, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 240, 101, 8, 8, 240, 101, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 210, 101, 24, 8, 211, 101, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_status
  { 68, 123, 42, 16, 107, 123, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 148, 123, 42, 16, 187, 123, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 240, 127, 8, 8, 240, 127, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 210, 127, 24, 8, 211, 127, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_status
  { 68, 149, 42, 16, 107, 149, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 148, 149, 42, 16, 187, 149, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 240, 153, 8, 8, 240, 153, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 210, 153, 24, 8, 211, 153, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_status
  { 68, 175, 42, 16, 107, 175, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 148, 175, 42, 16, 187, 175, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 240, 179, 8, 8, 240, 179, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 210, 179, 24, 8, 211, 179, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_status
  { 68, 201, 42, 16, 107, 201, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 148, 201, 42, 16, 187, 201, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 240, 205, 8, 8, 240, 205, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 210, 205, 24, 8, 211, 205, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_status
  { 258, 66, 96, 26, 259, 66, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 294, 96, 50, 16, 341, 96, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 294, 116, 50, 16, 341, 116, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 282, 138, 12, 12, 282, 138, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 298, 136, 32, 16, 299, 136, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 334, 140, 64, 8, 335, 140, 2, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 294, 156, 40, 16, 295, 156, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 340, 158, 12, 12, 340, 158, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 8, 230, 112, 16, 9, 230, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 234, 118, 8, 129, 234, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 254, 168, 8, 9, 254, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 180, 254, 132, 8, 181, 254, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 266, 172, 8, 9, 266, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 190, 266, 64, 8, 191, 266, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t5_L_provStatic[] = {
  { 102, 64, 150, 26, 102, 64, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 73, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_title
  { 102, 100, 48, 16, 102, 100, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 74, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_ssid
  { 102, 122, 48, 16, 102, 122, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 75, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_pass
  { 102, 144, 48, 16, 102, 144, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 76, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_url
  { 102, 204, 116, 16, 102, 204, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 77, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_note
};

static const TftElem kTftElems_t5_L_provDynamic[] = {
  { 154, 100, 204, 16, 155, 100, 2, 5, TFT_NONE16, TFT_NONE16, 0, 34, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_ssid
  { 154, 122, 204, 16, 155, 122, 2, 5, TFT_NONE16, TFT_NONE16, 0, 30, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_pass
  { 154, 144, 204, 16, 155, 144, 2, 5, TFT_NONE16, TFT_NONE16, 0, 31, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_url
  { 102, 170, 204, 26, 103, 170, 21, 5, TFT_NONE16, TFT_NONE16, 0, 32, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_left
};

static const TftElem kTftElems_t5_L_boot[] = {
  { 177, 47, 126, 26, 240, 60, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 78, TFT_KIND_TEXT, 4, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_product
  { 148, 88, 184, 16, 240, 96, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 79, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_slug
  { 151, 110, 178, 16, 240, 118, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 80, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_title
  { 196, 134, 88, 16, 240, 142, 2, 0, TFT_NONE16, TFT_NONE16, 0, 35, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_version
  { 145, 156, 191, 16, 240, 164, 2, 0, TFT_NONE16, TFT_NONE16, 0, 36, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_chip
  { 145, 178, 190, 16, 240, 186, 2, 0, TFT_NONE16, TFT_NONE16, 0, 37, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_flash
  { 173, 200, 134, 16, 240, 208, 2, 0, TFT_NONE16, TFT_NONE16, 0, 38, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_heap
  { 173, 224, 134, 16, 240, 232, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 81, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_start
  { 192, 264, 96, 16, 240, 272, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 104, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_theme
};

static const TftElem kTftElems_t5_P_layoutStatic[] = {
  { 0, 0, 320, 480, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 320, 480, 0, 0, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 0, 0, 320, 3, 0, 0, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // masthead
  { 8, 6, 130, 16, 8, 6, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 276, 10, 40, 8, 312, 10, 2, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 8, 24, 304, 3, 8, 24, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_HSTRIPE, TFT_LINE_FRAME, 0 },  // hatch
  { 8, 50, 304, 16, 8, 50, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_bar
  { 12, 53, 12, 8, 12, 53, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 83, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ch
  { 68, 53, 42, 8, 68, 53, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 84, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_v
  { 148, 53, 42, 8, 148, 53, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 85, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_i
  { 210, 53, 36, 8, 210, 53, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 102, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_st
  { 8, 71, 30, 16, 8, 71, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 114, 75, 6, 8, 114, 75, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 194, 75, 6, 8, 194, 75, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 0, 92, 320, 1, 0, 92, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 8, 97, 30, 16, 8, 97, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 114, 101, 6, 8, 114, 101, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 194, 101, 6, 8, 194, 101, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 0, 118, 320, 1, 0, 118, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 8, 123, 30, 16, 8, 123, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 114, 127, 6, 8, 114, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 194, 127, 6, 8, 194, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 0, 144, 320, 1, 0, 144, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 8, 149, 30, 16, 8, 149, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 114, 153, 6, 8, 114, 153, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 194, 153, 6, 8, 194, 153, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 0, 170, 320, 1, 0, 170, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 8, 175, 30, 16, 8, 175, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 114, 179, 6, 8, 114, 179, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 194, 179, 6, 8, 194, 179, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 0, 196, 320, 1, 0, 196, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 8, 201, 30, 16, 8, 201, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 114, 205, 6, 8, 114, 205, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 194, 205, 6, 8, 194, 205, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 222, 320, 1, 0, 222, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 0, 226, 320, 1, 0, 226, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_sum
  { 8, 230, 304, 120, 8, 230, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // sum_box
  { 16, 236, 66, 8, 16, 236, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 112, 256, 10, 16, 112, 256, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 16, 280, 30, 8, 16, 280, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 104, 280, 6, 8, 104, 280, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 16, 300, 30, 8, 16, 300, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 104, 300, 6, 8, 104, 300, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 170, 280, 18, 8, 170, 280, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 170, 300, 30, 8, 170, 300, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 354, 320, 1, 0, 354, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_sens
  { 0, 378, 320, 1, 0, 378, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 410, 264, 8, 8, 410, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 103, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t5_P_layoutDynamic[] = {
  { 20, 29, 296, 18, 26, 30, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 32, 12, 12, 4, 32, 28, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 68, 71, 42, 16, 107, 71, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 148, 71, 42, 16, 187, 71, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 240, 75, 8, 8, 240, 75, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 210, 75, 24, 8, 211, 75, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_status
  { 68, 97, 42, 16, 107, 97, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 148, 97, 42, 16, 187, 97, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 240, 101, 8, 8, 240, 101, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 210, 101, 24, 8, 211, 101, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_status
  { 68, 123, 42, 16, 107, 123, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 148, 123, 42, 16, 187, 123, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 240, 127, 8, 8, 240, 127, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 210, 127, 24, 8, 211, 127, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_status
  { 68, 149, 42, 16, 107, 149, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 148, 149, 42, 16, 187, 149, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 240, 153, 8, 8, 240, 153, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 210, 153, 24, 8, 211, 153, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_status
  { 68, 175, 42, 16, 107, 175, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 148, 175, 42, 16, 187, 175, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 240, 179, 8, 8, 240, 179, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 210, 179, 24, 8, 211, 179, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_status
  { 68, 201, 42, 16, 107, 201, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 148, 201, 42, 16, 187, 201, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 240, 205, 8, 8, 240, 205, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 210, 205, 24, 8, 211, 205, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_status
  { 16, 246, 96, 26, 17, 246, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 52, 276, 50, 16, 99, 276, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 52, 296, 50, 16, 99, 296, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 194, 278, 12, 12, 194, 278, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 210, 276, 32, 16, 211, 276, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 246, 280, 64, 8, 247, 280, 2, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 206, 296, 40, 16, 207, 296, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 252, 298, 12, 12, 252, 298, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 8, 358, 112, 16, 9, 358, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 362, 118, 8, 129, 362, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 382, 168, 8, 9, 382, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 180, 382, 132, 8, 181, 382, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 394, 172, 8, 9, 394, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 190, 394, 64, 8, 191, 394, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t5_P_provStatic[] = {
  { 22, 64, 150, 26, 22, 64, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 73, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_title
  { 22, 100, 48, 16, 22, 100, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 74, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_ssid
  { 22, 122, 48, 16, 22, 122, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 75, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_pass
  { 22, 144, 48, 16, 22, 144, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 76, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_lbl_url
  { 22, 204, 116, 16, 22, 204, 2, 5, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 77, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_note
};

static const TftElem kTftElems_t5_P_provDynamic[] = {
  { 74, 100, 204, 16, 75, 100, 2, 5, TFT_NONE16, TFT_NONE16, 0, 34, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_ssid
  { 74, 122, 204, 16, 75, 122, 2, 5, TFT_NONE16, TFT_NONE16, 0, 30, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_pass
  { 74, 144, 204, 16, 75, 144, 2, 5, TFT_NONE16, TFT_NONE16, 0, 31, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_url
  { 22, 170, 204, 26, 23, 170, 21, 5, TFT_NONE16, TFT_NONE16, 0, 32, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // prov_left
};

static const TftElem kTftElems_t5_P_boot[] = {
  { 97, 147, 126, 26, 160, 160, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 78, TFT_KIND_TEXT, 4, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_product
  { 68, 188, 184, 16, 160, 196, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 79, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_slug
  { 71, 210, 178, 16, 160, 218, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 80, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_title
  { 116, 234, 88, 16, 160, 242, 2, 0, TFT_NONE16, TFT_NONE16, 0, 35, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_version
  { 65, 256, 191, 16, 160, 264, 2, 0, TFT_NONE16, TFT_NONE16, 0, 36, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_chip
  { 65, 278, 190, 16, 160, 286, 2, 0, TFT_NONE16, TFT_NONE16, 0, 37, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_flash
  { 93, 300, 134, 16, 160, 308, 2, 0, TFT_NONE16, TFT_NONE16, 0, 38, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_heap
  { 93, 324, 134, 16, 160, 332, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 81, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_start
  { 112, 364, 96, 16, 160, 372, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 104, TFT_KIND_TEXT, 2, TFT_ALIGN_MC, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // boot_theme
};

static const TftElem kTftElems_t1_L_layoutStatic_zh[] = {
  { 0, 0, 480, 320, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 480, 320, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 420, 4, 56, 16, 472, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 480, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 0, 44, 480, 1, 0, 44, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_strip
  { 8, 46, 34, 16, 8, 46, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 83, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ch
  { 90, 46, 34, 16, 90, 46, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 84, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_v
  { 210, 46, 34, 16, 210, 46, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 85, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_i
  { 330, 47, 34, 16, 330, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 20, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ok
  { 8, 62, 30, 16, 8, 62, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 136, 66, 6, 8, 136, 66, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 256, 66, 6, 8, 256, 66, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 0, 82, 480, 1, 0, 82, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 8, 86, 30, 16, 8, 86, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 136, 90, 6, 8, 136, 90, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 256, 90, 6, 8, 256, 90, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 0, 106, 480, 1, 0, 106, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 8, 110, 30, 16, 8, 110, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 136, 114, 6, 8, 136, 114, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 256, 114, 6, 8, 256, 114, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 0, 130, 480, 1, 0, 130, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 8, 134, 30, 16, 8, 134, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 136, 138, 6, 8, 136, 138, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 256, 138, 6, 8, 256, 138, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 0, 154, 480, 1, 0, 154, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 8, 158, 30, 16, 8, 158, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 136, 162, 6, 8, 136, 162, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 256, 162, 6, 8, 256, 162, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 0, 178, 480, 1, 0, 178, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 8, 182, 30, 16, 8, 182, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 136, 186, 6, 8, 136, 186, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 256, 186, 6, 8, 256, 186, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 202, 480, 1, 0, 202, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 0, 224, 480, 1, 0, 224, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_band
  { 8, 228, 66, 8, 8, 228, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 104, 250, 10, 16, 104, 250, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 118, 226, 66, 16, 118, 226, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 90, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 238, 230, 6, 8, 238, 230, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 150, 250, 34, 16, 150, 250, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 238, 250, 6, 8, 238, 250, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 290, 226, 34, 16, 290, 226, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 300, 250, 34, 16, 300, 250, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 268, 480, 1, 0, 268, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 303, 169, 16, 8, 303, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 92, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t1_L_layoutDynamic_zh[] = {
  { 20, 25, 456, 18, 26, 26, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 28, 12, 12, 4, 28, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 90, 62, 42, 16, 129, 62, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 210, 62, 42, 16, 249, 62, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 330, 65, 10, 10, 330, 65, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 90, 86, 42, 16, 129, 86, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 210, 86, 42, 16, 249, 86, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 330, 89, 10, 10, 330, 89, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 90, 110, 42, 16, 129, 110, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 210, 110, 42, 16, 249, 110, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 330, 113, 10, 10, 330, 113, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 90, 134, 42, 16, 129, 134, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 210, 134, 42, 16, 249, 134, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 330, 137, 10, 10, 330, 137, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 90, 158, 42, 16, 129, 158, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 210, 158, 42, 16, 249, 158, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 330, 161, 10, 10, 330, 161, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 90, 182, 42, 16, 129, 182, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 210, 182, 42, 16, 249, 182, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 330, 185, 10, 10, 330, 185, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 8, 238, 96, 26, 9, 238, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 186, 226, 50, 16, 233, 226, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 186, 246, 50, 16, 233, 246, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 324, 228, 12, 12, 324, 228, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 340, 226, 32, 16, 341, 226, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 377, 226, 34, 16, 377, 226, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 336, 246, 40, 16, 337, 246, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 382, 248, 12, 12, 382, 248, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 8, 206, 112, 16, 9, 206, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 210, 118, 8, 129, 210, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 269, 226, 16, 8, 269, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 240, 269, 132, 8, 240, 269, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 285, 148, 16, 8, 285, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 162, 285, 86, 16, 162, 285, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t1_P_layoutStatic_zh[] = {
  { 0, 0, 320, 480, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 320, 480, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 260, 4, 56, 16, 312, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 320, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 0, 44, 320, 1, 0, 44, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_strip
  { 8, 47, 34, 16, 8, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 83, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ch
  { 68, 47, 34, 16, 68, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 84, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_v
  { 148, 47, 34, 16, 148, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 85, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_i
  { 210, 47, 34, 16, 210, 47, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 20, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ok
  { 8, 70, 30, 16, 8, 70, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 114, 74, 6, 8, 114, 74, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 194, 74, 6, 8, 194, 74, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 0, 98, 320, 1, 0, 98, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 8, 110, 30, 16, 8, 110, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 114, 114, 6, 8, 114, 114, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 194, 114, 6, 8, 194, 114, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 0, 138, 320, 1, 0, 138, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 8, 150, 30, 16, 8, 150, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 114, 154, 6, 8, 114, 154, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 194, 154, 6, 8, 194, 154, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 0, 178, 320, 1, 0, 178, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 8, 190, 30, 16, 8, 190, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 114, 194, 6, 8, 114, 194, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 194, 194, 6, 8, 194, 194, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 0, 218, 320, 1, 0, 218, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 8, 230, 30, 16, 8, 230, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 114, 234, 6, 8, 114, 234, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 194, 234, 6, 8, 194, 234, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 0, 258, 320, 1, 0, 258, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 8, 270, 30, 16, 8, 270, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 114, 274, 6, 8, 114, 274, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 194, 274, 6, 8, 194, 274, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 298, 320, 1, 0, 298, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 0, 320, 320, 1, 0, 320, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_band
  { 8, 324, 66, 8, 8, 324, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 104, 346, 10, 16, 104, 346, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 8, 366, 34, 16, 8, 366, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 96, 366, 6, 8, 96, 366, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 8, 386, 34, 16, 8, 386, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 96, 386, 6, 8, 96, 386, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 140, 322, 34, 16, 140, 322, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 150, 366, 34, 16, 150, 366, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 410, 320, 1, 0, 410, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 448, 169, 16, 8, 448, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 92, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t1_P_layoutDynamic_zh[] = {
  { 20, 25, 296, 18, 26, 26, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 28, 12, 12, 4, 28, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 68, 70, 42, 16, 107, 70, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 148, 70, 42, 16, 187, 70, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 210, 73, 10, 10, 210, 73, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 68, 110, 42, 16, 107, 110, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 148, 110, 42, 16, 187, 110, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 210, 113, 10, 10, 210, 113, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 68, 150, 42, 16, 107, 150, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 148, 150, 42, 16, 187, 150, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 210, 153, 10, 10, 210, 153, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 68, 190, 42, 16, 107, 190, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 148, 190, 42, 16, 187, 190, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 210, 193, 10, 10, 210, 193, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 68, 230, 42, 16, 107, 230, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 148, 230, 42, 16, 187, 230, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 210, 233, 10, 10, 210, 233, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 68, 270, 42, 16, 107, 270, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 148, 270, 42, 16, 187, 270, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 210, 273, 10, 10, 210, 273, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 8, 334, 96, 26, 9, 334, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 44, 362, 50, 16, 91, 362, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 44, 382, 50, 16, 91, 382, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 174, 324, 12, 12, 174, 324, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 190, 322, 32, 16, 191, 322, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 227, 322, 34, 16, 227, 322, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 186, 362, 40, 16, 187, 362, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 230, 364, 12, 12, 230, 364, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 8, 302, 112, 16, 9, 302, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 306, 118, 8, 129, 306, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 2, 414, 226, 16, 2, 414, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 2, 430, 132, 8, 2, 430, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 138, 430, 148, 16, 138, 430, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 232, 414, 86, 16, 232, 414, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t2_L_layoutStatic_zh[] = {
  { 0, 0, 480, 320, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 480, 320, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 2 },  // page_frame
  { 8, 24, 130, 16, 8, 24, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 420, 24, 56, 16, 472, 24, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 240, 44, 1, 180, 240, 44, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_V, 1 },  // grid_v
  { 0, 104, 480, 1, 0, 104, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h1
  { 0, 164, 480, 1, 0, 164, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h2
  { 8, 48, 30, 16, 8, 48, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 112, 56, 8, 16, 112, 56, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_a
  { 174, 52, 8, 16, 174, 52, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 248, 48, 30, 16, 248, 48, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 352, 56, 8, 16, 352, 56, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_a
  { 414, 52, 8, 16, 414, 52, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 8, 108, 30, 16, 8, 108, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 112, 116, 8, 16, 112, 116, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_a
  { 174, 112, 8, 16, 174, 112, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 248, 108, 30, 16, 248, 108, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 352, 116, 8, 16, 352, 116, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_a
  { 414, 112, 8, 16, 414, 112, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 8, 168, 30, 16, 8, 168, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 112, 176, 8, 16, 112, 176, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_a
  { 174, 172, 8, 16, 174, 172, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 248, 168, 30, 16, 248, 168, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 352, 176, 8, 16, 352, 176, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_a
  { 414, 172, 8, 16, 414, 172, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 8, 250, 66, 8, 8, 250, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 104, 270, 10, 16, 104, 270, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 138, 248, 66, 16, 138, 248, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 90, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 258, 248, 8, 16, 258, 248, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 138, 268, 66, 16, 138, 268, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 94, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 258, 268, 8, 16, 258, 268, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 300, 252, 34, 16, 300, 252, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 290, 268, 34, 16, 290, 268, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 0, 285, 480, 1, 0, 285, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
};

static const TftElem kTftElems_t2_L_layoutDynamic_zh[] = {
  { 20, 2, 456, 18, 26, 3, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 5, 12, 12, 4, 5, 26, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 8, 70, 10, 10, 8, 70, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 44, 46, 66, 26, 107, 46, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 128, 52, 44, 16, 169, 52, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 248, 70, 10, 10, 248, 70, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 284, 46, 66, 26, 347, 46, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 368, 52, 44, 16, 409, 52, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 8, 130, 10, 10, 8, 130, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 44, 106, 66, 26, 107, 106, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 128, 112, 44, 16, 169, 112, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 248, 130, 10, 10, 248, 130, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 284, 106, 66, 26, 347, 106, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 368, 112, 44, 16, 409, 112, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 8, 190, 10, 10, 8, 190, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 44, 166, 66, 26, 107, 166, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 128, 172, 44, 16, 169, 172, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 248, 190, 10, 10, 248, 190, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 284, 166, 66, 26, 347, 166, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 368, 172, 44, 16, 409, 172, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 8, 228, 112, 16, 9, 228, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 232, 118, 8, 129, 232, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 260, 96, 26, 9, 260, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 206, 248, 50, 16, 253, 248, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 206, 268, 50, 16, 253, 268, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 336, 248, 40, 16, 337, 248, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 382, 250, 12, 12, 382, 250, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 324, 270, 12, 12, 324, 270, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 340, 268, 32, 16, 341, 268, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 377, 268, 34, 16, 377, 268, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 8, 286, 226, 16, 8, 286, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 240, 286, 132, 8, 240, 286, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 302, 148, 16, 8, 302, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 162, 302, 86, 16, 162, 302, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t2_P_layoutStatic_zh[] = {
  { 0, 0, 320, 480, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 320, 480, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 2 },  // page_frame
  { 8, 24, 130, 16, 8, 24, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 260, 24, 56, 16, 312, 24, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 160, 44, 1, 288, 160, 44, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_V, 1 },  // grid_v
  { 0, 140, 320, 1, 0, 140, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h1
  { 0, 236, 320, 1, 0, 236, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h2
  { 6, 50, 30, 16, 6, 50, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 74, 98, 8, 16, 74, 98, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_a
  { 136, 54, 8, 16, 136, 54, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 166, 50, 30, 16, 166, 50, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 234, 98, 8, 16, 234, 98, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_a
  { 296, 54, 8, 16, 296, 54, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 6, 146, 30, 16, 6, 146, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 74, 194, 8, 16, 74, 194, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_a
  { 136, 150, 8, 16, 136, 150, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 166, 146, 30, 16, 166, 146, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 234, 194, 8, 16, 234, 194, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_a
  { 296, 150, 8, 16, 296, 150, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 6, 242, 30, 16, 6, 242, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 74, 290, 8, 16, 74, 290, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_a
  { 136, 246, 8, 16, 136, 246, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 166, 242, 30, 16, 166, 242, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 234, 290, 8, 16, 234, 290, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_a
  { 296, 246, 8, 16, 296, 246, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 8, 358, 66, 8, 8, 358, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 104, 378, 10, 16, 104, 378, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 8, 402, 34, 16, 8, 402, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 96, 398, 8, 16, 96, 398, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 8, 422, 34, 16, 8, 422, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 96, 418, 8, 16, 96, 418, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 170, 402, 34, 16, 170, 402, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 160, 418, 34, 16, 160, 418, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 0, 440, 320, 1, 0, 440, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
};

static const TftElem kTftElems_t2_P_layoutDynamic_zh[] = {
  { 20, 2, 296, 18, 26, 3, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 5, 12, 12, 4, 5, 26, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 6, 72, 10, 10, 6, 72, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 6, 88, 66, 26, 69, 88, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 90, 54, 44, 16, 131, 54, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 166, 72, 10, 10, 166, 72, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 166, 88, 66, 26, 229, 88, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 250, 54, 44, 16, 291, 54, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 6, 168, 10, 10, 6, 168, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 6, 184, 66, 26, 69, 184, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 90, 150, 44, 16, 131, 150, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 166, 168, 10, 10, 166, 168, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 166, 184, 66, 26, 229, 184, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 250, 150, 44, 16, 291, 150, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 6, 264, 10, 10, 6, 264, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 6, 280, 66, 26, 69, 280, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 90, 246, 44, 16, 131, 246, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 166, 264, 10, 10, 166, 264, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 166, 280, 66, 26, 229, 280, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 250, 246, 44, 16, 291, 246, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 8, 336, 112, 16, 9, 336, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 340, 118, 8, 129, 340, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 368, 96, 26, 9, 368, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 44, 398, 50, 16, 91, 398, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 44, 418, 50, 16, 91, 418, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 206, 398, 40, 16, 207, 398, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 252, 400, 12, 12, 252, 400, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 194, 420, 12, 12, 194, 420, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 210, 418, 32, 16, 211, 418, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 247, 418, 34, 16, 247, 418, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 2, 444, 226, 16, 2, 444, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 2, 460, 132, 8, 2, 460, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 138, 460, 148, 16, 138, 460, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 232, 444, 86, 16, 232, 444, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t3_L_layoutStatic_zh[] = {
  { 0, 0, 480, 320, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 480, 320, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 420, 4, 56, 16, 472, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 480, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 8, 55, 30, 16, 8, 55, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 94, 59, 6, 8, 94, 59, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 156, 59, 6, 8, 156, 59, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 8, 80, 312, 1, 8, 80, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 8, 89, 30, 16, 8, 89, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 94, 93, 6, 8, 94, 93, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 156, 93, 6, 8, 156, 93, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 8, 114, 312, 1, 8, 114, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 8, 123, 30, 16, 8, 123, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 94, 127, 6, 8, 94, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 156, 127, 6, 8, 156, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 8, 148, 312, 1, 8, 148, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 8, 157, 30, 16, 8, 157, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 94, 161, 6, 8, 94, 161, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 156, 161, 6, 8, 156, 161, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 8, 182, 312, 1, 8, 182, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 8, 191, 30, 16, 8, 191, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 94, 195, 6, 8, 94, 195, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 156, 195, 6, 8, 156, 195, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 8, 216, 312, 1, 8, 216, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 8, 225, 30, 16, 8, 225, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 94, 229, 6, 8, 94, 229, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 156, 229, 6, 8, 156, 229, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 250, 480, 1, 0, 250, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 330, 48, 66, 8, 330, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 426, 68, 10, 16, 426, 68, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 330, 92, 34, 16, 330, 92, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 418, 92, 6, 8, 418, 92, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 330, 112, 34, 16, 330, 112, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 418, 112, 6, 8, 418, 112, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 320, 128, 34, 16, 320, 128, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 330, 152, 34, 16, 330, 152, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 330, 176, 42, 8, 330, 176, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 96, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors_label
  { 0, 254, 480, 1, 0, 254, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 292, 254, 16, 8, 292, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 97, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t3_L_layoutDynamic_zh[] = {
  { 20, 26, 456, 18, 26, 27, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 29, 12, 12, 4, 29, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 48, 55, 44, 16, 89, 55, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 110, 55, 44, 16, 151, 55, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 306, 58, 10, 10, 306, 58, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 176, 59, 120, 8, 176, 59, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_bar
  { 48, 89, 44, 16, 89, 89, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 110, 89, 44, 16, 151, 89, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 306, 92, 10, 10, 306, 92, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 176, 93, 120, 8, 176, 93, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_bar
  { 48, 123, 44, 16, 89, 123, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 110, 123, 44, 16, 151, 123, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 306, 126, 10, 10, 306, 126, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 176, 127, 120, 8, 176, 127, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_bar
  { 48, 157, 44, 16, 89, 157, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 110, 157, 44, 16, 151, 157, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 306, 160, 10, 10, 306, 160, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 176, 161, 120, 8, 176, 161, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_bar
  { 48, 191, 44, 16, 89, 191, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 110, 191, 44, 16, 151, 191, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 306, 194, 10, 10, 306, 194, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 176, 195, 120, 8, 176, 195, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_bar
  { 48, 225, 44, 16, 89, 225, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 110, 225, 44, 16, 151, 225, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 306, 228, 10, 10, 306, 228, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 176, 229, 120, 8, 176, 229, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_bar
  { 330, 58, 96, 26, 331, 58, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 366, 88, 50, 16, 413, 88, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 366, 108, 50, 16, 413, 108, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 354, 130, 12, 12, 354, 130, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 370, 128, 32, 16, 371, 128, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 407, 128, 34, 16, 407, 128, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 366, 148, 40, 16, 367, 148, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 412, 150, 12, 12, 412, 150, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 330, 186, 112, 16, 331, 186, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 330, 206, 118, 8, 331, 206, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 258, 226, 16, 8, 258, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 240, 258, 132, 8, 240, 258, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 274, 148, 16, 8, 274, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 162, 274, 86, 16, 162, 274, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t3_P_layoutStatic_zh[] = {
  { 0, 0, 320, 480, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 320, 480, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 260, 4, 56, 16, 312, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 320, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 4, 50, 30, 16, 4, 50, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 86, 54, 6, 8, 86, 54, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 146, 54, 6, 8, 146, 54, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 0, 90, 320, 1, 0, 90, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 4, 94, 30, 16, 4, 94, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 86, 98, 6, 8, 86, 98, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 146, 98, 6, 8, 146, 98, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 0, 134, 320, 1, 0, 134, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 4, 138, 30, 16, 4, 138, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 86, 142, 6, 8, 86, 142, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 146, 142, 6, 8, 146, 142, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 0, 178, 320, 1, 0, 178, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 4, 182, 30, 16, 4, 182, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 86, 186, 6, 8, 86, 186, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 146, 186, 6, 8, 146, 186, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 0, 222, 320, 1, 0, 222, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 4, 226, 30, 16, 4, 226, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 86, 230, 6, 8, 86, 230, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 146, 230, 6, 8, 146, 230, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 0, 266, 320, 1, 0, 266, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 4, 270, 30, 16, 4, 270, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 86, 274, 6, 8, 86, 274, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 146, 274, 6, 8, 146, 274, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 310, 320, 1, 0, 310, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 0, 314, 320, 1, 0, 314, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_sum
  { 8, 318, 66, 8, 8, 318, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 104, 338, 10, 16, 104, 338, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 8, 362, 34, 16, 8, 362, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 96, 362, 6, 8, 96, 362, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 8, 382, 34, 16, 8, 382, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 96, 382, 6, 8, 96, 382, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 160, 358, 34, 16, 160, 358, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 170, 382, 34, 16, 170, 382, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 420, 320, 1, 0, 420, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 458, 254, 16, 8, 458, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 97, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t3_P_layoutDynamic_zh[] = {
  { 20, 26, 296, 18, 26, 27, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 29, 12, 12, 4, 29, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 40, 50, 44, 16, 81, 50, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 100, 50, 44, 16, 141, 50, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 300, 52, 10, 10, 300, 52, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 4, 70, 200, 8, 4, 70, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_bar
  { 40, 94, 44, 16, 81, 94, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 100, 94, 44, 16, 141, 94, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 300, 96, 10, 10, 300, 96, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 4, 114, 200, 8, 4, 114, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_bar
  { 40, 138, 44, 16, 81, 138, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 100, 138, 44, 16, 141, 138, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 300, 140, 10, 10, 300, 140, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 4, 158, 200, 8, 4, 158, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_bar
  { 40, 182, 44, 16, 81, 182, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 100, 182, 44, 16, 141, 182, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 300, 184, 10, 10, 300, 184, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 4, 202, 200, 8, 4, 202, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_bar
  { 40, 226, 44, 16, 81, 226, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 100, 226, 44, 16, 141, 226, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 300, 228, 10, 10, 300, 228, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 4, 246, 200, 8, 4, 246, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_bar
  { 40, 270, 44, 16, 81, 270, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 100, 270, 44, 16, 141, 270, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 300, 272, 10, 10, 300, 272, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 4, 290, 200, 8, 4, 290, 27, 5, TFT_NONE16, 10, 750, 7, TFT_NONE16, TFT_KIND_BAR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_bar
  { 8, 328, 96, 26, 9, 328, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 44, 358, 50, 16, 91, 358, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 44, 378, 50, 16, 91, 378, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 194, 360, 12, 12, 194, 360, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 210, 358, 32, 16, 211, 358, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 247, 358, 34, 16, 247, 358, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 206, 378, 40, 16, 207, 378, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 252, 380, 12, 12, 252, 380, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 8, 398, 112, 16, 9, 398, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 402, 118, 8, 129, 402, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 2, 424, 226, 16, 2, 424, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 2, 440, 132, 8, 2, 440, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 138, 440, 148, 16, 138, 440, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 232, 424, 86, 16, 232, 424, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t4_L_layoutStatic_zh[] = {
  { 0, 0, 480, 320, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 480, 320, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 420, 4, 56, 16, 472, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 480, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 8, 48, 66, 8, 8, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 166, 80, 23, 26, 166, 80, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 168, 48, 66, 16, 168, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 90, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 288, 48, 8, 16, 288, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 200, 72, 30, 8, 200, 72, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 99, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 288, 68, 8, 16, 288, 68, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 200, 92, 34, 16, 200, 92, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 320, 52, 18, 8, 320, 52, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 100, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 0, 110, 480, 1, 0, 110, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_grid
  { 160, 114, 1, 144, 160, 114, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_V, 1 },  // grid_v1
  { 320, 114, 1, 144, 320, 114, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_V, 1 },  // grid_v2
  { 0, 186, 480, 1, 0, 186, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h
  { 6, 120, 30, 16, 6, 120, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 90, 126, 6, 8, 90, 126, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 90, 150, 6, 8, 90, 150, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_a
  { 166, 120, 30, 16, 166, 120, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 250, 126, 6, 8, 250, 126, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 250, 150, 6, 8, 250, 150, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_a
  { 326, 120, 30, 16, 326, 120, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 410, 126, 6, 8, 410, 126, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 410, 150, 6, 8, 410, 150, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_a
  { 6, 192, 30, 16, 6, 192, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 90, 198, 6, 8, 90, 198, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 90, 222, 6, 8, 90, 222, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_a
  { 166, 192, 30, 16, 166, 192, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 250, 198, 6, 8, 250, 198, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 250, 222, 6, 8, 250, 222, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_a
  { 326, 192, 30, 16, 326, 192, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 410, 198, 6, 8, 410, 198, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 410, 222, 6, 8, 410, 222, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_a
  { 0, 262, 480, 1, 0, 262, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
};

static const TftElem kTftElems_t4_L_layoutDynamic_zh[] = {
  { 20, 26, 456, 18, 26, 27, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 29, 12, 12, 4, 29, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 8, 58, 154, 48, 9, 58, 12, 0, TFT_NONE16, TFT_NONE16, 0, 10, TFT_NONE16, TFT_KIND_TEXT, 6, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 236, 48, 50, 16, 283, 48, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 236, 68, 50, 16, 283, 68, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 236, 88, 40, 16, 237, 88, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 282, 90, 12, 12, 282, 90, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 344, 50, 12, 12, 344, 50, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 360, 48, 32, 16, 361, 48, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 397, 48, 34, 16, 397, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 320, 68, 112, 16, 321, 68, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 320, 88, 118, 8, 321, 88, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 6, 142, 10, 10, 6, 142, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 44, 122, 44, 16, 85, 122, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 44, 146, 44, 16, 85, 146, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 166, 142, 10, 10, 166, 142, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 204, 122, 44, 16, 245, 122, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 204, 146, 44, 16, 245, 146, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 326, 142, 10, 10, 326, 142, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 364, 122, 44, 16, 405, 122, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 364, 146, 44, 16, 405, 146, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 6, 214, 10, 10, 6, 214, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 44, 194, 44, 16, 85, 194, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 44, 218, 44, 16, 85, 218, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 166, 214, 10, 10, 166, 214, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 204, 194, 44, 16, 245, 194, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 204, 218, 44, 16, 245, 218, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 326, 214, 10, 10, 326, 214, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 364, 194, 44, 16, 405, 194, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 364, 218, 44, 16, 405, 218, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 8, 266, 226, 16, 8, 266, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 240, 266, 132, 8, 240, 266, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 282, 148, 16, 8, 282, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 162, 282, 86, 16, 162, 282, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t4_P_layoutStatic_zh[] = {
  { 0, 0, 320, 480, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 320, 480, 0, 0, 22, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 8, 4, 130, 16, 8, 4, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 260, 4, 56, 16, 312, 4, 4, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 0, 24, 320, 1, 0, 24, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_title
  { 8, 48, 66, 8, 8, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 166, 80, 23, 26, 166, 80, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 168, 48, 66, 16, 168, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 90, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 288, 48, 8, 16, 288, 48, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 200, 72, 30, 8, 200, 72, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 99, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 288, 68, 8, 16, 288, 68, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 200, 92, 34, 16, 200, 92, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 112, 320, 1, 0, 112, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_mid
  { 8, 120, 18, 8, 8, 120, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 100, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 0, 158, 320, 1, 0, 158, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_grid
  { 160, 162, 1, 240, 160, 162, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_V, 1 },  // grid_v
  { 0, 242, 320, 1, 0, 242, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h1
  { 0, 322, 320, 1, 0, 322, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // grid_h2
  { 6, 168, 30, 16, 6, 168, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 90, 174, 6, 8, 90, 174, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 90, 198, 6, 8, 90, 198, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_a
  { 166, 168, 30, 16, 166, 168, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 250, 174, 6, 8, 250, 174, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 250, 198, 6, 8, 250, 198, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_a
  { 6, 248, 30, 16, 6, 248, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 90, 254, 6, 8, 90, 254, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 90, 278, 6, 8, 90, 278, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_a
  { 166, 248, 30, 16, 166, 248, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 250, 254, 6, 8, 250, 254, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 250, 278, 6, 8, 250, 278, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_a
  { 6, 328, 30, 16, 6, 328, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 90, 334, 6, 8, 90, 334, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 90, 358, 6, 8, 90, 358, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_a
  { 166, 328, 30, 16, 166, 328, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 250, 334, 6, 8, 250, 334, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 250, 358, 6, 8, 250, 358, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_a
  { 0, 406, 320, 1, 0, 406, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
};

static const TftElem kTftElems_t4_P_layoutDynamic_zh[] = {
  { 20, 26, 296, 18, 26, 27, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 29, 12, 12, 4, 29, 24, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 8, 58, 154, 48, 9, 58, 12, 0, TFT_NONE16, TFT_NONE16, 0, 10, TFT_NONE16, TFT_KIND_TEXT, 6, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 236, 48, 50, 16, 283, 48, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 236, 68, 50, 16, 283, 68, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 236, 88, 40, 16, 237, 88, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 282, 90, 12, 12, 282, 90, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 32, 118, 12, 12, 32, 118, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 48, 116, 32, 16, 49, 116, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 85, 116, 34, 16, 85, 116, 4, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 8, 136, 112, 16, 9, 136, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 140, 118, 8, 129, 140, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 6, 190, 10, 10, 6, 190, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 44, 170, 44, 16, 85, 170, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 44, 194, 44, 16, 85, 194, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 166, 190, 10, 10, 166, 190, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 204, 170, 44, 16, 245, 170, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 204, 194, 44, 16, 245, 194, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 6, 270, 10, 10, 6, 270, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 44, 250, 44, 16, 85, 250, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 44, 274, 44, 16, 85, 274, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 166, 270, 10, 10, 166, 270, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 204, 250, 44, 16, 245, 250, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 204, 274, 44, 16, 245, 274, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 6, 350, 10, 10, 6, 350, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 44, 330, 44, 16, 85, 330, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 44, 354, 44, 16, 85, 354, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 166, 350, 10, 10, 166, 350, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 204, 330, 44, 16, 245, 330, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 204, 354, 44, 16, 245, 354, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 2, 410, 226, 16, 2, 410, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 2, 426, 132, 8, 2, 426, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 138, 426, 148, 16, 138, 426, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 232, 410, 86, 16, 232, 410, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t5_L_layoutStatic_zh[] = {
  { 0, 0, 480, 320, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 480, 320, 0, 0, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 0, 0, 480, 3, 0, 0, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // masthead
  { 8, 6, 130, 16, 8, 6, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 436, 10, 40, 8, 472, 10, 2, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 8, 24, 464, 3, 8, 24, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_HSTRIPE, TFT_LINE_FRAME, 0 },  // hatch
  { 8, 50, 240, 16, 8, 50, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_bar
  { 12, 50, 34, 16, 12, 50, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 83, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ch
  { 68, 50, 34, 16, 68, 50, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 84, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_v
  { 148, 50, 34, 16, 148, 50, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 85, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_i
  { 210, 50, 34, 16, 210, 50, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 102, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_st
  { 8, 71, 30, 16, 8, 71, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 114, 75, 6, 8, 114, 75, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 194, 75, 6, 8, 194, 75, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 8, 92, 240, 1, 8, 92, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 8, 97, 30, 16, 8, 97, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 114, 101, 6, 8, 114, 101, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 194, 101, 6, 8, 194, 101, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 8, 118, 240, 1, 8, 118, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 8, 123, 30, 16, 8, 123, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 114, 127, 6, 8, 114, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 194, 127, 6, 8, 194, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 8, 144, 240, 1, 8, 144, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 8, 149, 30, 16, 8, 149, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 114, 153, 6, 8, 114, 153, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 194, 153, 6, 8, 194, 153, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 8, 170, 240, 1, 8, 170, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 8, 175, 30, 16, 8, 175, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 114, 179, 6, 8, 114, 179, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 194, 179, 6, 8, 194, 179, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 8, 196, 240, 1, 8, 196, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 8, 201, 30, 16, 8, 201, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 114, 205, 6, 8, 114, 205, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 194, 205, 6, 8, 194, 205, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 222, 480, 1, 0, 222, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 250, 50, 222, 172, 250, 50, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // sum_box
  { 258, 56, 66, 8, 258, 56, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 354, 76, 10, 16, 354, 76, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 258, 100, 34, 16, 258, 100, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 346, 100, 6, 8, 346, 100, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 258, 120, 34, 16, 258, 120, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 346, 120, 6, 8, 346, 120, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 258, 140, 18, 8, 258, 140, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 100, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 258, 160, 34, 16, 258, 160, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 226, 480, 1, 0, 226, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_sum
  { 0, 250, 480, 1, 0, 250, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 288, 221, 16, 8, 288, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 103, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t5_L_layoutDynamic_zh[] = {
  { 20, 29, 456, 18, 26, 30, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 32, 12, 12, 4, 32, 28, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 68, 71, 42, 16, 107, 71, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 148, 71, 42, 16, 187, 71, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 240, 75, 8, 8, 240, 75, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 210, 75, 24, 8, 211, 75, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_status
  { 68, 97, 42, 16, 107, 97, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 148, 97, 42, 16, 187, 97, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 240, 101, 8, 8, 240, 101, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 210, 101, 24, 8, 211, 101, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_status
  { 68, 123, 42, 16, 107, 123, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 148, 123, 42, 16, 187, 123, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 240, 127, 8, 8, 240, 127, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 210, 127, 24, 8, 211, 127, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_status
  { 68, 149, 42, 16, 107, 149, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 148, 149, 42, 16, 187, 149, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 240, 153, 8, 8, 240, 153, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 210, 153, 24, 8, 211, 153, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_status
  { 68, 175, 42, 16, 107, 175, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 148, 175, 42, 16, 187, 175, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 240, 179, 8, 8, 240, 179, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 210, 179, 24, 8, 211, 179, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_status
  { 68, 201, 42, 16, 107, 201, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 148, 201, 42, 16, 187, 201, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 240, 205, 8, 8, 240, 205, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 210, 205, 24, 8, 211, 205, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_status
  { 258, 66, 96, 26, 259, 66, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 294, 96, 50, 16, 341, 96, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 294, 116, 50, 16, 341, 116, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 282, 138, 12, 12, 282, 138, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 298, 136, 32, 16, 299, 136, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 335, 136, 34, 16, 335, 136, 2, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 294, 156, 40, 16, 295, 156, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 340, 158, 12, 12, 340, 158, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 8, 230, 112, 16, 9, 230, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 234, 118, 8, 129, 234, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 8, 254, 226, 16, 8, 254, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 240, 254, 132, 8, 240, 254, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 8, 270, 148, 16, 8, 270, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 162, 270, 86, 16, 162, 270, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

static const TftElem kTftElems_t5_P_layoutStatic_zh[] = {
  { 0, 0, 320, 480, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // bg
  { 0, 0, 320, 480, 0, 0, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // page_frame
  { 0, 0, 320, 3, 0, 0, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // masthead
  { 8, 6, 130, 16, 8, 6, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 60, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // title
  { 276, 10, 40, 8, 312, 10, 2, 0, TFT_NONE16, TFT_NONE16, 0, 0, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // version
  { 8, 24, 304, 3, 8, 24, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_HSTRIPE, TFT_LINE_FRAME, 0 },  // hatch
  { 8, 50, 304, 16, 8, 50, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_RECT, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_bar
  { 12, 50, 34, 16, 12, 50, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 83, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_ch
  { 68, 50, 34, 16, 68, 50, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 84, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_v
  { 148, 50, 34, 16, 148, 50, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 85, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_i
  { 210, 50, 34, 16, 210, 50, 0, 2, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 102, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // th_st
  { 8, 71, 30, 16, 8, 71, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 61, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_label
  { 114, 75, 6, 8, 114, 75, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_v
  { 194, 75, 6, 8, 194, 75, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_unit_i
  { 0, 92, 320, 1, 0, 92, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule1
  { 8, 97, 30, 16, 8, 97, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 62, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_label
  { 114, 101, 6, 8, 114, 101, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_v
  { 194, 101, 6, 8, 194, 101, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_unit_i
  { 0, 118, 320, 1, 0, 118, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule2
  { 8, 123, 30, 16, 8, 123, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 63, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_label
  { 114, 127, 6, 8, 114, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_v
  { 194, 127, 6, 8, 194, 127, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_unit_i
  { 0, 144, 320, 1, 0, 144, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule3
  { 8, 149, 30, 16, 8, 149, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 64, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_label
  { 114, 153, 6, 8, 114, 153, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_v
  { 194, 153, 6, 8, 194, 153, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_unit_i
  { 0, 170, 320, 1, 0, 170, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule4
  { 8, 175, 30, 16, 8, 175, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 65, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_label
  { 114, 179, 6, 8, 114, 179, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_v
  { 194, 179, 6, 8, 194, 179, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_unit_i
  { 0, 196, 320, 1, 0, 196, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule5
  { 8, 201, 30, 16, 8, 201, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 66, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_label
  { 114, 205, 6, 8, 114, 205, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 86, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_v
  { 194, 205, 6, 8, 194, 205, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 87, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_unit_i
  { 0, 222, 320, 1, 0, 222, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // row_rule_end
  { 0, 226, 320, 1, 0, 226, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_sum
  { 8, 230, 304, 120, 8, 230, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 1 },  // sum_box
  { 16, 236, 66, 8, 16, 236, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 88, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_label
  { 112, 256, 10, 16, 112, 256, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 89, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total_unit
  { 16, 280, 34, 16, 16, 280, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 68, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_label
  { 104, 280, 6, 8, 104, 280, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable_unit
  { 16, 300, 34, 16, 16, 300, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 69, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_label
  { 104, 300, 6, 8, 104, 300, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 91, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board_unit
  { 160, 276, 34, 16, 160, 276, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 70, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_label
  { 170, 300, 34, 16, 170, 300, 2, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 71, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_label
  { 0, 354, 320, 1, 0, 354, 2, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_sens
  { 0, 378, 320, 1, 0, 378, 23, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_LINE, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_H, 1 },  // rule_foot
  { 8, 416, 221, 16, 8, 416, 4, 0, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, 103, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // legend
};

static const TftElem kTftElems_t5_P_layoutDynamic_zh[] = {
  { 20, 29, 296, 18, 26, 30, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, 1, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x11, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip
  { 4, 32, 12, 12, 4, 32, 28, 0, 1, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x10, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // strip_shape
  { 68, 71, 42, 16, 107, 71, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_v
  { 148, 71, 42, 16, 187, 71, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_i
  { 240, 75, 8, 8, 240, 75, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_mark
  { 210, 75, 24, 8, 211, 75, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch0_status
  { 68, 97, 42, 16, 107, 97, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_v
  { 148, 97, 42, 16, 187, 97, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_i
  { 240, 101, 8, 8, 240, 101, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_mark
  { 210, 101, 24, 8, 211, 101, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 1, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch1_status
  { 68, 123, 42, 16, 107, 123, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_v
  { 148, 123, 42, 16, 187, 123, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_i
  { 240, 127, 8, 8, 240, 127, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_mark
  { 210, 127, 24, 8, 211, 127, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 2, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch2_status
  { 68, 149, 42, 16, 107, 149, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_v
  { 148, 149, 42, 16, 187, 149, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_i
  { 240, 153, 8, 8, 240, 153, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_mark
  { 210, 153, 24, 8, 211, 153, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 3, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch3_status
  { 68, 175, 42, 16, 107, 175, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_v
  { 148, 175, 42, 16, 187, 175, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_i
  { 240, 179, 8, 8, 240, 179, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_mark
  { 210, 179, 24, 8, 211, 179, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 4, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch4_status
  { 68, 201, 42, 16, 107, 201, 6, 0, TFT_NONE16, TFT_NONE16, 0, 4, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_v
  { 148, 201, 42, 16, 187, 201, 7, 0, TFT_NONE16, TFT_NONE16, 0, 5, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_i
  { 240, 205, 8, 8, 240, 205, 8, 0, 2, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_mark
  { 210, 205, 24, 8, 211, 205, 2, 0, TFT_NONE16, TFT_NONE16, 0, 39, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 5, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // ch5_status
  { 16, 246, 96, 26, 17, 246, 12, 0, TFT_NONE16, TFT_NONE16, 0, 9, TFT_NONE16, TFT_KIND_TEXT, 4, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_total
  { 52, 276, 50, 16, 99, 276, 13, 0, TFT_NONE16, TFT_NONE16, 0, 12, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x04, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_cable
  { 52, 296, 50, 16, 99, 296, 14, 0, TFT_NONE16, TFT_NONE16, 0, 14, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TR, 0, 0x08, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_board
  { 194, 278, 12, 12, 194, 278, 15, 0, 0, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mark
  { 210, 276, 32, 16, 211, 276, 16, 0, TFT_NONE16, TFT_NONE16, 0, 15, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_state
  { 247, 276, 34, 16, 247, 276, 2, 0, TFT_NONE16, TFT_NONE16, 0, 16, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_fan_mode
  { 206, 296, 40, 16, 207, 296, 17, 0, TFT_NONE16, TFT_NONE16, 0, 17, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense
  { 252, 298, 12, 12, 252, 298, 17, 0, 3, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_INDICATOR, 0, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // p_sense_mark
  { 8, 358, 112, 16, 9, 358, 9, 0, TFT_NONE16, TFT_NONE16, 0, 18, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // sensors
  { 128, 362, 118, 8, 129, 362, 25, 0, TFT_NONE16, TFT_NONE16, 0, 19, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // fault
  { 2, 382, 226, 16, 2, 382, 19, 0, TFT_NONE16, TFT_NONE16, 0, 23, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_wifi
  { 2, 398, 132, 8, 2, 398, 3, 0, TFT_NONE16, TFT_NONE16, 0, 25, TFT_NONE16, TFT_KIND_TEXT, 1, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_mdns
  { 138, 398, 148, 16, 138, 398, 4, 0, TFT_NONE16, TFT_NONE16, 0, 27, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_smp
  { 232, 382, 86, 16, 232, 382, 20, 0, TFT_NONE16, TFT_NONE16, 0, 28, TFT_NONE16, TFT_KIND_TEXT, 2, TFT_ALIGN_TL, 0, 0x00, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // f_alm
};

// Theme table: entry 0 is reserved for the handwritten theme 0 (never referenced by it).
// TftElemList[2]: index 0 = zh arrays, index 1 = en arrays.
static const TftThemeData kTftThemeDataTable[TFT_THEME_COUNT] = {
  {},  // theme 0 CLASSIC DARK - handwritten path in display_theme.cpp
  {  // theme 1 PAPER LIGHT
    {  // orient[0] landscape, orient[1] portrait
      {  // landscape
        { { kTftElems_t1_L_layoutStatic_zh, 45 }, { kTftElems_t1_L_layoutStatic, 45 } },  // [zh, en]
        { { kTftElems_t1_L_layoutDynamic_zh, 34 }, { kTftElems_t1_L_layoutDynamic, 34 } },  // [zh, en]
        { { kTftElems_t1_L_provStatic, 5 }, { kTftElems_t1_L_provStatic, 5 } },  // [zh, en]
        { { kTftElems_t1_L_provDynamic, 4 }, { kTftElems_t1_L_provDynamic, 4 } },  // [zh, en]
        { { kTftElems_t1_L_boot, 9 }, { kTftElems_t1_L_boot, 9 } },  // [zh, en]
        0, 44, 480, 276, 90, 51, 300, 190, 0, 2
      },
      {  // portrait
        { { kTftElems_t1_P_layoutStatic_zh, 45 }, { kTftElems_t1_P_layoutStatic, 45 } },  // [zh, en]
        { { kTftElems_t1_P_layoutDynamic_zh, 34 }, { kTftElems_t1_P_layoutDynamic, 34 } },  // [zh, en]
        { { kTftElems_t1_P_provStatic, 5 }, { kTftElems_t1_P_provStatic, 5 } },  // [zh, en]
        { { kTftElems_t1_P_provDynamic, 4 }, { kTftElems_t1_P_provDynamic, 4 } },  // [zh, en]
        { { kTftElems_t1_P_boot, 9 }, { kTftElems_t1_P_boot, 9 } },  // [zh, en]
        0, 44, 320, 436, 10, 51, 300, 190, 0, 2
      },
    },
    {
      { { 1, 1 }, { 3, 3 }, { 6, 6 }, 1 },
      { { 10, 15 }, { 2, 10 }, { 10, 6 }, 1 },
      { { 9, 9 }, { 2, 2 }, { 9, 9 }, 1 },
    }
  },
  {  // theme 2 HIGH CONTRAST
    {  // orient[0] landscape, orient[1] portrait
      {  // landscape
        { { kTftElems_t2_L_layoutStatic_zh, 34 }, { kTftElems_t2_L_layoutStatic, 34 } },  // [zh, en]
        { { kTftElems_t2_L_layoutDynamic_zh, 34 }, { kTftElems_t2_L_layoutDynamic, 34 } },  // [zh, en]
        { { kTftElems_t2_L_provStatic, 5 }, { kTftElems_t2_L_provStatic, 5 } },  // [zh, en]
        { { kTftElems_t2_L_provDynamic, 4 }, { kTftElems_t2_L_provDynamic, 4 } },  // [zh, en]
        { { kTftElems_t2_L_boot, 9 }, { kTftElems_t2_L_boot, 9 } },  // [zh, en]
        0, 20, 480, 300, 90, 27, 300, 190, 0, 2
      },
      {  // portrait
        { { kTftElems_t2_P_layoutStatic_zh, 34 }, { kTftElems_t2_P_layoutStatic, 34 } },  // [zh, en]
        { { kTftElems_t2_P_layoutDynamic_zh, 34 }, { kTftElems_t2_P_layoutDynamic, 34 } },  // [zh, en]
        { { kTftElems_t2_P_provStatic, 5 }, { kTftElems_t2_P_provStatic, 5 } },  // [zh, en]
        { { kTftElems_t2_P_provDynamic, 4 }, { kTftElems_t2_P_provDynamic, 4 } },  // [zh, en]
        { { kTftElems_t2_P_boot, 9 }, { kTftElems_t2_P_boot, 9 } },  // [zh, en]
        0, 20, 320, 460, 10, 27, 300, 190, 0, 2
      },
    },
    {
      { { 3, 3 }, { 0, 0 }, { 6, 6 }, 1 },
      { { 0, 0 }, { 9, 3 }, { 9, 6 }, 1 },
      { { 9, 9 }, { 3, 3 }, { 9, 9 }, 1 },
    }
  },
  {  // theme 3 GRAY ALARM
    {  // orient[0] landscape, orient[1] portrait
      {  // landscape
        { { kTftElems_t3_L_layoutStatic_zh, 40 }, { kTftElems_t3_L_layoutStatic, 40 } },  // [zh, en]
        { { kTftElems_t3_L_layoutDynamic_zh, 40 }, { kTftElems_t3_L_layoutDynamic, 40 } },  // [zh, en]
        { { kTftElems_t3_L_provStatic, 5 }, { kTftElems_t3_L_provStatic, 5 } },  // [zh, en]
        { { kTftElems_t3_L_provDynamic, 4 }, { kTftElems_t3_L_provDynamic, 4 } },  // [zh, en]
        { { kTftElems_t3_L_boot, 9 }, { kTftElems_t3_L_boot, 9 } },  // [zh, en]
        0, 44, 480, 276, 90, 51, 300, 190, 0, 2
      },
      {  // portrait
        { { kTftElems_t3_P_layoutStatic_zh, 40 }, { kTftElems_t3_P_layoutStatic, 40 } },  // [zh, en]
        { { kTftElems_t3_P_layoutDynamic_zh, 40 }, { kTftElems_t3_P_layoutDynamic, 40 } },  // [zh, en]
        { { kTftElems_t3_P_provStatic, 5 }, { kTftElems_t3_P_provStatic, 5 } },  // [zh, en]
        { { kTftElems_t3_P_provDynamic, 4 }, { kTftElems_t3_P_provDynamic, 4 } },  // [zh, en]
        { { kTftElems_t3_P_boot, 9 }, { kTftElems_t3_P_boot, 9 } },  // [zh, en]
        0, 44, 320, 436, 10, 51, 300, 190, 0, 2
      },
    },
    {
      { { 2, 2 }, { 3, 3 }, { 6, 6 }, 1 },
      { { 10, 15 }, { 0, 10 }, { 10, 6 }, 1 },
      { { 9, 9 }, { 0, 0 }, { 9, 9 }, 1 },
    }
  },
  {  // theme 4 NIGHT AMBER
    {  // orient[0] landscape, orient[1] portrait
      {  // landscape
        { { kTftElems_t4_L_layoutStatic_zh, 36 }, { kTftElems_t4_L_layoutStatic, 36 } },  // [zh, en]
        { { kTftElems_t4_L_layoutDynamic_zh, 34 }, { kTftElems_t4_L_layoutDynamic, 34 } },  // [zh, en]
        { { kTftElems_t4_L_provStatic, 5 }, { kTftElems_t4_L_provStatic, 5 } },  // [zh, en]
        { { kTftElems_t4_L_provDynamic, 4 }, { kTftElems_t4_L_provDynamic, 4 } },  // [zh, en]
        { { kTftElems_t4_L_boot, 9 }, { kTftElems_t4_L_boot, 9 } },  // [zh, en]
        0, 44, 480, 276, 90, 51, 300, 190, 0, 2
      },
      {  // portrait
        { { kTftElems_t4_P_layoutStatic_zh, 37 }, { kTftElems_t4_P_layoutStatic, 37 } },  // [zh, en]
        { { kTftElems_t4_P_layoutDynamic_zh, 34 }, { kTftElems_t4_P_layoutDynamic, 34 } },  // [zh, en]
        { { kTftElems_t4_P_provStatic, 5 }, { kTftElems_t4_P_provStatic, 5 } },  // [zh, en]
        { { kTftElems_t4_P_provDynamic, 4 }, { kTftElems_t4_P_provDynamic, 4 } },  // [zh, en]
        { { kTftElems_t4_P_boot, 9 }, { kTftElems_t4_P_boot, 9 } },  // [zh, en]
        0, 44, 320, 436, 10, 51, 300, 190, 0, 2
      },
    },
    {
      { { 2, 2 }, { 4, 4 }, { 6, 6 }, 1 },
      { { 10, 15 }, { 0, 10 }, { 10, 6 }, 1 },
      { { 9, 9 }, { 0, 0 }, { 9, 9 }, 1 },
    }
  },
  {  // theme 5 MONO E-PAPER
    {  // orient[0] landscape, orient[1] portrait
      {  // landscape
        { { kTftElems_t5_L_layoutStatic_zh, 47 }, { kTftElems_t5_L_layoutStatic, 47 } },  // [zh, en]
        { { kTftElems_t5_L_layoutDynamic_zh, 40 }, { kTftElems_t5_L_layoutDynamic, 40 } },  // [zh, en]
        { { kTftElems_t5_L_provStatic, 5 }, { kTftElems_t5_L_provStatic, 5 } },  // [zh, en]
        { { kTftElems_t5_L_provDynamic, 4 }, { kTftElems_t5_L_provDynamic, 4 } },  // [zh, en]
        { { kTftElems_t5_L_boot, 9 }, { kTftElems_t5_L_boot, 9 } },  // [zh, en]
        0, 47, 480, 273, 90, 54, 300, 190, 0, 2
      },
      {  // portrait
        { { kTftElems_t5_P_layoutStatic_zh, 48 }, { kTftElems_t5_P_layoutStatic, 48 } },  // [zh, en]
        { { kTftElems_t5_P_layoutDynamic_zh, 40 }, { kTftElems_t5_P_layoutDynamic, 40 } },  // [zh, en]
        { { kTftElems_t5_P_provStatic, 5 }, { kTftElems_t5_P_provStatic, 5 } },  // [zh, en]
        { { kTftElems_t5_P_provDynamic, 4 }, { kTftElems_t5_P_provDynamic, 4 } },  // [zh, en]
        { { kTftElems_t5_P_boot, 9 }, { kTftElems_t5_P_boot, 9 } },  // [zh, en]
        0, 47, 320, 433, 10, 54, 300, 190, 0, 2
      },
    },
    {
      { { 0, 0 }, { 3, 3 }, { 6, 6 }, 1 },
      { { 3, 0 }, { 0, 3 }, { 6, 6 }, 1 },
      { { 3, 3 }, { 0, 0 }, { 6, 6 }, 1 },
    }
  },
};

