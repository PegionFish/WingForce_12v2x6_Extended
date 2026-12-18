#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

struct SampleRecord {
  uint32_t t_ms;
  float v[6];
  float i[6];
};

void ring_init(uint16_t target_hz, uint32_t requested_samples);
uint32_t ring_capacity();
uint32_t ring_target_hz();
void ring_set_target_hz(uint16_t hz);
uint32_t ring_retention_ms();
bool ring_available();
uint32_t ring_count();
uint32_t ring_first_seq();
uint32_t ring_newest_seq();
bool ring_push(uint32_t seq, uint32_t t_ms, const float v[6], const float i[6], uint8_t ch_valid);
bool ring_copy_by_seq(uint32_t seq, SampleRecord *out);
