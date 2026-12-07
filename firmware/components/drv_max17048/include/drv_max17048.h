// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// MAX17048 single-cell fuel gauge (ISMus Pro).

#pragma once

#include <stdint.h>

#include "driver/i2c_master.h"
#include "esp_err.h"

esp_err_t drv_max17048_read_mv(i2c_master_dev_handle_t dev, uint32_t *millivolts);

esp_err_t drv_max17048_read_percent(i2c_master_dev_handle_t dev, uint8_t *percent);
