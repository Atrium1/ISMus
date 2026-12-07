// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "svc_eko.h"

#include "eko_frames.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "hal_display.h"
#include "svc_events.h"

#define TICK_PERIOD_MS 100
#define MAX_WIDGETS 4

_Static_assert(EKO_ANIM_COUNT == EKO_STATE_COUNT, "Eko animations and states are out of sync");

static const char *TAG = "svc_eko";

static portMUX_TYPE s_mux = portMUX_INITIALIZER_UNLOCKED;
static eko_fsm_t s_fsm;
static eko_state_t s_shown = EKO_STATE_IDLE;
static lv_obj_t *s_widgets[MAX_WIDGETS];

static const eko_input_t s_event_to_input[] = {
    [EKO_EVENT_RX_START] = EKO_INPUT_RX_START,
    [EKO_EVENT_RX_STOP] = EKO_INPUT_RX_STOP,
    [EKO_EVENT_TX_START] = EKO_INPUT_TX_START,
    [EKO_EVENT_TX_STOP] = EKO_INPUT_TX_STOP,
    [EKO_EVENT_SUCCESS] = EKO_INPUT_SUCCESS,
    [EKO_EVENT_BATTERY_LOW] = EKO_INPUT_BATTERY_LOW,
    [EKO_EVENT_BATTERY_OK] = EKO_INPUT_BATTERY_OK,
    [EKO_EVENT_GPS_ON] = EKO_INPUT_GPS_ON,
    [EKO_EVENT_GPS_OFF] = EKO_INPUT_GPS_OFF,
};

static uint32_t now_ms(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000);
}

static void on_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    (void)arg;
    (void)base;
    (void)data;
    if (id < 0 || id >= (int32_t)(sizeof(s_event_to_input) / sizeof(s_event_to_input[0]))) {
        return;
    }
    portENTER_CRITICAL(&s_mux);
    eko_fsm_handle(&s_fsm, s_event_to_input[id], now_ms());
    portEXIT_CRITICAL(&s_mux);
}

static void apply_animation(lv_obj_t *widget, eko_state_t state)
{
    const eko_anim_t *anim = &eko_anims[state];
    lv_animimg_set_src(widget, (const void **)anim->frames, anim->count);
    lv_animimg_set_duration(widget, (uint32_t)anim->frame_ms * anim->count);
    lv_animimg_set_repeat_count(widget, LV_ANIM_REPEAT_INFINITE);
    lv_animimg_start(widget);
}

static void tick_cb(lv_timer_t *timer)
{
    (void)timer;
    portENTER_CRITICAL(&s_mux);
    eko_fsm_tick(&s_fsm, now_ms());
    eko_state_t state = eko_fsm_state(&s_fsm);
    portEXIT_CRITICAL(&s_mux);

    if (state == s_shown) {
        return;
    }
    ESP_LOGD(TAG, "state %s -> %s", eko_state_name(s_shown), eko_state_name(state));
    s_shown = state;
    for (int i = 0; i < MAX_WIDGETS; i++) {
        if (s_widgets[i]) {
            apply_animation(s_widgets[i], state);
        }
    }
}

static void widget_deleted(lv_event_t *e)
{
    lv_obj_t *widget = lv_event_get_target(e);
    for (int i = 0; i < MAX_WIDGETS; i++) {
        if (s_widgets[i] == widget) {
            s_widgets[i] = NULL;
        }
    }
}

esp_err_t svc_eko_init(void)
{
    eko_fsm_init(&s_fsm);
    ESP_RETURN_ON_ERROR(
        esp_event_handler_register(EKO_EVENTS, ESP_EVENT_ANY_ID, on_event, NULL), TAG,
        "event handler");

    ESP_RETURN_ON_FALSE(hal_display_lock(1000), ESP_ERR_TIMEOUT, TAG, "display lock");
    lv_timer_t *timer = lv_timer_create(tick_cb, TICK_PERIOD_MS, NULL);
    hal_display_unlock();
    ESP_RETURN_ON_FALSE(timer, ESP_ERR_NO_MEM, TAG, "timer");
    return ESP_OK;
}

lv_obj_t *svc_eko_create_widget(lv_obj_t *parent)
{
    lv_obj_t *widget = lv_animimg_create(parent);
    lv_obj_set_size(widget, EKO_FRAME_WIDTH, EKO_FRAME_HEIGHT);
    apply_animation(widget, s_shown);

    for (int i = 0; i < MAX_WIDGETS; i++) {
        if (!s_widgets[i]) {
            s_widgets[i] = widget;
            lv_obj_add_event_cb(widget, widget_deleted, LV_EVENT_DELETE, NULL);
            break;
        }
    }
    return widget;
}

eko_state_t svc_eko_state(void)
{
    return s_shown;
}
