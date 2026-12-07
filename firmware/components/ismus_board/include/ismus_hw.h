// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Hardware capability flags. Plain C with no ESP-IDF dependency so host
// tests can use it.

#pragma once

#include <stdint.h>

typedef enum {
    ISMUS_HW_DISPLAY = 1u << 0,
    ISMUS_HW_INPUT = 1u << 1,
    ISMUS_HW_SD = 1u << 2,
    ISMUS_HW_SUBGHZ_433 = 1u << 3,
    ISMUS_HW_SUBGHZ_868 = 1u << 4,
    ISMUS_HW_NFC = 1u << 5,
    ISMUS_HW_RFID125 = 1u << 6,
    ISMUS_HW_IR = 1u << 7,
    ISMUS_HW_NRF24 = 1u << 8,
    ISMUS_HW_NRF24_2 = 1u << 9,
    ISMUS_HW_LORA = 1u << 10,
    ISMUS_HW_GPS = 1u << 11,
    ISMUS_HW_FUEL_GAUGE = 1u << 12,
    ISMUS_HW_EXPANDER = 1u << 13,
} ismus_hw_t;

typedef uint32_t ismus_hw_mask_t;
