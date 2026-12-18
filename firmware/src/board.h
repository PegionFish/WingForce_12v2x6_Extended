#pragma once

#include <Arduino.h>
#include <stdint.h>

#define WF_PIN_I2C_SDA 11
#define WF_PIN_I2C_SCL 10
#define WF_PIN_FAN 1
#define WF_PIN_SENSE 8
#define WF_PIN_BUZZER 21

#define WF_I2C_FREQ_DEFAULT 100000UL
#define WF_I2C_FREQ_FAST 400000UL
#define WF_I2C_TIMEOUT_MS 50

#define WF_INA1_ADDR 0x40
#define WF_INA2_ADDR 0x41
#define WF_TMP_BOARD_ADDR 0x48
#define WF_TMP_CABLE_ADDR 0x49

#define WF_LEGACY_NS "WingStudioCable"
#define WF_EXT_NS "WingForceNet"

#define WF_PRODUCT "WingForce_12v2x6_Extended"
#define WF_IDN "WINGSTUDIO 12V-2X6 Ti V1.0"
#define WF_FIRMWARE_VERSION "0.1.0"

#define WF_LEGACY_KEY_COUNT 10

enum SampleProfileId : uint8_t {
  PROFILE_COMPAT = 0,
  PROFILE_BALANCED = 1,
  PROFILE_PERFORMANCE = 2,
  PROFILE_EXPERIMENTAL = 3,
  PROFILE_COUNT = 4,
};

enum FanControlType : int32_t {
  FAN_AUTO = 0,
  FAN_ALWAYS_OFF = 1,
  FAN_ALWAYS_ON = 2,
};
