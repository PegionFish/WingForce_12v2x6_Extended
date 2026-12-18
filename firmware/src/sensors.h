#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "app_state.h"

struct I2cStats {
  uint32_t transactions;
  uint32_t errors;
  uint32_t nacks;
  uint32_t timeouts;
  uint32_t last_tx_us;
  uint32_t max_tx_us;
};

void sensors_bus_init(uint32_t freq_hz);
void sensors_bus_set_clock(uint32_t freq_hz);
uint32_t sensors_bus_clock();
uint8_t sensors_scan_bus(uint8_t *addrs, uint8_t max_addrs);

bool sensors_probe_ina(uint8_t ina_idx);
bool sensors_probe_tmp(uint8_t tmp_idx);
bool sensors_configure_ina(uint8_t ina_idx, const ProfileSpec &spec);
bool sensors_configure_tmp(uint8_t tmp_idx);
bool sensors_read_channel(uint8_t ina_idx, uint8_t ch, uint16_t *bus_raw, int16_t *shunt_raw);
bool sensors_read_shunt(uint8_t ina_idx, uint8_t ch, int16_t *shunt_raw);
bool sensors_read_bus(uint8_t ina_idx, uint8_t ch, uint16_t *bus_raw);
bool sensors_read_tmp(uint8_t tmp_idx, float *temp_c);

float sensors_shunt_raw_to_uv(int16_t raw);
float sensors_bus_raw_to_v(uint16_t raw);

void sensors_reset_stats();
void sensors_get_stats(I2cStats *out);

void sensors_stress_start(uint32_t seconds, uint32_t freq_hz);
void sensors_stress_stop();
bool sensors_stress_active();
bool sensors_stress_step();
uint32_t sensors_stress_elapsed_s();
uint32_t sensors_stress_errors();
bool sensors_stress_take_passed();
