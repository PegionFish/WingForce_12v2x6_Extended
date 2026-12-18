#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

bool display_capture_is_busy();
bool display_capture_begin(uint16_t *width, uint16_t *height, uint32_t timeout_ms);
bool display_capture_next(const uint8_t **rgb24, size_t *len, uint32_t timeout_ms);
void display_capture_end();
