// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ui_shell.h"

#include <stdio.h>

#include "esp_app_desc.h"
#include "esp_check.h"
#include "esp_log.h"
#include "hal_display.h"
#include "hal_input.h"
#include "hal_power.h"
#include "ismus_board.h"
#include "svc_eko.h"

#define BOOT_SCREEN_MS 1500
#define BATTERY_REFRESH_MS 5000
#define MAX_APPS 16
#define ACCENT_HEX 0x8E44AD
#define SECONDARY_HEX 0x2ECC71

static const char *TAG = "ui_shell";

static const ekoos_app_t *s_apps[MAX_APPS];
static size_t s_app_count;
static size_t s_selected;
static ismus_hw_mask_t s_present_hw;
static lv_group_t *s_group;
static const ekoos_app_t *s_running;
static lv_obj_t *s_battery_label;

static void show_menu(void);

lv_color_t ui_shell_accent(void)
{
    return lv_color_hex(ACCENT_HEX);
}

ismus_hw_mask_t ui_shell_present_hw(void)
{
    return s_present_hw;
}

static lv_obj_t *new_screen(lv_flex_flow_t flow)
{
    lv_group_remove_all_objs(s_group);
    lv_obj_t *screen = lv_obj_create(NULL);
    lv_obj_set_flex_flow(screen, flow);
    lv_obj_set_style_pad_all(screen, 6, 0);
    lv_obj_set_style_pad_gap(screen, 6, 0);
    return screen;
}

static void load_screen(lv_obj_t *screen)
{
    lv_screen_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 150, 0, true);
}

static void close_app(void *arg)
{
    (void)arg;
    if (!s_running) {
        return;
    }
    if (s_running->stop) {
        s_running->stop();
    }
    s_running = NULL;
    show_menu();
}

static uint32_t map_key(ismus_key_t key)
{
    switch (key) {
    case ISMUS_KEY_UP:
        return LV_KEY_PREV;
    case ISMUS_KEY_DOWN:
        return LV_KEY_NEXT;
    case ISMUS_KEY_LEFT:
        return LV_KEY_LEFT;
    case ISMUS_KEY_RIGHT:
        return LV_KEY_RIGHT;
    case ISMUS_KEY_OK:
        return LV_KEY_ENTER;
    default:
        return LV_KEY_ESC;
    }
}

static void keypad_read(lv_indev_t *indev, lv_indev_data_t *data)
{
    (void)indev;
    static uint32_t last_key = LV_KEY_ENTER;
    static lv_indev_state_t last_state = LV_INDEV_STATE_RELEASED;

    hal_input_event_t event;
    if (hal_input_next_event(&event, 0)) {
        data->continue_reading = true;
        if (event.key == ISMUS_KEY_BACK && s_running) {
            if (event.pressed) {
                lv_async_call(close_app, NULL);
            }
        } else {
            last_key = map_key(event.key);
            last_state = event.pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
        }
    }
    data->key = last_key;
    data->state = last_state;
}

static void update_battery(lv_timer_t *timer)
{
    (void)timer;
    if (!s_battery_label) {
        return;
    }
    uint8_t percent;
    if (hal_power_battery_percent(&percent) != ESP_OK) {
        lv_label_set_text(s_battery_label, LV_SYMBOL_BATTERY_EMPTY " ?");
        return;
    }
    const char *symbol = percent > 80   ? LV_SYMBOL_BATTERY_FULL
                         : percent > 55 ? LV_SYMBOL_BATTERY_3
                         : percent > 30 ? LV_SYMBOL_BATTERY_2
                         : percent > 15 ? LV_SYMBOL_BATTERY_1
                                        : LV_SYMBOL_BATTERY_EMPTY;
    lv_label_set_text_fmt(s_battery_label, "%s %u%%", symbol, percent);
}

static void battery_label_deleted(lv_event_t *e)
{
    (void)e;
    s_battery_label = NULL;
}

