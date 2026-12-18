#include "ring_buffer.h"
#include "app_state.h"

#include <cstdlib>
#include <cmath>
#include <cstring>
#include <esp_heap_caps.h>
#include "freertos/FreeRTOS.h"

static portMUX_TYPE s_ring_mux = portMUX_INITIALIZER_UNLOCKED;
static SampleRecord *s_buf = nullptr;
static uint32_t s_cap = 0;
static uint32_t s_target_hz = 100;
static uint32_t s_first_seq = 1;
static uint32_t s_newest_seq = 0;
static uint32_t s_count = 0;
static bool s_has_seq = false;

static bool try_alloc(uint32_t cap, bool use_psram) {
  if (cap == 0) return false;
  size_t bytes = (size_t)cap * sizeof(SampleRecord);
  SampleRecord *p = nullptr;
  if (use_psram) {
    p = (SampleRecord *)heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  }
  if (!p) p = (SampleRecord *)malloc(bytes);
  if (!p) return false;
  s_buf = p;
  s_cap = cap;
  return true;
}

void ring_init(uint16_t target_hz, uint32_t requested_samples) {
  if (s_buf) {
    free(s_buf);
    s_buf = nullptr;
  }
  s_cap = 0;
  s_first_seq = 1;
  s_newest_seq = 0;
  s_count = 0;
  s_has_seq = false;
  s_target_hz = target_hz ? target_hz : 100;

  uint32_t psram = ESP.getPsramSize();
  bool use_psram = psram >= (1024u * 1024u);
  uint32_t desired = requested_samples;
  if (desired == 0) {
    if (use_psram) {
      desired = s_target_hz * 60u;
    } else {
      uint32_t free_heap = ESP.getFreeHeap();
      desired = s_target_hz * (free_heap >= 160000u ? 10u : 2u);
    }
  }
  if (desired < s_target_hz) desired = s_target_hz;
  uint32_t max_cap = use_psram ? (uint32_t)((psram * 3u) / (4u * sizeof(SampleRecord))) : 20000u;
  if (!use_psram) {
    // Leave enough heap for WiFi/lwIP, httpd and websocket buffers.
    uint32_t budget_cap = (64u * 1024u) / sizeof(SampleRecord);
    if (desired > budget_cap) desired = budget_cap;
    if (desired < 1) desired = 1;
    max_cap = budget_cap;
  }
  if (desired > max_cap) desired = max_cap;

  uint32_t cap = desired;
  while (cap >= 8 && !try_alloc(cap, use_psram)) {
    cap /= 2;
  }
  if (!s_buf) {
    s_cap = 0;
  }
}

uint32_t ring_capacity() { return s_cap; }
uint32_t ring_target_hz() { return s_target_hz; }

void ring_set_target_hz(uint16_t hz) {
  if (hz > 0) s_target_hz = hz;
}

uint32_t ring_retention_ms() {
  if (!s_cap || !s_target_hz) return 0;
  return (uint32_t)(((uint64_t)s_cap * 1000ULL) / s_target_hz);
}

bool ring_available() { return s_buf != nullptr && s_cap > 0; }
uint32_t ring_count() { return s_count; }
uint32_t ring_first_seq() { return s_first_seq; }
uint32_t ring_newest_seq() { return s_newest_seq; }

bool ring_push(uint32_t seq, uint32_t t_ms, const float v[6], const float i[6], uint8_t ch_valid) {
  if (!s_buf || !s_cap) return false;
  if (seq == 0) return false;
  portENTER_CRITICAL(&s_ring_mux);
  SampleRecord &r = s_buf[seq % s_cap];
  r.t_ms = t_ms;
  for (int c = 0; c < 6; ++c) {
    bool ok = (ch_valid & (1u << c)) != 0;
    r.v[c] = ok ? v[c] : NAN;
    r.i[c] = ok ? i[c] : NAN;
  }
  if (!s_has_seq) {
    s_has_seq = true;
    s_first_seq = seq;
    s_newest_seq = seq;
    s_count = 1;
  } else {
    s_newest_seq = seq;
    if (s_count < s_cap) s_count++;
    if (s_newest_seq >= s_cap && s_newest_seq - s_cap + 1 > s_first_seq) {
      s_first_seq = s_newest_seq - s_cap + 1;
    }
  }
  portEXIT_CRITICAL(&s_ring_mux);
  return true;
}

bool ring_copy_by_seq(uint32_t seq, SampleRecord *out) {
  if (!s_buf || !s_cap || !out) return false;
  bool ok = false;
  portENTER_CRITICAL(&s_ring_mux);
  if (s_count > 0 && seq >= s_first_seq && seq <= s_newest_seq) {
    *out = s_buf[seq % s_cap];
    ok = true;
  }
  portEXIT_CRITICAL(&s_ring_mux);
  return ok;
}
