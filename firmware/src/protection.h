#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "app_state.h"
#include "config.h"

enum ProtectionReason : uint16_t {
  PR_OVERCURRENT = 1,
  PR_OVERTEMP = 2,
  PR_ALARM_TIMEOUT = 3,
  PR_TEST = 4,
};

struct ProtectionState {
  bool protected_mode;
  bool sense_cut;
  bool warning_test;
  bool protection_test;
  bool warning_active;
  bool real_warning;
  bool fault_warning;
  bool buzzer_on;
  bool fan_on;
  bool warning_flip;
  bool warning_timer_running;
  uint32_t warning_start_ms;
  uint32_t last_alarm_tick_ms;
  uint16_t warning_count;
  uint16_t alarm_flags;
  uint8_t state;
  uint8_t fault_mask;
  uint8_t prev_fault_mask;
  bool prev_warning_active;
};

void protection_init(ProtectionState *st, uint32_t now_ms);
void protection_evaluate(ProtectionState *st, const AppConfig &cfg,
                         const float v[6], const float i[6], uint8_t ch_valid,
                         float t_cable, float t_board, uint8_t temp_valid,
                         uint8_t fault_mask, uint32_t now_ms, uint32_t now_uptime_ms);
void protection_trigger(ProtectionState *st, uint16_t reason, float value,
                        uint32_t now_ms, uint32_t now_uptime_ms);
void protection_release(ProtectionState *st, uint32_t now_ms, uint32_t now_uptime_ms);
void protection_set_warning_test(ProtectionState *st, bool on, uint32_t now_ms, uint32_t now_uptime_ms);
void protection_set_protection_test(ProtectionState *st, bool on, uint32_t now_ms, uint32_t now_uptime_ms);
