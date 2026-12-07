// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "app_settings.h"

#include "lvgl.h"
#include "svc_notify.h"
#include "svc_settings.h"

static void status_led_changed(lv_event_t *e)
{
    lv_obj_t *sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    svc_settings_set_u8(SVC_SETTINGS_KEY_STATUS_LED, on);
    svc_notify_status_led(on);
}

static void settings_start(void *parent)
{
    lv_obj_t *row = lv_obj_create(parent);
    lv_obj_remove_style_all(row);
    lv_obj_set_size(row, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    lv_obj_t *label = lv_label_create(row);
    lv_label_set_text(label, "Status LED");

    lv_obj_t *sw = lv_switch_create(row);
    if (svc_settings_get_u8(SVC_SETTINGS_KEY_STATUS_LED, 1)) {
        lv_obj_add_state(sw, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(sw, status_led_changed, LV_EVENT_VALUE_CHANGED, NULL);
}

const ekoos_app_t app_settings = {
    .id = "settings",
    .name = "Settings",
    .icon = LV_SYMBOL_SETTINGS,
    .required_hw = ISMUS_HW_DISPLAY,
    .start = settings_start,
};
