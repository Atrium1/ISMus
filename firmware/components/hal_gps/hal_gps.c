// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_gps.h"

esp_err_t hal_gps_init(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}

bool hal_gps_present(void)
{
    return false;
}

esp_err_t hal_gps_get_fix(hal_gps_fix_t *fix)
{
    (void)fix;
    return ESP_ERR_NOT_SUPPORTED;
}
