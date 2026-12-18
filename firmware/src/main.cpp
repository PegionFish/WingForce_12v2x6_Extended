#include <Arduino.h>
#include <Wire.h>
#include <esp_arduino_version.h>
#include <esp_chip_info.h>
#include <esp_idf_version.h>
#include <esp_mac.h>
#include <esp_timer.h>
#include <cstdio>
#include <cstring>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "board.h"
#include "config.h"
#include "app_state.h"
#include "sensors.h"
#include "ring_buffer.h"
#include "tasks.h"
#include "network.h"
#include "http_api.h"

static const char *chip_model_name(esp_chip_model_t model) {
  switch (model) {
    case CHIP_ESP32: return "ESP32";
    case CHIP_ESP32S2: return "ESP32-S2";
    case CHIP_ESP32S3: return "ESP32-S3";
    case CHIP_ESP32C3: return "ESP32-C3";
    default: return "UNKNOWN";
  }
}

static const char *flash_mode_name(FlashMode_t mode) {
  switch (mode) {
    case FM_QIO: return "QIO";
    case FM_QOUT: return "QOUT";
    case FM_DIO: return "DIO";
    case FM_DOUT: return "DOUT";
    case FM_FAST_READ: return "FAST_READ";
    case FM_SLOW_READ: return "SLOW_READ";
    default: return "UNKNOWN";
  }
}

void setup() {
  Serial.begin(115200);
  delay(50);

  pinMode(WF_PIN_FAN, OUTPUT);
  digitalWrite(WF_PIN_FAN, HIGH);
  pinMode(WF_PIN_SENSE, OUTPUT_OPEN_DRAIN);
  digitalWrite(WF_PIN_SENSE, HIGH);
  ledcSetup(0, 2731, 8);
  ledcAttachPin(WF_PIN_BUZZER, 0);
  ledcWriteTone(0, 0);
  ledcWrite(0, 0);

  Serial.printf("\n[WingForce] %s v%s boot\r\n", WF_PRODUCT, WF_FIRMWARE_VERSION);

  esp_chip_info_t info;
  esp_chip_info(&info);
  Serial.printf("[T1.1] chip=%s model=%d cores=%u rev=%u features=0x%08x\r\n",
                chip_model_name(info.model), (int)info.model, (unsigned)info.cores,
                (unsigned)info.revision, (unsigned)info.features);
  Serial.printf("[T1.1] flash=%u bytes (%.1f MB) mode=%s speed=%u Hz\r\n",
                (unsigned)ESP.getFlashChipSize(),
                (double)ESP.getFlashChipSize() / (1024.0 * 1024.0),
                flash_mode_name(ESP.getFlashChipMode()), (unsigned)ESP.getFlashChipSpeed());
  Serial.printf("[T1.1] psram=%u bytes (%.1f MB) free_heap=%u sketch=%u free_sketch=%u\r\n",
                (unsigned)ESP.getPsramSize(), (double)ESP.getPsramSize() / (1024.0 * 1024.0),
                (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getSketchSize(),
                (unsigned)ESP.getFreeSketchSpace());
  Serial.printf("[T1.1] arduino=%d.%d.%d idf=%d.%d.%d\r\n",
                ESP_ARDUINO_VERSION_MAJOR, ESP_ARDUINO_VERSION_MINOR, ESP_ARDUINO_VERSION_PATCH,
                ESP_IDF_VERSION_MAJOR, ESP_IDF_VERSION_MINOR, ESP_IDF_VERSION_PATCH);
#if defined(ARDUINO_USB_CDC_ON_BOOT) && ARDUINO_USB_CDC_ON_BOOT
  Serial.println("[T1.1] Serial=USB-CDC (ARDUINO_USB_CDC_ON_BOOT) WARNING: legacy WPF incompatible");
#else
  Serial.println("[T1.1] Serial=UART0 115200 (ARDUINO_USB_CDC_ON_BOOT not enabled) legacy WPF OK");
#endif
  uint8_t mac[6] = {0};
  if (esp_read_mac(mac, ESP_MAC_WIFI_STA) == ESP_OK) {
    Serial.printf("[T1.1] mac=%02x:%02x:%02x:%02x:%02x:%02x\r\n",
                  mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  }

  config_init();
  AppConfig cfg = config_snapshot();
  Serial.printf("[CFG] fault=%d profile=%s rotation=%d shunt=%.2f mOhm corr=%.2f\r\n",
                cfg.config_fault ? 1 : 0, profile_name(cfg.sample_profile),
                (int)cfg.screen_rotation, (double)cfg.shunt_resistance_mohm,
                (double)cfg.curr_correct_rate);

  app_state_init();

  sensors_bus_init(WF_I2C_FREQ_DEFAULT);
  uint8_t addrs[16];
  uint8_t n = sensors_scan_bus(addrs, sizeof(addrs));
  Serial.printf("[I2C] scan found %u devices:", (unsigned)n);
  for (uint8_t i = 0; i < n; ++i) Serial.printf(" 0x%02X", addrs[i]);
  Serial.println();
  bool ina0 = sensors_probe_ina(0), ina1 = sensors_probe_ina(1);
  bool tmpb = sensors_probe_tmp(0), tmpc = sensors_probe_tmp(1);
  Serial.printf("[I2C] ina0x40=%d ina0x41=%d tmp0x48(board)=%d tmp0x49(cable)=%d\r\n",
                ina0 ? 1 : 0, ina1 ? 1 : 0, tmpb ? 1 : 0, tmpc ? 1 : 0);

  const ProfileSpec *spec = profile_spec(cfg.sample_profile);
  ring_init(spec->target_hz, cfg.hist_cap);
  Serial.printf("[RING] hz=%u capacity=%u samples retention_ms=%u psram=%u free_heap=%u\r\n",
                (unsigned)spec->target_hz, (unsigned)ring_capacity(),
                (unsigned)ring_retention_ms(), (unsigned)ESP.getPsramSize(),
                (unsigned)ESP.getFreeHeap());

  task_sensor_start();
  task_housekeeping_start();
  task_serial_start();
  task_display_start();
  task_network_start();
  network_wait_stack_ready(5000);
  http_api_start();

  Serial.println("initial finished");
}

void loop() {
  vTaskDelay(pdMS_TO_TICKS(1000));
}
