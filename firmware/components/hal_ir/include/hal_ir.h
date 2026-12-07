// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Infrared receive and transmit on the ESP32-S3 RMT peripheral.
// Stub until Phase 3.

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

esp_err_t hal_ir_init(void);

bool hal_ir_present(void);

// Alternating mark/space durations in microseconds.
esp_err_t hal_ir_send_raw(const uint32_t *timings_us, size_t count, uint32_t carrier_hz);
