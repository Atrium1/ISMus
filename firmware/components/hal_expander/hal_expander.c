// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_expander.h"

#include "drv_mcp23017.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "hal_i2c.h"
#include "ismus_board.h"

static const char *TAG = "hal_expander";

static drv_mcp23017_t s_mcp;
static SemaphoreHandle_t s_lock;
static uint16_t s_latch;
static bool s_present;

esp_err_t hal_expander_init(void)
{
    const ismus_board_t *board = ismus_board_get();

    if (!(board->wired_hw & ISMUS_HW_EXPANDER)) {
        return ESP_OK;
    }
    if (!hal_i2c_probe(board->i2c.expander_addr)) {
        ESP_LOGW(TAG, "MCP23017 not found at 0x%02x", board->i2c.expander_addr);
        return ESP_ERR_NOT_FOUND;
    }

    s_lock = xSemaphoreCreateMutex();
    ESP_RETURN_ON_FALSE(s_lock, ESP_ERR_NO_MEM, TAG, "no mem");

    i2c_master_dev_handle_t dev;
    ESP_RETURN_ON_ERROR(hal_i2c_add_device(board->i2c.expander_addr, &dev), TAG, "add device");
    ESP_RETURN_ON_ERROR(drv_mcp23017_init(&s_mcp, dev), TAG, "init");
    ESP_RETURN_ON_ERROR(drv_mcp23017_configure(&s_mcp, board->expander.input_mask,
                                               board->expander.pullup_mask,
                                               board->expander.initial_output),
                        TAG, "configure");

    s_latch = board->expander.initial_output;
    s_present = true;
    ESP_LOGI(TAG, "MCP23017 ready at 0x%02x", board->i2c.expander_addr);
    return ESP_OK;
}

bool hal_expander_present(void)
{
    return s_present;
}

esp_err_t hal_expander_read(uint16_t *value)
{
    ESP_RETURN_ON_FALSE(s_present, ESP_ERR_INVALID_STATE, TAG, "not present");
    xSemaphoreTake(s_lock, portMAX_DELAY);
    esp_err_t err = drv_mcp23017_read(&s_mcp, value);
    xSemaphoreGive(s_lock);
    return err;
}

esp_err_t hal_expander_get_pin(uint8_t pin, bool *level)
{
    if (pin == ISMUS_EXP_PIN_NONE) {
        return ESP_ERR_NOT_SUPPORTED;
    }
    uint16_t value;
    ESP_RETURN_ON_ERROR(hal_expander_read(&value), TAG, "read");
    *level = (value >> pin) & 1u;
    return ESP_OK;
}

esp_err_t hal_expander_set_pin(uint8_t pin, bool level)
{
    if (pin == ISMUS_EXP_PIN_NONE) {
        return ESP_ERR_NOT_SUPPORTED;
    }
    ESP_RETURN_ON_FALSE(s_present, ESP_ERR_INVALID_STATE, TAG, "not present");

    xSemaphoreTake(s_lock, portMAX_DELAY);
    uint16_t next = level ? (uint16_t)(s_latch | (1u << pin)) : (uint16_t)(s_latch & ~(1u << pin));
    esp_err_t err = ESP_OK;
    if (next != s_latch) {
        err = drv_mcp23017_write(&s_mcp, next);
        if (err == ESP_OK) {
            s_latch = next;
        }
    }
    xSemaphoreGive(s_lock);
    return err;
}
