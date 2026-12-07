// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Minimal MCP23017 driver (IOCON.BANK = 0). Pins are a 16-bit value:
// bits 0-7 are GPA0-GPA7, bits 8-15 are GPB0-GPB7.

#pragma once

#include <stdint.h>

#include "driver/i2c_master.h"
#include "esp_err.h"

typedef struct {
    i2c_master_dev_handle_t dev;
} drv_mcp23017_t;

esp_err_t drv_mcp23017_init(drv_mcp23017_t *mcp, i2c_master_dev_handle_t dev);

// Sets output latches first, then directions, so outputs start at the
// requested level. A 1 in input_mask makes the pin an input.
esp_err_t drv_mcp23017_configure(drv_mcp23017_t *mcp, uint16_t input_mask, uint16_t pullup_mask,
                                 uint16_t initial_output);

esp_err_t drv_mcp23017_read(drv_mcp23017_t *mcp, uint16_t *value);

esp_err_t drv_mcp23017_write(drv_mcp23017_t *mcp, uint16_t value);
