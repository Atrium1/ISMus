// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// NRF24L01+ 2.4 GHz radios (one on ISMus One, two on ISMus Pro).
// Stub until Phase 3 / Phase 6.

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

esp_err_t hal_nrf24_init(void);

bool hal_nrf24_present(uint8_t index);

// Fills rpd[0..125] with the received power detector bit per channel.
esp_err_t hal_nrf24_scan_channels(uint8_t index, uint8_t rpd[126]);
