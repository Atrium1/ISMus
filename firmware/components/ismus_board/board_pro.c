// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ismus_board.h"
#include "tdisplay_s3.h"

#define BIT16(n) ((uint16_t)(1u << (n)))

// Expander outputs: GPA5-GPA7, GPB1-GPB5. Everything else is an input.
#define PRO_EXP_OUTPUTS                                                                     \
    (BIT16(ISMUS_EXP_GPA(5)) | BIT16(ISMUS_EXP_GPA(6)) | BIT16(ISMUS_EXP_GPA(7)) |          \
     BIT16(ISMUS_EXP_GPB(1)) | BIT16(ISMUS_EXP_GPB(2)) | BIT16(ISMUS_EXP_GPB(3)) |          \
     BIT16(ISMUS_EXP_GPB(4)) | BIT16(ISMUS_EXP_GPB(5)))

static const ismus_board_t s_board = {
    .name = "ISMus Pro",
    .wired_hw = ISMUS_HW_DISPLAY | ISMUS_HW_INPUT | ISMUS_HW_SD | ISMUS_HW_SUBGHZ_433 |
                ISMUS_HW_SUBGHZ_868 | ISMUS_HW_NFC | ISMUS_HW_RFID125 | ISMUS_HW_IR |
                ISMUS_HW_NRF24 | ISMUS_HW_NRF24_2 | ISMUS_HW_LORA | ISMUS_HW_GPS |
                ISMUS_HW_FUEL_GAUGE | ISMUS_HW_EXPANDER,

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
            .fuel_gauge_addr = 0x36,
        },

    .spi =
        {
            .host = SPI2_HOST,
            .mosi = GPIO_NUM_11,
            .miso = GPIO_NUM_13,
            .sck = GPIO_NUM_12,
            .cs_decoder = true,
            .cs_gpio = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC,
                        GPIO_NUM_NC},
            // 74HC138 A0, A1, A2. Pull-downs keep the decoder on Y0 (idle) at boot.
            .cs_addr = {GPIO_NUM_1, GPIO_NUM_2, GPIO_NUM_10},
            .cs_code =
                {
                    [ISMUS_SPI_DEV_CC1101_1] = 1,
                    [ISMUS_SPI_DEV_CC1101_2] = 2,
                    [ISMUS_SPI_DEV_NRF24_1] = 3,
                    [ISMUS_SPI_DEV_NRF24_2] = 4,
                    [ISMUS_SPI_DEV_SD] = 5,
                    [ISMUS_SPI_DEV_LORA] = 6,
                },
            .cs_idle_code = 0,
            // SD chip select comes from the decoder, not from a GPIO.
            .sd_cs_gpio = GPIO_NUM_NC,
        },

    .expander =
        {
            .input_mask = (uint16_t)~PRO_EXP_OUTPUTS,
            .pullup_mask = (uint16_t)(~PRO_EXP_OUTPUTS & ~BIT16(ISMUS_EXP_GPB(0))),
            // LoRa RST released (high); CE low, mux on X0, GPS and RFID off, LED off.
            .initial_output = BIT16(ISMUS_EXP_GPA(7)),
            .key_pin =
                {
                    [ISMUS_KEY_UP] = ISMUS_EXP_GPA(0),
                    [ISMUS_KEY_DOWN] = ISMUS_EXP_GPA(1),
                    [ISMUS_KEY_LEFT] = ISMUS_EXP_GPA(2),
                    [ISMUS_KEY_RIGHT] = ISMUS_EXP_GPA(3),
                    [ISMUS_KEY_OK] = ISMUS_EXP_GPA(4),
                    [ISMUS_KEY_BACK] = ISMUS_EXP_PIN_NONE,
                },
            .status_led = ISMUS_EXP_GPB(5),
            .nrf24_ce = {ISMUS_EXP_GPA(5), ISMUS_EXP_GPA(6)},
            .lora_rst = ISMUS_EXP_GPA(7),
            .lora_busy = ISMUS_EXP_GPB(0),
            .mux_sel_gdo0 = ISMUS_EXP_GPB(1),
            .mux_sel_uart = ISMUS_EXP_GPB(2),
            .gps_power = ISMUS_EXP_GPB(3),
            .rfid_power = ISMUS_EXP_GPB(4),
        },

    .subghz_gdo0 = GPIO_NUM_21,
    .nrf24_ce_gpio = GPIO_NUM_NC,
    .lora_dio1 = GPIO_NUM_3,
    .uart_rx = GPIO_NUM_16,
    .ir_tx = GPIO_NUM_17,
    .ir_rx = GPIO_NUM_18,
};

const ismus_board_t *ismus_board_get(void)
{
    return &s_board;
}
