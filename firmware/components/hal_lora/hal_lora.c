// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_lora.h"

esp_err_t hal_lora_init(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}

bool hal_lora_present(void)
{
    return false;
}

esp_err_t hal_lora_send(const uint8_t *data, size_t len)
{
    (void)data;
    (void)len;
    return ESP_ERR_NOT_SUPPORTED;
}
