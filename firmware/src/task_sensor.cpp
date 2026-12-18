#include "tasks.h"
#include "board.h"
#include "config.h"
#include "app_state.h"
#include "sensors.h"
#include "protection.h"
#include "ring_buffer.h"

#include <Arduino.h>
#include <Wire.h>
#include <cmath>
#include <cstring>
#include <esp_timer.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static bool s_ina_present[2] = {false, false};
static bool s_tmp_present[2] = {false, false};
static uint8_t s_ina_fail_streak[2] = {0, 0};
static uint8_t s_tmp_fail_streak[2] = {0, 0};

static float s_v[6] = {0};
static float s_i[6] = {0};
static float s_t_cable = 0.0f;
static float s_t_board = 0.0f;
static uint8_t s_ch_valid = 0;
static uint8_t s_temp_valid = 0;
static uint32_t s_t_temp_ms = 0;
static uint16_t s_rate_hz = 0;
static uint32_t s_seq = 0;
static uint32_t s_rate_win_start_ms = 0;
static uint32_t s_rate_win_count = 0;
static uint8_t s_profile = PROFILE_BALANCED;
static uint32_t s_next_tmp_ms = 0;
static bool s_last_fan_on = false;
static bool s_last_sense_cut = false;
static bool s_last_buzzer_on = false;

static uint8_t current_fault_mask() {
  uint8_t mask = 0;
  if (!s_ina_present[0] || s_ina_fail_streak[0] >= 5) mask |= FAULT_INA_0X40;
  if (!s_ina_present[1] || s_ina_fail_streak[1] >= 5) mask |= FAULT_INA_0X41;
  if (!s_tmp_present[0] || s_tmp_fail_streak[0] >= 3) mask |= FAULT_TMP_BOARD_0X48;
  if (!s_tmp_present[1] || s_tmp_fail_streak[1] >= 3) mask |= FAULT_TMP_CABLE_0X49;
  return mask;
}

static void apply_outputs(const ProtectionState &st, uint32_t now_uptime_ms) {
  if (st.sense_cut != s_last_sense_cut) {
    s_last_sense_cut = st.sense_cut;
    digitalWrite(WF_PIN_SENSE, st.sense_cut ? LOW : HIGH);
  }
  if (st.fan_on != s_last_fan_on) {
    s_last_fan_on = st.fan_on;
    digitalWrite(WF_PIN_FAN, st.fan_on ? LOW : HIGH);
    event_log_push(st.fan_on ? EVT_FAN_ON : EVT_FAN_OFF, 0, 0.0f, now_uptime_ms);
  }
  if (st.buzzer_on != s_last_buzzer_on) {
    s_last_buzzer_on = st.buzzer_on;
    if (st.buzzer_on) {
      ledcWriteTone(0, 2731);
      ledcWrite(0, 200);
    } else {
      ledcWriteTone(0, 0);
      ledcWrite(0, 0);
    }
  }
}

static void publish_snapshot(const ProtectionState &st, int64_t now_uptime_ms) {
  SensorSnapshot s;
  memset(&s, 0, sizeof(s));
  s.seq = s_seq;
  s.t_ms = (uint32_t)now_uptime_ms;
  s.uptime_ms = now_uptime_ms;
  memcpy(s.v, s_v, sizeof(s.v));
  memcpy(s.i, s_i, sizeof(s.i));
  float p_total = 0.0f;
  float sum_v = 0.0f, sum_i = 0.0f;
  int valid_n = 0;
  for (int ch = 0; ch < 6; ++ch) {
    if (s_ch_valid & (1u << ch)) {
      p_total += s_v[ch] * s_i[ch];
      sum_v += s_v[ch];
      sum_i += s_i[ch];
      valid_n++;
    }
  }
  s.p_total = p_total;
  s.avg_v = valid_n > 0 ? sum_v / (float)valid_n : 0.0f;
  s.avg_i = valid_n > 0 ? sum_i / (float)valid_n : 0.0f;
  s.t_cable = s_t_cable;
  s.t_board = s_t_board;
  s.t_temp_ms = s_t_temp_ms;
  s.rate_hz = s_rate_hz;
  s.alarm_flags = st.alarm_flags;
  s.ch_valid = s_ch_valid;
  s.temp_valid = s_temp_valid;
  s.state = st.state;
  s.fan_on = st.fan_on ? 1 : 0;
  s.uptime_s = (uint32_t)(now_uptime_ms / 1000);
  s.dropped_events = event_log_dropped_count();
  s.profile = s_profile;
  s.test_warning = st.warning_test ? 1 : 0;
  s.test_protection = st.protection_test ? 1 : 0;
  s.sense_cut = st.sense_cut ? 1 : 0;
  s.fault_mask = current_fault_mask();
  s.warning_count = st.warning_count;
  s.skew_ms = profile_spec(s_profile)->skew_ms;
  snapshot_publish(s);
}

