#include "protection.h"

#include <cmath>
#include <cstring>
#include "app_state.h"

void protection_init(ProtectionState *st, uint32_t now_ms) {
  memset(st, 0, sizeof(*st));
  st->state = STATE_NORMAL;
  st->last_alarm_tick_ms = now_ms;
}

void protection_trigger(ProtectionState *st, uint16_t reason, float value,
                        uint32_t now_ms, uint32_t now_uptime_ms) {
  if (st->protected_mode) return;
  st->protected_mode = true;
  st->sense_cut = true;
  st->state = STATE_PROTECTED;
  st->alarm_flags |= AF_PROTECTION;
  if (reason == PR_TEST) {
    st->protection_test = true;
    st->alarm_flags |= AF_PROTECTION_TEST;
    event_log_push(EVT_PROTECTION_TEST_ON, reason, value, now_uptime_ms);
  }
  event_log_push(EVT_PROTECTION_ON, reason, value, now_uptime_ms);
}

void protection_release(ProtectionState *st, uint32_t now_ms, uint32_t now_uptime_ms) {
  bool was_protected = st->protected_mode;
  bool was_test = st->protection_test;
  st->protected_mode = false;
  st->sense_cut = false;
  st->state = STATE_NORMAL;
  st->alarm_flags &= (uint16_t)~(AF_PROTECTION | AF_PROTECTION_TEST);
  st->protection_test = false;
  st->real_warning = false;
  st->warning_active = false;
  st->warning_timer_running = false;
  st->warning_start_ms = 0;
  st->warning_count = 0;
  st->warning_flip = false;
  st->buzzer_on = false;
  st->prev_warning_active = false;
  st->last_alarm_tick_ms = now_ms;
  if (was_test) event_log_push(EVT_PROTECTION_TEST_OFF, 0, 0.0f, now_uptime_ms);
  if (was_protected) event_log_push(EVT_PROTECTION_OFF, 0, 0.0f, now_uptime_ms);
}

void protection_set_warning_test(ProtectionState *st, bool on, uint32_t now_ms, uint32_t now_uptime_ms) {
  (void)now_ms;
  (void)now_uptime_ms;
  st->warning_test = on;
}

void protection_set_protection_test(ProtectionState *st, bool on, uint32_t now_ms, uint32_t now_uptime_ms) {
  if (on) protection_trigger(st, PR_TEST, 0.0f, now_ms, now_uptime_ms);
  else protection_release(st, now_ms, now_uptime_ms);
}

void protection_evaluate(ProtectionState *st, const AppConfig &cfg,
                         const float v[6], const float i[6], uint8_t ch_valid,
                         float t_cable, float t_board, uint8_t temp_valid,
                         uint8_t fault_mask, uint32_t now_ms, uint32_t now_uptime_ms) {
  (void)v;

  if (st->protected_mode) return;

  st->fault_mask = fault_mask;
  bool fault_now = fault_mask != 0;
  if (fault_now && !st->prev_fault_mask) {
    event_log_push(EVT_SENSOR_FAULT, fault_mask, 0.0f, now_uptime_ms);
  } else if (!fault_now && st->prev_fault_mask) {
    event_log_push(EVT_SENSOR_RECOVERED, 0, 0.0f, now_uptime_ms);
  }
  st->prev_fault_mask = fault_mask;
  st->fault_warning = fault_now;

  bool oc_warn = false, ot_warn = false;
  bool protect_req = false;
  uint16_t protect_reason = 0;
  float protect_value = 0.0f;

  for (int ch = 0; ch < 6; ++ch) {
    if (!(ch_valid & (1u << ch))) continue;
    float cur = i[ch];
    if (!std::isfinite(cur)) continue;
    if (cur > cfg.alarm_current) oc_warn = true;
    if (cur > cfg.protection_curr) {
      if (!protect_req) {
        protect_req = true;
        protect_reason = PR_OVERCURRENT;
        protect_value = cur;
      }
    }
  }

  if (temp_valid & 0x01) {
    if (std::isfinite(t_cable)) {
      if (t_cable >= cfg.alarm_tmp) ot_warn = true;
      if (t_cable >= cfg.protection_tmp && !protect_req) {
        protect_req = true;
        protect_reason = PR_OVERTEMP;
        protect_value = t_cable;
      }
    }
  }
  if (temp_valid & 0x02) {
    if (std::isfinite(t_board)) {
      if (t_board >= cfg.alarm_tmp) ot_warn = true;
      if (t_board >= cfg.protection_tmp && !protect_req) {
        protect_req = true;
        protect_reason = PR_OVERTEMP;
        protect_value = t_board;
      }
    }
  }

  uint16_t flags = 0;
  if (oc_warn) flags |= AF_OVERCURRENT;
  if (ot_warn) flags |= AF_OVERTEMP;
  if (st->warning_test) flags |= AF_WARNING_TEST;
  if (fault_now) flags |= AF_SENSOR_FAULT;
  st->alarm_flags = flags;

  st->real_warning = oc_warn || ot_warn;
  bool warning_now = st->real_warning || st->warning_test || fault_now;
  st->warning_active = warning_now;
  if (warning_now) st->state = STATE_WARNING;
  else st->state = STATE_NORMAL;

  if (st->real_warning && cfg.alarm_timeout_s >= 0.0f) {
    if (!st->warning_timer_running) {
      st->warning_timer_running = true;
      st->warning_start_ms = now_ms;
    } else if ((float)(now_ms - st->warning_start_ms) >= cfg.alarm_timeout_s * 1000.0f) {
      if (!protect_req) {
        protect_req = true;
        protect_reason = PR_ALARM_TIMEOUT;
        protect_value = (float)(now_ms - st->warning_start_ms);
      }
    }
  } else {
    st->warning_timer_running = false;
    st->warning_start_ms = 0;
  }

  if (cfg.fan_control_type == FAN_ALWAYS_OFF) {
    st->fan_on = false;
  } else if (cfg.fan_control_type == FAN_ALWAYS_ON) {
    st->fan_on = true;
  } else {
    bool any = false;
    float tmax = 0.0f;
    if ((temp_valid & 0x01) && std::isfinite(t_cable)) {
      tmax = t_cable;
      any = true;
    }
    if ((temp_valid & 0x02) && std::isfinite(t_board)) {
      if (!any || t_board > tmax) tmax = t_board;
      any = true;
    }
    if (any) {
      if (tmax >= cfg.fan_on_tmp) st->fan_on = true;
      else if (tmax < cfg.fan_on_tmp - 5.0f) st->fan_on = false;
    }
  }

  while ((uint32_t)(now_ms - st->last_alarm_tick_ms) >= 100u) {
    st->last_alarm_tick_ms += 100u;
    if (st->warning_active) {
      if (st->warning_count >= 10) {
        st->warning_flip = !st->warning_flip;
        st->buzzer_on = st->warning_flip;
        st->warning_count = 0;
      } else {
        st->warning_count++;
      }
    } else {
      st->warning_count = 0;
      st->warning_flip = false;
      st->buzzer_on = false;
    }
  }

  if (st->warning_active != st->prev_warning_active) {
    event_log_push(st->warning_active ? EVT_WARNING_ON : EVT_WARNING_OFF,
                   st->alarm_flags, 0.0f, now_uptime_ms);
    st->prev_warning_active = st->warning_active;
  }

  if (protect_req) {
    protection_trigger(st, protect_reason, protect_value, now_ms, now_uptime_ms);
  }
}
