// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

#define HAL_NFC_UID_MAX 10

typedef struct {
    uint8_t uid[HAL_NFC_UID_MAX];
    size_t uid_len;
    uint16_t atqa;
    uint8_t sak;
} hal_nfc_tag_t;

esp_err_t hal_nfc_init(void);

bool hal_nfc_present(void);

// Phase 3. Returns ESP_ERR_NOT_SUPPORTED for now.
esp_err_t hal_nfc_read_tag(hal_nfc_tag_t *tag, uint32_t timeout_ms);
