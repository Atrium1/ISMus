// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "driver/i2c_master.h"
#include "esp_err.h"

// Creates the shared I2C bus. Runs a bus recovery first because GPIO43/44
// carry the ROM boot log (UART0) right after reset.
esp_err_t hal_i2c_init(void);

i2c_master_bus_handle_t hal_i2c_bus(void);

esp_err_t hal_i2c_add_device(uint8_t addr, i2c_master_dev_handle_t *out);

bool hal_i2c_probe(uint8_t addr);
