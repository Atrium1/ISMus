// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Keys come from the two T-Display S3 buttons (Back, OK) and the 5-way
// joystick on the MCP23017. Debounced by polling every 20 ms.

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "ismus_board.h"

typedef struct {
    ismus_key_t key;
    bool pressed;
} hal_input_event_t;

esp_err_t hal_input_init(void);

// Bitmask of currently pressed keys, bit n = ismus_key_t n.
uint32_t hal_input_state(void);

bool hal_input_next_event(hal_input_event_t *event, TickType_t wait);
