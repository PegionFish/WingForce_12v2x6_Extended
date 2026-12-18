#include "sensors.h"
#include "board.h"

#include <Wire.h>
#include <cstring>
#include <esp_timer.h>
#include "freertos/FreeRTOS.h"

static const uint8_t kInaAddr[2] = {WF_INA1_ADDR, WF_INA2_ADDR};
static const uint8_t kTmpAddr[2] = {WF_TMP_BOARD_ADDR, WF_TMP_CABLE_ADDR};

static portMUX_TYPE s_i2c_mux = portMUX_INITIALIZER_UNLOCKED;
static I2cStats s_stats = {0, 0, 0, 0, 0, 0};
static uint32_t s_bus_clock = WF_I2C_FREQ_DEFAULT;

static bool s_stress_active = false;
static uint32_t s_stress_start_ms = 0;
static uint32_t s_stress_duration_s = 0;
static uint32_t s_stress_errors = 0;
static bool s_stress_passed_pending = false;

static void stats_record(uint32_t elapsed_us, bool ok, uint8_t err_code) {
  portENTER_CRITICAL(&s_i2c_mux);
  s_stats.transactions++;
  s_stats.last_tx_us = elapsed_us;
  if (elapsed_us > s_stats.max_tx_us) s_stats.max_tx_us = elapsed_us;
  if (!ok) {
    s_stats.errors++;
    if (err_code == 2 || err_code == 3) s_stats.nacks++;
    else if (err_code == 5) s_stats.timeouts++;
  }
  portEXIT_CRITICAL(&s_i2c_mux);
}

static bool i2c_read_reg16(uint8_t addr, uint8_t reg, uint16_t *out) {
  uint32_t t0 = (uint32_t)esp_timer_get_time();
  Wire.beginTransmission(addr);
  Wire.write(reg);
  uint8_t err = Wire.endTransmission(false);
  if (err != 0) {
    stats_record((uint32_t)esp_timer_get_time() - t0, false, err);
    return false;
  }
  size_t n = Wire.requestFrom((uint16_t)addr, (size_t)2, (bool)true);
  if (n != 2 || Wire.available() < 2) {
    while (Wire.available()) (void)Wire.read();
    stats_record((uint32_t)esp_timer_get_time() - t0, false, 5);
    return false;
  }
  uint8_t hi = (uint8_t)Wire.read();
  uint8_t lo = (uint8_t)Wire.read();
  *out = (uint16_t)(((uint16_t)hi << 8) | lo);
  stats_record((uint32_t)esp_timer_get_time() - t0, true, 0);
  return true;
}

static bool i2c_write_reg16(uint8_t addr, uint8_t reg, uint16_t val) {
  uint32_t t0 = (uint32_t)esp_timer_get_time();
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.write((uint8_t)(val >> 8));
  Wire.write((uint8_t)(val & 0xFF));
  uint8_t err = Wire.endTransmission(true);
  stats_record((uint32_t)esp_timer_get_time() - t0, err == 0, err);
  return err == 0;
}

void sensors_bus_init(uint32_t freq_hz) {
  Wire.begin((int)WF_PIN_I2C_SDA, (int)WF_PIN_I2C_SCL, freq_hz);
  Wire.setTimeOut(WF_I2C_TIMEOUT_MS);
  s_bus_clock = freq_hz;
}

void sensors_bus_set_clock(uint32_t freq_hz) {
  Wire.setClock(freq_hz);
  s_bus_clock = freq_hz;
}

uint32_t sensors_bus_clock() { return s_bus_clock; }

uint8_t sensors_scan_bus(uint8_t *addrs, uint8_t max_addrs) {
  uint8_t found = 0;
  for (uint8_t a = 0x08; a <= 0x77; ++a) {
    Wire.beginTransmission(a);
    uint8_t err = Wire.endTransmission(true);
    if (err == 0 && found < max_addrs) addrs[found++] = a;
  }
  return found;
}

bool sensors_probe_ina(uint8_t ina_idx) {
  if (ina_idx > 1) return false;
  uint16_t mfg = 0, die = 0;
  if (!i2c_read_reg16(kInaAddr[ina_idx], 0xFE, &mfg)) return false;
  if (!i2c_read_reg16(kInaAddr[ina_idx], 0xFF, &die)) return false;
  return mfg == 0x5449 && die == 0x3220;
}

bool sensors_probe_tmp(uint8_t tmp_idx) {
  if (tmp_idx > 1) return false;
  uint16_t id = 0;
  if (!i2c_read_reg16(kTmpAddr[tmp_idx], 0x0F, &id)) return false;
  return id == 0x0117;
}

bool sensors_configure_ina(uint8_t ina_idx, const ProfileSpec &spec) {
  if (ina_idx > 1) return false;
  uint16_t cfg = 0;
  cfg |= (uint16_t)(0x7u << 12);
  cfg |= (uint16_t)((uint16_t)(spec.avg_code & 0x7u) << 9);
  cfg |= (uint16_t)((uint16_t)(spec.ct_code & 0x7u) << 6);
  cfg |= (uint16_t)((uint16_t)(spec.ct_code & 0x7u) << 3);
  cfg |= (uint16_t)(spec.mode_code & 0x7u);
  return i2c_write_reg16(kInaAddr[ina_idx], 0x00, cfg);
}

