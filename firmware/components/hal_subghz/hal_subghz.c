// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_subghz.h"

esp_err_t hal_subghz_init(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}

bool hal_subghz_present(hal_subghz_radio_t radio)
{
    (void)radio;
    return false;
}

esp_err_t hal_subghz_set_frequency(hal_subghz_radio_t radio, uint32_t hz)
{
    (void)radio;
    (void)hz;
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t hal_subghz_start_rx(hal_subghz_radio_t radio)
{
    (void)radio;
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t hal_subghz_stop(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}