static uint8_t effective_profile(const AppConfig &cfg) {
  uint8_t p = cfg.sample_profile;
  if (!config_profile_unlocked(cfg, p)) p = PROFILE_BALANCED;
  return p;
}

static void configure_for_profile(uint8_t p, bool reconfig_inas) {
  s_profile = p;
  const ProfileSpec *spec = profile_spec(p);
  uint32_t freq = spec->requires_400k ? WF_I2C_FREQ_FAST : WF_I2C_FREQ_DEFAULT;
  if (!sensors_stress_active()) sensors_bus_set_clock(freq);
  if (reconfig_inas) {
    for (uint8_t idx = 0; idx < 2; ++idx) {
      if (s_ina_present[idx]) sensors_configure_ina(idx, *spec);
    }
  }
  ring_set_target_hz(spec->target_hz);
}

static void read_temperatures_if_due(int64_t now_uptime_ms, uint32_t now_ms) {
  if (now_ms < s_next_tmp_ms) return;
  s_next_tmp_ms = now_ms + 125u;
  for (uint8_t idx = 0; idx < 2; ++idx) {
    uint8_t bit = (idx == 0) ? 0x02 : 0x01;  // idx0=board(0x48)->bit1, idx1=cable(0x49)->bit0
    if (!s_tmp_present[idx]) {
      s_temp_valid &= (uint8_t)~bit;
      continue;
    }
    float t = 0.0f;
    if (sensors_read_tmp(idx, &t)) {
      if (idx == 0) s_t_board = t;
      else s_t_cable = t;
      s_temp_valid |= bit;
      s_tmp_fail_streak[idx] = 0;
      s_t_temp_ms = (uint32_t)now_uptime_ms;
    } else {
      s_temp_valid &= (uint8_t)~bit;
      if (s_tmp_fail_streak[idx] < 255) s_tmp_fail_streak[idx]++;
    }
  }
}

static void read_channels(const AppConfig &cfg) {
  float r_mohm = cfg.shunt_resistance_mohm;
  if (!(r_mohm > 0.01f)) r_mohm = 2.0f;
  float corr = cfg.curr_correct_rate;
  s_ch_valid = 0;
  bool ina_any_fail[2] = {false, false};
  for (uint8_t ina = 0; ina < 2; ++ina) {
    if (!s_ina_present[ina]) continue;
    for (uint8_t ch = 0; ch < 3; ++ch) {
      uint8_t c = (uint8_t)(ina * 3 + ch);
      uint16_t bus_raw = 0;
      int16_t shunt_raw = 0;
      if (sensors_read_channel(ina, ch, &bus_raw, &shunt_raw)) {
        float shunt_uv = sensors_shunt_raw_to_uv(shunt_raw);
        s_v[c] = sensors_bus_raw_to_v(bus_raw);
        s_i[c] = (shunt_uv / 1000.0f / r_mohm) * corr;
        s_ch_valid |= (uint8_t)(1u << c);
      } else {
        s_v[c] = 0.0f;
        s_i[c] = 0.0f;
        ina_any_fail[ina] = true;
      }
    }
  }
  for (uint8_t ina = 0; ina < 2; ++ina) {
    if (!s_ina_present[ina]) continue;
    if (ina_any_fail[ina]) {
      if (s_ina_fail_streak[ina] < 255) s_ina_fail_streak[ina]++;
    } else {
      s_ina_fail_streak[ina] = 0;
    }
  }
}

