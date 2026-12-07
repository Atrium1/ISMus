// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_spi_bus.h"

#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/semphr.h"

#define MAX_TRANSFER_BYTES 4096

static const char *TAG = "hal_spi_bus";

static const ismus_board_t *s_board;
static SemaphoreHandle_t s_lock;

static void decoder_set(uint8_t code)
{
    for (int bit = 0; bit < 3; bit++) {
        gpio_set_level(s_board->spi.cs_addr[bit], (code >> bit) & 1u);
    }
}

static void deselect_all(void)
{
    if (s_board->spi.cs_decoder) {
        decoder_set(s_board->spi.cs_idle_code);
        return;
    }
    for (int dev = 0; dev < ISMUS_SPI_DEV_COUNT; dev++) {
        if (s_board->spi.cs_gpio[dev] != GPIO_NUM_NC) {
            gpio_set_level(s_board->spi.cs_gpio[dev], 1);
        }
    }
}

static esp_err_t cs_pins_init(void)
{
    uint64_t mask = 0;
    if (s_board->spi.cs_decoder) {
        for (int bit = 0; bit < 3; bit++) {
            mask |= 1ULL << s_board->spi.cs_addr[bit];
        }
    } else {
        for (int dev = 0; dev < ISMUS_SPI_DEV_COUNT; dev++) {
            if (s_board->spi.cs_gpio[dev] != GPIO_NUM_NC) {
                mask |= 1ULL << s_board->spi.cs_gpio[dev];
            }
        }
    }
    if (mask == 0) {
        return ESP_OK;
    }
    gpio_config_t cfg = {
        .pin_bit_mask = mask,
        .mode = GPIO_MODE_OUTPUT,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&cfg), TAG, "cs gpio");
    deselect_all();
    return ESP_OK;
}

esp_err_t hal_spi_bus_init(void)
{
    s_board = ismus_board_get();

    s_lock = xSemaphoreCreateMutex();
    ESP_RETURN_ON_FALSE(s_lock, ESP_ERR_NO_MEM, TAG, "no mem");

    ESP_RETURN_ON_ERROR(cs_pins_init(), TAG, "cs pins");

    spi_bus_config_t bus_cfg = {
        .mosi_io_num = s_board->spi.mosi,
        .miso_io_num = s_board->spi.miso,
        .sclk_io_num = s_board->spi.sck,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = MAX_TRANSFER_BYTES,
    };
    ESP_RETURN_ON_ERROR(spi_bus_initialize(s_board->spi.host, &bus_cfg, SPI_DMA_CH_AUTO), TAG,
                        "bus init");
    ESP_LOGI(TAG, "SPI ready, chip select via %s", s_board->spi.cs_decoder ? "74HC138" : "GPIO");
    return ESP_OK;
}

spi_host_device_t hal_spi_bus_host(void)
{
    return s_board->spi.host;
}

esp_err_t hal_spi_bus_acquire(ismus_spi_dev_t dev, TickType_t timeout)
{
    ESP_RETURN_ON_FALSE(s_lock, ESP_ERR_INVALID_STATE, TAG, "not initialized");
    ESP_RETURN_ON_FALSE(dev < ISMUS_SPI_DEV_COUNT, ESP_ERR_INVALID_ARG, TAG, "bad device");

    if (xSemaphoreTake(s_lock, timeout) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }
    if (s_board->spi.cs_decoder) {
        decoder_set(s_board->spi.cs_code[dev]);
    } else if (s_board->spi.cs_gpio[dev] != GPIO_NUM_NC) {
        gpio_set_level(s_board->spi.cs_gpio[dev], 0);
    }
    return ESP_OK;
}

void hal_spi_bus_release(void)
{
    deselect_all();
    xSemaphoreGive(s_lock);
}