static void app_clicked(lv_event_t *e)
{
    const ekoos_app_t *app = lv_event_get_user_data(e);
    for (size_t i = 0; i < s_app_count; i++) {
        if (s_apps[i] == app) {
            s_selected = i;
        }
    }

    lv_obj_t *screen = new_screen(LV_FLEX_FLOW_COLUMN);
    lv_obj_t *header = lv_label_create(screen);
    lv_label_set_text_fmt(header, "%s  %s", app->icon ? app->icon : "", app->name);
    lv_obj_set_style_text_color(header, ui_shell_accent(), 0);

    lv_obj_t *body = lv_obj_create(screen);
    lv_obj_set_width(body, LV_PCT(100));
    lv_obj_set_flex_grow(body, 1);
    lv_obj_set_style_pad_all(body, 4, 0);

    s_running = app;
    app->start(body);
    load_screen(screen);
}

static void show_menu(void)
{
    lv_obj_t *screen = new_screen(LV_FLEX_FLOW_ROW);

    lv_obj_t *side = lv_obj_create(screen);
    lv_obj_remove_style_all(side);
    lv_obj_set_size(side, LV_SIZE_CONTENT, LV_PCT(100));
    lv_obj_set_flex_flow(side, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(side, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_gap(side, 8, 0);
    svc_eko_create_widget(side);
    s_battery_label = lv_label_create(side);
    lv_obj_add_event_cb(s_battery_label, battery_label_deleted, LV_EVENT_DELETE, NULL);
    update_battery(NULL);

    lv_obj_t *list = lv_list_create(screen);
    lv_obj_set_height(list, LV_PCT(100));
    lv_obj_set_flex_grow(list, 1);

    lv_obj_t *selected = NULL;
    for (size_t i = 0; i < s_app_count; i++) {
        lv_obj_t *button = lv_list_add_button(list, s_apps[i]->icon, s_apps[i]->name);
        lv_obj_add_event_cb(button, app_clicked, LV_EVENT_CLICKED, (void *)s_apps[i]);
        if (i == s_selected) {
            selected = button;
        }
    }
    if (s_app_count == 0) {
        lv_list_add_text(list, "No apps for this hardware");
    }
    if (selected) {
        lv_group_focus_obj(selected);
    }
    load_screen(screen);
}

static void boot_done(lv_timer_t *timer)
{
    (void)timer;
    show_menu();
}

static void show_boot(void)
{
    lv_obj_t *screen = new_screen(LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(screen, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);

    lv_obj_t *title = lv_label_create(screen);
    lv_label_set_text(title, "ISMus");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
    lv_obj_set_style_text_color(title, ui_shell_accent(), 0);

    svc_eko_create_widget(screen);

    lv_obj_t *version = lv_label_create(screen);
    lv_label_set_text_fmt(version, "EkoOS %s - %s", esp_app_get_description()->version,
                          ismus_board_get()->name);

    lv_screen_load(screen);
    lv_timer_t *timer = lv_timer_create(boot_done, BOOT_SCREEN_MS, NULL);
    lv_timer_set_repeat_count(timer, 1);
}

esp_err_t ui_shell_start(const ekoos_app_t *const *apps, size_t count, ismus_hw_mask_t present_hw)
{
    s_present_hw = present_hw;
    s_app_count = ekoos_app_filter(apps, count, present_hw, s_apps, MAX_APPS);
    ESP_LOGI(TAG, "%u of %u apps available", (unsigned)s_app_count, (unsigned)count);

    ESP_RETURN_ON_FALSE(hal_display_lock(1000), ESP_ERR_TIMEOUT, TAG, "display lock");

    lv_display_t *display = hal_display_get();
    lv_theme_t *theme = lv_theme_default_init(display, lv_color_hex(ACCENT_HEX),
                                              lv_color_hex(SECONDARY_HEX), true,
                                              &lv_font_montserrat_14);
    lv_display_set_theme(display, theme);

    s_group = lv_group_create();
    lv_group_set_default(s_group);
    lv_indev_t *keypad = lv_indev_create();
    lv_indev_set_type(keypad, LV_INDEV_TYPE_KEYPAD);
    lv_indev_set_read_cb(keypad, keypad_read);
    lv_indev_set_group(keypad, s_group);

    lv_timer_create(update_battery, BATTERY_REFRESH_MS, NULL);
    show_boot();

    hal_display_unlock();
    return ESP_OK;
}
