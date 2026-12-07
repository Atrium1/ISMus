// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "drv_mcp23017.h"

#include "esp_check.h"

#define REG_IODIRA 0x00
#define REG_GPPUA 0x0C
#define REG_GPIOA 0x12
#define REG_OLATA 0x14

#define TIMEOUT_MS 50

static const char *TAG = "mcp23017";

static esp_err_t write_pair(drv_mcp23017_t *mcp, uint8_t reg, uint16_t value)
{
    uint8_t buf[3] = {reg, (uint8_t)(value & 0xFF), (uint8_t)(value >> 8)};
    return i2c_master_transmit(mcp->dev, buf, sizeof(buf), TIMEOUT_MS);
}

esp_err_t drv_mcp23017_init(drv_mcp23017_t *mcp, i2c_master_dev_handle_t dev)
{
    ESP_RETURN_ON_FALSE(mcp && dev, ESP_ERR_INVALID_ARG, TAG, "invalid args");
    mcp->dev = dev;
    return ESP_OK;
}

esp_err_t drv_mcp23017_configure(drv_mcp23017_t *mcp, uint16_t input_mask, uint16_t pullup_mask,
                                 uint16_t initial_output)
{
    ESP_RETURN_ON_ERROR(write_pair(mcp, REG_OLATA, initial_output), TAG, "OLAT");
    ESP_RETURN_ON_ERROR(write_pair(mcp, REG_GPPUA, pullup_mask), TAG, "GPPU");
    ESP_RETURN_ON_ERROR(write_pair(mcp, REG_IODIRA, input_mask), TAG, "IODIR");
    return ESP_OK;
}

esp_err_t drv_mcp23017_read(drv_mcp23017_t *mcp, uint16_t *value)
{
    uint8_t reg = REG_GPIOA;
    uint8_t data[2];
    ESP_RETURN_ON_ERROR(i2c_master_transmit_receive(mcp->dev, &reg, 1, data, 2, TIMEOUT_MS), TAG,
                        "read GPIO");
    *value = (uint16_t)(data[0] | (data[1] << 8));
    return ESP_OK;
}

esp_err_t drv_mcp23017_write(drv_mcp23017_t *mcp, uint16_t value)
{
    return write_pair(mcp, REG_OLATA, value);
}