bool sensors_configure_tmp(uint8_t tmp_idx) {
  if (tmp_idx > 1) return false;
  return i2c_write_reg16(kTmpAddr[tmp_idx], 0x01, 0x0020);
}

bool sensors_read_channel(uint8_t ina_idx, uint8_t ch, uint16_t *bus_raw, int16_t *shunt_raw) {
  if (ina_idx > 1 || ch > 2) return false;
  uint8_t shunt_reg = (uint8_t)(0x01 + ch * 2);
  uint8_t bus_reg = (uint8_t)(0x02 + ch * 2);
  uint16_t raw = 0;
  if (!i2c_read_reg16(kInaAddr[ina_idx], shunt_reg, &raw)) return false;
  if (shunt_raw) *shunt_raw = (int16_t)raw;
  if (!i2c_read_reg16(kInaAddr[ina_idx], bus_reg, &raw)) return false;
  if (bus_raw) *bus_raw = raw;
  return true;
}

bool sensors_read_shunt(uint8_t ina_idx, uint8_t ch, int16_t *shunt_raw) {
  if (ina_idx > 1 || ch > 2 || !shunt_raw) return false;
  uint16_t raw = 0;
  uint8_t shunt_reg = (uint8_t)(0x01 + ch * 2);
  if (!i2c_read_reg16(kInaAddr[ina_idx], shunt_reg, &raw)) return false;
  *shunt_raw = (int16_t)raw;
  return true;
}

bool sensors_read_bus(uint8_t ina_idx, uint8_t ch, uint16_t *bus_raw) {
  if (ina_idx > 1 || ch > 2 || !bus_raw) return false;
  uint16_t raw = 0;
  uint8_t bus_reg = (uint8_t)(0x02 + ch * 2);
  if (!i2c_read_reg16(kInaAddr[ina_idx], bus_reg, &raw)) return false;
  *bus_raw = raw;
  return true;
}

bool sensors_read_tmp(uint8_t tmp_idx, float *temp_c) {
  if (tmp_idx > 1 || !temp_c) return false;
  uint16_t raw = 0;
  if (!i2c_read_reg16(kTmpAddr[tmp_idx], 0x00, &raw)) return false;
  int16_t s = (int16_t)raw;
  *temp_c = (float)s * 0.0078125f;
  return true;
}

float sensors_shunt_raw_to_uv(int16_t raw) {
  int32_t counts = ((int32_t)raw) / 8;
  return (float)counts * 40.0f;
}

float sensors_bus_raw_to_v(uint16_t raw) {
  uint32_t counts = (uint32_t)(raw >> 3);
  return (float)counts * 0.008f;
}

void sensors_reset_stats() {
  portENTER_CRITICAL(&s_i2c_mux);
  memset(&s_stats, 0, sizeof(s_stats));
  portEXIT_CRITICAL(&s_i2c_mux);
}

void sensors_get_stats(I2cStats *out) {
  if (!out) return;
  portENTER_CRITICAL(&s_i2c_mux);
  *out = s_stats;
  portEXIT_CRITICAL(&s_i2c_mux);
}

void sensors_stress_start(uint32_t seconds, uint32_t freq_hz) {
  s_stress_duration_s = seconds;
  s_stress_errors = 0;
  s_stress_start_ms = (uint32_t)millis();
  s_stress_passed_pending = false;
  s_stress_active = true;
  sensors_bus_set_clock(freq_hz);
}

void sensors_stress_stop() {
  s_stress_active = false;
}

bool sensors_stress_active() { return s_stress_active; }

bool sensors_stress_step() {
  if (!s_stress_active) return false;
  for (uint8_t ina = 0; ina < 2; ++ina) {
    for (uint8_t ch = 0; ch < 3; ++ch) {
      int16_t sr = 0;
      uint16_t br = 0;
      if (!sensors_read_channel(ina, ch, &br, &sr)) s_stress_errors++;
    }
  }
  uint32_t elapsed_s = ((uint32_t)millis() - s_stress_start_ms) / 1000u;
  if (s_stress_duration_s > 0 && elapsed_s >= s_stress_duration_s) {
    s_stress_active = false;
    if (s_stress_duration_s >= 600u && s_stress_errors == 0) s_stress_passed_pending = true;
  }
  return s_stress_active;
}

uint32_t sensors_stress_elapsed_s() {
  if (!s_stress_active && s_stress_start_ms == 0) return 0;
  return ((uint32_t)millis() - s_stress_start_ms) / 1000u;
}

uint32_t sensors_stress_errors() { return s_stress_errors; }

bool sensors_stress_take_passed() {
  bool v = s_stress_passed_pending;
  s_stress_passed_pending = false;
  return v;
}
