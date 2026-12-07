// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_i2c.h"

#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "ismus_board.h"

#define I2C_TIMEOUT_MS 50
#define RECOVERY_HALF_PERIOD_US 5

static const char *TAG = "hal_i2c";
static i2c_master_bus_handle_t s_bus;

static void bus_recovery(gpio_num_t sda, gpio_num_t scl)
{
    gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << sda) | (1ULL << scl),
        .mode = GPIO_MODE_INPUT_OUTPUT_OD,
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    gpio_config(&cfg);
    gpio_set_level(sda, 1);
    gpio_set_level(scl, 1);
    esp_rom_delay_us(RECOVERY_HALF_PERIOD_US);

    // Clock out any byte a slave may still be sending, then issue a STOP.
    for (int i = 0; i < 9 && gpio_get_level(sda) == 0; i++) {
        gpio_set_level(scl, 0);
        esp_rom_delay_us(RECOVERY_HALF_PERIOD_US);
        gpio_set_level(scl, 1);
        esp_rom_delay_us(RECOVERY_HALF_PERIOD_US);
    }
    gpio_set_level(sda, 0);
    esp_rom_delay_us(RECOVERY_HALF_PERIOD_US);
    gpio_set_level(scl, 1);
    esp_rom_delay_us(RECOVERY_HALF_PERIOD_US);
    gpio_set_level(sda, 1);
    esp_rom_delay_us(RECOVERY_HALF_PERIOD_US);

    gpio_reset_pin(sda);
    gpio_reset_pin(scl);
}

esp_err_t hal_i2c_init(void)
{
    const ismus_board_t *board = ismus_board_get();

    bus_recovery(board->i2c.sda, board->i2c.scl);

    i2c_master_bus_config_t cfg = {
        .i2c_port = -1,
        .sda_io_num = board->i2c.sda,
        .scl_io_num = board->i2c.scl,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    ESP_RETURN_ON_ERROR(i2c_new_master_bus(&cfg, &s_bus), TAG, "bus init failed");
    ESP_LOGI(TAG, "I2C ready on SDA %d, SCL %d", board->i2c.sda, board->i2c.scl);
    return ESP_OK;
}

i2c_master_bus_handle_t hal_i2c_bus(void)
{
    return s_bus;
}

esp_err_t hal_i2c_add_device(uint8_t addr, i2c_master_dev_handle_t *out)
{
    ESP_RETURN_ON_FALSE(s_bus, ESP_ERR_INVALID_STATE, TAG, "bus not initialized");
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = addr,
        .scl_speed_hz = ismus_board_get()->i2c.freq_hz,
    };
    return i2c_master_bus_add_device(s_bus, &dev_cfg, out);
}

bool hal_i2c_probe(uint8_t addr)
{
    if (!s_bus || addr == 0) {
        return false;
    }
    return i2c_master_probe(s_bus, addr, I2C_TIMEOUT_MS) == ESP_OK;
}
