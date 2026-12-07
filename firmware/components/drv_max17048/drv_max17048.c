// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "drv_max17048.h"

#include "esp_check.h"

#define REG_VCELL 0x02
#define REG_SOC 0x04
#define TIMEOUT_MS 50

// VCELL LSB is 78.125 uV.
#define VCELL_UV_NUM 78125u
#define VCELL_UV_DEN 1000u

static const char *TAG = "max17048";

static esp_err_t read_reg(i2c_master_dev_handle_t dev, uint8_t reg, uint8_t out[2])
{
    return i2c_master_transmit_receive(dev, &reg, 1, out, 2, TIMEOUT_MS);
}

esp_err_t drv_max17048_read_mv(i2c_master_dev_handle_t dev, uint32_t *millivolts)
{
    uint8_t raw[2];
    ESP_RETURN_ON_ERROR(read_reg(dev, REG_VCELL, raw), TAG, "VCELL");
    uint32_t value = ((uint32_t)raw[0] << 8) | raw[1];
    *millivolts = value * VCELL_UV_NUM / VCELL_UV_DEN / 1000u;
    return ESP_OK;
}

esp_err_t drv_max17048_read_percent(i2c_master_dev_handle_t dev, uint8_t *percent)
{
    uint8_t raw[2];
    ESP_RETURN_ON_ERROR(read_reg(dev, REG_SOC, raw), TAG, "SOC");
    *percent = raw[0] > 100 ? 100 : raw[0];
    return ESP_OK;
}
