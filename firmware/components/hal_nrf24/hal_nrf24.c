// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_nrf24.h"

esp_err_t hal_nrf24_init(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}

bool hal_nrf24_present(uint8_t index)
{
    (void)index;
    return false;
}

esp_err_t hal_nrf24_scan_channels(uint8_t index, uint8_t rpd[126])
{
    (void)index;
    (void)rpd;
    return ESP_ERR_NOT_SUPPORTED;
}
