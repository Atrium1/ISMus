// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_ir.h"

esp_err_t hal_ir_init(void)
{
    return ESP_ERR_NOT_SUPPORTED;
}

bool hal_ir_present(void)
{
    return false;
}

esp_err_t hal_ir_send_raw(const uint32_t *timings_us, size_t count, uint32_t carrier_hz)
{
    (void)timings_us;
    (void)count;
    (void)carrier_hz;
    return ESP_ERR_NOT_SUPPORTED;
}
