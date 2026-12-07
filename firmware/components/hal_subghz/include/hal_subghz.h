// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// CC1101 sub-GHz radios (ISMus One: 433 MHz; ISMus Pro: 433 + 868 MHz).
// Stub until Phase 3: every call returns ESP_ERR_NOT_SUPPORTED.

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

typedef enum {
    HAL_SUBGHZ_RADIO_433,
    HAL_SUBGHZ_RADIO_868,
} hal_subghz_radio_t;

esp_err_t hal_subghz_init(void);

bool hal_subghz_present(hal_subghz_radio_t radio);

esp_err_t hal_subghz_set_frequency(hal_subghz_radio_t radio, uint32_t hz);

esp_err_t hal_subghz_start_rx(hal_subghz_radio_t radio);

esp_err_t hal_subghz_stop(void);
