// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Single source of truth for ISMus pin maps. Must match docs/pinout.md.

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "driver/gpio.h"
#include "driver/spi_common.h"
#include "ismus_hw.h"

typedef enum {
    ISMUS_SPI_DEV_CC1101_1,
    ISMUS_SPI_DEV_CC1101_2,
    ISMUS_SPI_DEV_NRF24_1,
    ISMUS_SPI_DEV_NRF24_2,
    ISMUS_SPI_DEV_SD,
    ISMUS_SPI_DEV_LORA,
    ISMUS_SPI_DEV_COUNT,
} ismus_spi_dev_t;

// MCP23017 pins are numbered 0-7 for GPA0-GPA7 and 8-15 for GPB0-GPB7.
#define ISMUS_EXP_PIN_NONE 0xFF
#define ISMUS_EXP_GPA(n) ((uint8_t)(n))
#define ISMUS_EXP_GPB(n) ((uint8_t)(8 + (n)))

typedef enum {
    ISMUS_KEY_UP,
    ISMUS_KEY_DOWN,
    ISMUS_KEY_LEFT,
    ISMUS_KEY_RIGHT,
    ISMUS_KEY_OK,
    ISMUS_KEY_BACK,
    ISMUS_KEY_COUNT,
} ismus_key_t;

typedef struct {
    const char *name;
    ismus_hw_mask_t wired_hw;

    struct {
        gpio_num_t data[8];
        gpio_num_t wr, rd, dc, cs, rst, backlight, power_on;
        uint16_t h_res, v_res;
        uint16_t gap_x, gap_y;
        uint32_t pclk_hz;
    } lcd;

    gpio_num_t button_back;
    gpio_num_t button_ok;

    struct {
        gpio_num_t gpio;
        uint8_t divider;
    } battery;

    struct {
        gpio_num_t sda, scl;
        uint32_t freq_hz;
        uint8_t expander_addr;
        uint8_t pn532_addr;
        uint8_t fuel_gauge_addr;
    } i2c;

    struct {
        spi_host_device_t host;
        gpio_num_t mosi, miso, sck;
        bool cs_decoder;
        gpio_num_t cs_gpio[ISMUS_SPI_DEV_COUNT];
        gpio_num_t cs_addr[3];
        uint8_t cs_code[ISMUS_SPI_DEV_COUNT];
        uint8_t cs_idle_code;
        gpio_num_t sd_cs_gpio;
    } spi;

    struct {
        uint16_t input_mask;
        uint16_t pullup_mask;
        uint16_t initial_output;
        uint8_t key_pin[ISMUS_KEY_COUNT];
        uint8_t status_led;
        uint8_t nrf24_ce[2];
        uint8_t lora_rst, lora_busy;
        uint8_t mux_sel_gdo0, mux_sel_uart;
        uint8_t gps_power, rfid_power;
    } expander;

    gpio_num_t subghz_gdo0;
    gpio_num_t nrf24_ce_gpio;
    gpio_num_t lora_dio1;
    gpio_num_t uart_rx;
    gpio_num_t ir_tx;
    gpio_num_t ir_rx;
} ismus_board_t;

const ismus_board_t *ismus_board_get(void);
