// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_rfid125.h"

esp_err_t hal_rfid125_init(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}

bool hal_rfid125_present(void)
{
    return false;
}

esp_err_t hal_rfid125_read(hal_rfid125_tag_t *tag, uint32_t timeout_ms)
{
    (void)tag;
    (void)timeout_ms;
    return ESP_ERR_NOT_SUPPORTED;
}
