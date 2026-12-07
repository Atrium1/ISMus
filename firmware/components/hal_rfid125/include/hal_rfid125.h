// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// RDM6300 125 kHz EM4100 reader on UART RX. On ISMus Pro the UART line is
// shared with the GPS through the 74HC4053. Stub until Phase 3.

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

typedef struct {
    uint8_t version;
    uint32_t id;
} hal_rfid125_tag_t;

esp_err_t hal_rfid125_init(void);

bool hal_rfid125_present(void);

esp_err_t hal_rfid125_read(hal_rfid125_tag_t *tag, uint32_t timeout_ms);
