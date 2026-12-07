// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "app_table.h"
#include "esp_log.h"
#include "hal_display.h"
#include "hal_expander.h"
#include "hal_gps.h"
#include "hal_i2c.h"
#include "hal_input.h"
#include "hal_ir.h"
#include "hal_lora.h"
#include "hal_nfc.h"
#include "hal_nrf24.h"
#include "hal_power.h"
#include "hal_rfid125.h"
#include "hal_spi_bus.h"
#include "hal_storage.h"
#include "hal_subghz.h"
#include "ismus_board.h"
#include "svc_eko.h"
#include "svc_events.h"
#include "svc_notify.h"
#include "svc_settings.h"
#include "ui_shell.h"

static const char *TAG = "ekoos";

// Optional peripherals may be missing; a failed init only hides their apps.
static void try_init(const char *name, esp_err_t (*init)(void))
{
    esp_err_t err = init();
    if (err != ESP_OK && err != ESP_ERR_NOT_SUPPORTED) {
        ESP_LOGW(TAG, "%s: %s", name, esp_err_to_name(err));
    }
}

static ismus_hw_mask_t detect_hardware(void)
{
    ismus_hw_mask_t hw = ISMUS_HW_DISPLAY | ISMUS_HW_INPUT;
    if (hal_expander_present()) {
        hw |= ISMUS_HW_EXPANDER;
    }
    if (hal_storage_mounted()) {
        hw |= ISMUS_HW_SD;
    }
    if (hal_power_has_fuel_gauge()) {
        hw |= ISMUS_HW_FUEL_GAUGE;
    }
    if (hal_nfc_present()) {
        hw |= ISMUS_HW_NFC;
    }
    if (hal_subghz_present(HAL_SUBGHZ_RADIO_433)) {
        hw |= ISMUS_HW_SUBGHZ_433;
    }
    if (hal_subghz_present(HAL_SUBGHZ_RADIO_868)) {
        hw |= ISMUS_HW_SUBGHZ_868;
    }
    if (hal_nrf24_present(0)) {
        hw |= ISMUS_HW_NRF24;
    }
    if (hal_nrf24_present(1)) {
        hw |= ISMUS_HW_NRF24_2;
    }
    if (hal_lora_present()) {
        hw |= ISMUS_HW_LORA;
    }
    if (hal_ir_present()) {
        hw |= ISMUS_HW_IR;
    }
    if (hal_rfid125_present()) {
        hw |= ISMUS_HW_RFID125;
    }
    if (hal_gps_present()) {
        hw |= ISMUS_HW_GPS;
    }
    return hw & ismus_board_get()->wired_hw;
}

void app_main(void)
{
    const ismus_board_t *board = ismus_board_get();
    ESP_LOGI(TAG, "EkoOS starting on %s", board->name);

    ESP_ERROR_CHECK(svc_settings_init());
    ESP_ERROR_CHECK(svc_events_init());
    ESP_ERROR_CHECK(hal_display_init());

    try_init("i2c", hal_i2c_init);
    try_init("expander", hal_expander_init);
    ESP_ERROR_CHECK(hal_input_init());
    try_init("power", hal_power_init);
    try_init("spi", hal_spi_bus_init);
    try_init("storage", hal_storage_init);
    try_init("nfc", hal_nfc_init);
    try_init("subghz", hal_subghz_init);
    try_init("nrf24", hal_nrf24_init);
    try_init("lora", hal_lora_init);
    try_init("ir", hal_ir_init);
    try_init("rfid125", hal_rfid125_init);
    try_init("gps", hal_gps_init);

    ismus_hw_mask_t hw = detect_hardware();
    ESP_LOGI(TAG, "hardware mask 0x%08lx (wired 0x%08lx)", (unsigned long)hw,
             (unsigned long)board->wired_hw);

    ESP_ERROR_CHECK(svc_eko_init());
    try_init("notify", svc_notify_init);
    ESP_ERROR_CHECK(ui_shell_start(ekoos_apps, ekoos_app_count, hw));
}
