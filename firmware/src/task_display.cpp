#include "tasks.h"
#include "board.h"
#include "config.h"
#include "app_state.h"
#include "network.h"
#include "display_capture.h"
#include "display_theme.h"

#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <cstdint>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

namespace {

TFT_eSPI tft;

uint8_t g_rotation = 1;
uint8_t g_theme = 0;
uint8_t g_lang = 0;
uint32_t g_frame = 0;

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

uint8_t normalize_rotation(int32_t r) {
  if (r < 0 || r > 3) return 1;
  return (uint8_t)r;
}

void display_task_entry(void *arg) {
  (void)arg;
  tft.init();
  pinMode(TFT_CS, OUTPUT);
  digitalWrite(TFT_CS, HIGH);
  pinMode(TFT_DC, OUTPUT);
  display_theme_init(tft);
  tft.setTextSize(1);

  AppConfig cfg = config_snapshot();
  g_rotation = normalize_rotation(cfg.screen_rotation);
  g_theme = tft_theme_normalize((int32_t)cfg.tft_theme);
  g_lang = tft_lang_normalize((int32_t)cfg.tft_lang);
  tft.setRotation(g_rotation);

  tft.fillScreen(display_theme_bg(g_theme));
  display_theme_boot(tft, g_theme, g_lang);
  vTaskDelay(pdMS_TO_TICKS(1200));

  tft.fillScreen(display_theme_bg(g_theme));
  display_theme_begin(tft, g_theme, g_lang);
  display_theme_draw_static(tft);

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
    uint8_t theme = tft_theme_normalize((int32_t)cfg.tft_theme);
    uint8_t lang = tft_lang_normalize((int32_t)cfg.tft_lang);
    if (rot != g_rotation || theme != g_theme || lang != g_lang) {
      g_rotation = rot;
      g_theme = theme;
      g_lang = lang;
      tft.setRotation(g_rotation);
      tft.fillScreen(display_theme_bg(g_theme));
      display_theme_begin(tft, g_theme, g_lang);
      display_theme_draw_static(tft);
    }

    SensorSnapshot snap = snapshot_read();
    NetworkStatus net = network_status();
    display_theme_render(tft, snap, cfg, net, g_frame);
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
