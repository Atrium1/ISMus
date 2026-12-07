// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_nfc.h"

#include "drv_pn532.h"
#include "esp_log.h"
#include "hal_i2c.h"
#include "ismus_board.h"

static const char *TAG = "hal_nfc";
static bool s_present;

esp_err_t hal_nfc_init(void)
{
    const ismus_board_t *board = ismus_board_get();
    if (!(board->wired_hw & ISMUS_HW_NFC)) {
        return ESP_OK;
    }
    s_present = drv_pn532_probe(hal_i2c_bus(), board->i2c.pn532_addr);
    if (!s_present) {
        ESP_LOGW(TAG, "PN532 not found at 0x%02x", board->i2c.pn532_addr);
        return ESP_ERR_NOT_FOUND;
    }
    ESP_LOGI(TAG, "PN532 found");
    return ESP_OK;
}

bool hal_nfc_present(void)
{
    return s_present;
}

esp_err_t hal_nfc_read_tag(hal_nfc_tag_t *tag, uint32_t timeout_ms)
{
    (void)tag;
    (void)timeout_ms;
    return ESP_ERR_NOT_SUPPORTED;
}
