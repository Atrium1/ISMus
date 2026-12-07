// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ismus_board.h"
#include "tdisplay_s3.h"

static const ismus_board_t s_board = {
    .name = "ISMus One",
    .wired_hw = ISMUS_HW_DISPLAY | ISMUS_HW_INPUT | ISMUS_HW_SD | ISMUS_HW_SUBGHZ_433 |
                ISMUS_HW_NFC | ISMUS_HW_RFID125 | ISMUS_HW_IR | ISMUS_HW_NRF24 |
                ISMUS_HW_EXPANDER,

    .lcd = TDISPLAY_S3_LCD,
    .button_back = TDISPLAY_S3_BUTTON_BACK,
    .button_ok = TDISPLAY_S3_BUTTON_OK,
    .battery = TDISPLAY_S3_BATTERY,

    .i2c =
        {
            .sda = GPIO_NUM_44,
            .scl = GPIO_NUM_43,
            .freq_hz = 100 * 1000,
            .expander_addr = 0x20,
            .pn532_addr = 0x24,
            .fuel_gauge_addr = 0,
        },

    .spi =
        {
            .host = SPI2_HOST,
            .mosi = GPIO_NUM_11,
            .miso = GPIO_NUM_13,
            .sck = GPIO_NUM_12,
            .cs_decoder = false,
            .cs_gpio =
                {
                    [ISMUS_SPI_DEV_CC1101_1] = GPIO_NUM_2,
                    [ISMUS_SPI_DEV_CC1101_2] = GPIO_NUM_NC,
                    [ISMUS_SPI_DEV_NRF24_1] = GPIO_NUM_10,
                    [ISMUS_SPI_DEV_NRF24_2] = GPIO_NUM_NC,
                    // The SD card CS is driven by the sdspi driver itself.
                    [ISMUS_SPI_DEV_SD] = GPIO_NUM_NC,
                    [ISMUS_SPI_DEV_LORA] = GPIO_NUM_NC,
                },
            .cs_addr = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC},
            .sd_cs_gpio = GPIO_NUM_1,
        },

    .expander =
        {
            // GPA0-GPA4 joystick, GPA5 status LED, everything else spare input.
            .input_mask = 0xFFDF,
            .pullup_mask = 0xFFDF,
            .initial_output = 0x0000,
            .key_pin =
                {
                    [ISMUS_KEY_UP] = ISMUS_EXP_GPA(0),
                    [ISMUS_KEY_DOWN] = ISMUS_EXP_GPA(1),
                    [ISMUS_KEY_LEFT] = ISMUS_EXP_GPA(2),
                    [ISMUS_KEY_RIGHT] = ISMUS_EXP_GPA(3),
                    [ISMUS_KEY_OK] = ISMUS_EXP_GPA(4),
                    [ISMUS_KEY_BACK] = ISMUS_EXP_PIN_NONE,
                },
            .status_led = ISMUS_EXP_GPA(5),
            .nrf24_ce = {ISMUS_EXP_PIN_NONE, ISMUS_EXP_PIN_NONE},
            .lora_rst = ISMUS_EXP_PIN_NONE,
            .lora_busy = ISMUS_EXP_PIN_NONE,
            .mux_sel_gdo0 = ISMUS_EXP_PIN_NONE,
            .mux_sel_uart = ISMUS_EXP_PIN_NONE,
            .gps_power = ISMUS_EXP_PIN_NONE,
            .rfid_power = ISMUS_EXP_PIN_NONE,
        },

    .subghz_gdo0 = GPIO_NUM_21,
    .nrf24_ce_gpio = GPIO_NUM_3,
    .lora_dio1 = GPIO_NUM_NC,
    .uart_rx = GPIO_NUM_16,
    .ir_tx = GPIO_NUM_17,
    .ir_rx = GPIO_NUM_18,
};

const ismus_board_t *ismus_board_get(void)
{
    return &s_board;
}