static void sensor_task_entry(void *arg) {
  (void)arg;
  AppConfig cfg = config_snapshot();
  uint8_t prof = effective_profile(cfg);
  s_profile = prof;

  for (uint8_t idx = 0; idx < 2; ++idx) {
    s_ina_present[idx] = sensors_probe_ina(idx);
    s_tmp_present[idx] = sensors_probe_tmp(idx);
    if (s_tmp_present[idx]) sensors_configure_tmp(idx);
  }
  configure_for_profile(prof, true);

  ProtectionState st;
  protection_init(&st, (uint32_t)app_uptime_ms());
  s_next_tmp_ms = (uint32_t)app_uptime_ms();
  s_rate_win_start_ms = (uint32_t)app_uptime_ms();
  s_last_sense_cut = true;
  s_last_fan_on = true;
  s_last_buzzer_on = false;
  digitalWrite(WF_PIN_SENSE, HIGH);
  s_last_sense_cut = false;
  digitalWrite(WF_PIN_FAN, HIGH);
  s_last_fan_on = false;
  ledcWriteTone(0, 0);
  ledcWrite(0, 0);

  int64_t period_us = 1000000LL / profile_spec(prof)->target_hz;
  int64_t next_tick_us = esp_timer_get_time();

  for (;;) {
    int64_t now_us = esp_timer_get_time();
    if (now_us < next_tick_us) {
      int64_t wait_us = next_tick_us - now_us;
      TickType_t ticks = (TickType_t)((wait_us + 999) / 1000);
      if (ticks == 0) ticks = 1;
      vTaskDelay(ticks);
    }
    int64_t now_uptime_ms = app_uptime_ms();
    uint32_t now_ms = (uint32_t)now_uptime_ms;

    bool cmd_changed = false;
    SensorCommand cmd;
    while (sensor_cmd_poll(&cmd)) {
      cmd_changed = true;
      switch (cmd.type) {
        case SCMD_WARNING_TEST_ON:
          protection_set_warning_test(&st, true, now_ms, now_uptime_ms);
          break;
        case SCMD_WARNING_TEST_OFF:
          protection_set_warning_test(&st, false, now_ms, now_uptime_ms);
          break;
        case SCMD_PROTECTION_TEST_ON:
          protection_set_protection_test(&st, true, now_ms, now_uptime_ms);
          break;
        case SCMD_PROTECTION_TEST_OFF:
        case SCMD_RELEASE_PROTECTION:
          protection_set_protection_test(&st, false, now_ms, now_uptime_ms);
          break;
        case SCMD_CONFIG_CHANGED: {
          cfg = config_snapshot();
          uint8_t np = effective_profile(cfg);
          if (np != s_profile) {
            configure_for_profile(np, true);
            s_rate_win_start_ms = now_ms;
            s_rate_win_count = 0;
            s_rate_hz = 0;
            period_us = 1000000LL / profile_spec(np)->target_hz;
            next_tick_us = esp_timer_get_time();
          } else {
            s_profile = np;
          }
          break;
        }
        case SCMD_I2C_STRESS_START:
          sensors_stress_start(cmd.arg ? cmd.arg : 600u, WF_I2C_FREQ_FAST);
          break;
        case SCMD_I2C_STRESS_STOP:
          sensors_stress_stop();
          configure_for_profile(s_profile, false);
          break;
        default:
          break;
      }
    }

    if (sensors_stress_active()) {
      bool still = sensors_stress_step();
      if (!still) configure_for_profile(s_profile, false);
    }

    if (st.protected_mode) {
      apply_outputs(st, now_uptime_ms);
      if (cmd_changed) publish_snapshot(st, now_uptime_ms);
      next_tick_us += period_us;
      if (next_tick_us < esp_timer_get_time()) next_tick_us = esp_timer_get_time();
      continue;
    }

    read_channels(cfg);
    read_temperatures_if_due(now_uptime_ms, now_ms);

    uint64_t hw_now_us = (uint64_t)esp_timer_get_time();
    protection_evaluate(&st, cfg, s_v, s_i, s_ch_valid,
                        s_t_cable, s_t_board, s_temp_valid,
                        current_fault_mask(), now_ms, now_uptime_ms);

    if (st.protected_mode) {
      apply_outputs(st, now_uptime_ms);
      publish_snapshot(st, now_uptime_ms);
      next_tick_us += period_us;
      if (next_tick_us < esp_timer_get_time()) next_tick_us = esp_timer_get_time();
      continue;
    }

    s_seq++;
    s_rate_win_count++;
    uint32_t elapsed_ms = now_ms - s_rate_win_start_ms;
    if (elapsed_ms >= 1000u) {
      uint32_t cnt = s_rate_win_count > 0 ? s_rate_win_count - 1 : 0;
      uint32_t hz = (uint32_t)(((uint64_t)cnt * 1000ULL) / elapsed_ms);
      if (hz > 65535u) hz = 65535u;
      s_rate_hz = (uint16_t)hz;
      s_rate_win_start_ms = now_ms;
      s_rate_win_count = 0;
    }

    ring_push(s_seq, (uint32_t)now_uptime_ms, s_v, s_i, s_ch_valid);
    apply_outputs(st, now_uptime_ms);
    publish_snapshot(st, now_uptime_ms);

    (void)hw_now_us;
    next_tick_us += period_us;
    if (next_tick_us < esp_timer_get_time()) next_tick_us = esp_timer_get_time();
  }
}

void task_sensor_start() {
  xTaskCreatePinnedToCore(sensor_task_entry, "sensor_protect", 4096, nullptr, 12, nullptr, 1);
}
