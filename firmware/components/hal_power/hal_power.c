// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_power.h"

#include "drv_max17048.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_check.h"
#include "esp_log.h"
#include "hal_i2c.h"
#include "ismus_board.h"

#define EMPTY_MV 3300
#define FULL_MV 4200

static const char *TAG = "hal_power";

static adc_oneshot_unit_handle_t s_adc;
static adc_cali_handle_t s_cali;
static adc_channel_t s_channel;
static uint8_t s_divider = 1;
static i2c_master_dev_handle_t s_gauge;

static esp_err_t adc_init(const ismus_board_t *board)
{
    adc_unit_t unit;
    ESP_RETURN_ON_ERROR(adc_oneshot_io_to_channel(board->battery.gpio, &unit, &s_channel), TAG,
                        "io to channel");

    adc_oneshot_unit_init_cfg_t unit_cfg = {.unit_id = unit};
    ESP_RETURN_ON_ERROR(adc_oneshot_new_unit(&unit_cfg, &s_adc), TAG, "unit");

    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_RETURN_ON_ERROR(adc_oneshot_config_channel(s_adc, s_channel, &chan_cfg), TAG, "channel");

    adc_cali_curve_fitting_config_t cali_cfg = {
        .unit_id = unit,
        .chan = s_channel,
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    if (adc_cali_create_scheme_curve_fitting(&cali_cfg, &s_cali) != ESP_OK) {
        ESP_LOGW(TAG, "ADC calibration unavailable, battery voltage will be rough");
        s_cali = NULL;
    }
    s_divider = board->battery.divider ? board->battery.divider : 1;
    return ESP_OK;
}

esp_err_t hal_power_init(void)
{
    const ismus_board_t *board = ismus_board_get();

    ESP_RETURN_ON_ERROR(adc_init(board), TAG, "adc");

    if ((board->wired_hw & ISMUS_HW_FUEL_GAUGE) && hal_i2c_probe(board->i2c.fuel_gauge_addr)) {
        ESP_RETURN_ON_ERROR(hal_i2c_add_device(board->i2c.fuel_gauge_addr, &s_gauge), TAG,
                            "fuel gauge");
        ESP_LOGI(TAG, "MAX17048 fuel gauge found");
    }
    return ESP_OK;
}

bool hal_power_has_fuel_gauge(void)
{
    return s_gauge != NULL;
}

esp_err_t hal_power_battery_mv(uint32_t *millivolts)
{
    if (s_gauge) {
        return drv_max17048_read_mv(s_gauge, millivolts);
    }
    ESP_RETURN_ON_FALSE(s_adc, ESP_ERR_INVALID_STATE, TAG, "not initialized");

    int mv = 0;
    if (s_cali) {
        ESP_RETURN_ON_ERROR(adc_oneshot_get_calibrated_result(s_adc, s_cali, s_channel, &mv), TAG,
                            "read");
    } else {
        int raw = 0;
        ESP_RETURN_ON_ERROR(adc_oneshot_read(s_adc, s_channel, &raw), TAG, "read");
        mv = raw * 3100 / 4095;
    }
    *millivolts = (uint32_t)mv * s_divider;
    return ESP_OK;
}

esp_err_t hal_power_battery_percent(uint8_t *percent)
{
    if (s_gauge) {
        return drv_max17048_read_percent(s_gauge, percent);
    }
    uint32_t mv;
    ESP_RETURN_ON_ERROR(hal_power_battery_mv(&mv), TAG, "mv");
    if (mv <= EMPTY_MV) {
        *percent = 0;
    } else if (mv >= FULL_MV) {
        *percent = 100;
    } else {
        *percent = (uint8_t)((mv - EMPTY_MV) * 100 / (FULL_MV - EMPTY_MV));
    }
    return ESP_OK;
}
