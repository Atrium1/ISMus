// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "hal_input.h"

#include <stdatomic.h>

#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "hal_expander.h"

#define POLL_PERIOD_MS 20
#define EVENT_QUEUE_LEN 16

static const char *TAG = "hal_input";

static QueueHandle_t s_events;
static _Atomic uint32_t s_state;

static uint32_t read_raw(const ismus_board_t *board)
{
    uint32_t pressed = 0;

    if (gpio_get_level(board->button_back) == 0) {
        pressed |= 1u << ISMUS_KEY_BACK;
    }
    if (gpio_get_level(board->button_ok) == 0) {
        pressed |= 1u << ISMUS_KEY_OK;
    }

    uint16_t exp;
    if (hal_expander_present() && hal_expander_read(&exp) == ESP_OK) {
        for (int key = 0; key < ISMUS_KEY_COUNT; key++) {
            uint8_t pin = board->expander.key_pin[key];
            if (pin != ISMUS_EXP_PIN_NONE && ((exp >> pin) & 1u) == 0) {
                pressed |= 1u << key;
            }
        }
    }
    return pressed;
}

static void input_task(void *arg)
{
    const ismus_board_t *board = arg;
    uint32_t last_raw = 0;
    uint32_t stable = 0;

    for (;;) {
        uint32_t raw = read_raw(board);
        // Accept a change only after two identical polls.
        if (raw == last_raw && raw != stable) {
            uint32_t changed = raw ^ stable;
            for (int key = 0; key < ISMUS_KEY_COUNT; key++) {
                if (changed & (1u << key)) {
                    hal_input_event_t ev = {.key = key, .pressed = (raw >> key) & 1u};
                    xQueueSend(s_events, &ev, 0);
                }
            }
            stable = raw;
            atomic_store(&s_state, stable);
        }
        last_raw = raw;
        vTaskDelay(pdMS_TO_TICKS(POLL_PERIOD_MS));
    }
}

esp_err_t hal_input_init(void)
{
    const ismus_board_t *board = ismus_board_get();

    gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << board->button_back) | (1ULL << board->button_ok),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&cfg), TAG, "gpio");

    s_events = xQueueCreate(EVENT_QUEUE_LEN, sizeof(hal_input_event_t));
    ESP_RETURN_ON_FALSE(s_events, ESP_ERR_NO_MEM, TAG, "queue");

    BaseType_t ok = xTaskCreate(input_task, "input", 3072, (void *)board, 5, NULL);
    ESP_RETURN_ON_FALSE(ok == pdPASS, ESP_ERR_NO_MEM, TAG, "task");

    if (!hal_expander_present()) {
        ESP_LOGW(TAG, "no expander, joystick disabled; using onboard buttons only");
    }
    return ESP_OK;
}

uint32_t hal_input_state(void)
{
    return atomic_load(&s_state);
}

bool hal_input_next_event(hal_input_event_t *event, TickType_t wait)
{
    return s_events && xQueueReceive(s_events, event, wait) == pdTRUE;
}
