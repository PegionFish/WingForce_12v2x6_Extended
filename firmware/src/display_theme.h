#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "config.h"
#include "app_state.h"
#include "network.h"

class TFT_eSPI;

#ifndef TFT_THEME_COUNT
#define TFT_THEME_COUNT WF_TFT_THEME_COUNT
#endif
#ifndef TFT_LANG_COUNT
#define TFT_LANG_COUNT WF_TFT_LANG_COUNT
#endif

// Theme registry (id order fixed by .workbuddy/design/tft-theme-contract.md §2).
// Theme 0 CLASSIC DARK is handwritten in display_theme.cpp; themes 1-5 are
// table-driven from display_theme_data.h (generated from tft-themes.json).
const char *tft_theme_name_en(uint8_t id);
const char *tft_theme_name_zh(uint8_t id);
uint8_t tft_theme_normalize(int32_t id);

// Screen language (0 = Chinese, 1 = English); illegal ids fall back to 0.
uint8_t tft_lang_normalize(int32_t id);

// Initialize theme 0 palette (handwritten) after tft.init().
void display_theme_init(TFT_eSPI &tft);

// Background color of the given theme (used for full-screen clears only).
uint16_t display_theme_bg(uint8_t theme_id);

// Draw the boot screen with the current theme's palette/elements and language.
void display_theme_boot(TFT_eSPI &tft, uint8_t theme_id, uint8_t lang);

// Call after tft.setRotation() + fillScreen(bg), before draw_static().
// lang selects the element array (zh / en) and resets both language caches.
void display_theme_begin(TFT_eSPI &tft, uint8_t theme_id, uint8_t lang);

// Draw the static layer of the current theme (once per theme/rotation/language switch).
void display_theme_draw_static(TFT_eSPI &tft);

// Per-frame dynamic layer (theme switch / overlay switches handled here).
void display_theme_render(TFT_eSPI &tft, const SensorSnapshot &snap, const AppConfig &cfg,
                          const NetworkStatus &net, uint32_t frame);
