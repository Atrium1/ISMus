// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "lvgl.h"

// Brings up the ST7789 on the i80 bus and starts the LVGL task.
esp_err_t hal_display_init(void);

lv_display_t *hal_display_get(void);

// All LVGL calls outside the LVGL task must hold this lock.
bool hal_display_lock(uint32_t timeout_ms);
void hal_display_unlock(void);

void hal_display_set_backlight(bool on);
