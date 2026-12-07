// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "svc_notify.h"

#include "esp_check.h"
#include "esp_timer.h"
#include "hal_expander.h"
#include "hal_power.h"
#include "ismus_board.h"
#include "svc_events.h"
#include "svc_settings.h"

#define BATTERY_CHECK_PERIOD_US (10 * 1000 * 1000)
#define BATTERY_HYSTERESIS_PERCENT 5

static const char *TAG = "svc_notify";

static esp_timer_handle_t s_battery_timer;
static bool s_battery_low;

static void battery_check(void *arg)
{
    (void)arg;
    uint8_t percent;
    if (hal_power_battery_percent(&percent) != ESP_OK) {
        return;
    }
    if (!s_battery_low && percent <= HAL_POWER_LOW_PERCENT) {
        s_battery_low = true;
        svc_events_post(EKO_EVENT_BATTERY_LOW);
    } else if (s_battery_low && percent > HAL_POWER_LOW_PERCENT + BATTERY_HYSTERESIS_PERCENT) {
        s_battery_low = false;
        svc_events_post(EKO_EVENT_BATTERY_OK);
    }
}

esp_err_t svc_notify_init(void)
{
    svc_notify_status_led(svc_settings_get_u8(SVC_SETTINGS_KEY_STATUS_LED, 1) != 0);

    const esp_timer_create_args_t args = {
        .callback = battery_check,
        .name = "battery",
    };
    ESP_RETURN_ON_ERROR(esp_timer_create(&args, &s_battery_timer), TAG, "timer");
    ESP_RETURN_ON_ERROR(esp_timer_start_periodic(s_battery_timer, BATTERY_CHECK_PERIOD_US), TAG,
                        "start");
    battery_check(NULL);
    return ESP_OK;
}

void svc_notify_status_led(bool on)
{
    if (hal_expander_present()) {
        hal_expander_set_pin(ismus_board_get()->expander.status_led, on);
    }
}
