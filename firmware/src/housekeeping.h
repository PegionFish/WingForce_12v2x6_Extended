#pragma once

#include <stddef.h>
#include <stdint.h>
#include "config.h"

enum ConfigSaveFlags : uint16_t {
  CFG_SAVE_LEGACY = 1u << 0,
  CFG_SAVE_EXT = 1u << 1,
  CFG_NOTIFY_SENSOR = 1u << 2,
  CFG_NOTIFY_NET = 1u << 3,
};

bool housekeeping_request_config_save(const AppConfig &cfg, uint16_t flags, uint32_t timeout_ms,
                                      char *err, size_t errlen);
