// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

#define HAL_POWER_LOW_PERCENT 15

esp_err_t hal_power_init(void);

bool hal_power_has_fuel_gauge(void);

esp_err_t hal_power_battery_mv(uint32_t *millivolts);

// From the MAX17048 when present, otherwise a linear estimate from voltage.
esp_err_t hal_power_battery_percent(uint8_t *percent);
