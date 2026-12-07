// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// NEO-6M GPS (ISMus Pro only), NMEA at 9600 baud. Stub until Phase 6.

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

typedef struct {
    bool fix;
    double latitude;
    double longitude;
    uint8_t satellites;
} hal_gps_fix_t;

esp_err_t hal_gps_init(void);

bool hal_gps_present(void);

esp_err_t hal_gps_get_fix(hal_gps_fix_t *fix);
