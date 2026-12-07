// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Eko state machine. Plain C with no ESP-IDF dependency so it runs in host
// tests. Priority when several conditions hold:
// TX > RX > SUCCESS > LOW_BATTERY > GPS > IDLE.

#pragma once

#include <stdbool.h>
#include <stdint.h>

// Order must match the animation order in assets/eko/src/animations.json.
typedef enum {
    EKO_STATE_IDLE,
    EKO_STATE_RX,
    EKO_STATE_TX,
    EKO_STATE_SUCCESS,
    EKO_STATE_LOW_BATTERY,
    EKO_STATE_GPS,
    EKO_STATE_COUNT,
} eko_state_t;

typedef enum {
    EKO_INPUT_RX_START,
    EKO_INPUT_RX_STOP,
    EKO_INPUT_TX_START,
    EKO_INPUT_TX_STOP,
    EKO_INPUT_SUCCESS,
    EKO_INPUT_BATTERY_LOW,
    EKO_INPUT_BATTERY_OK,
    EKO_INPUT_GPS_ON,
    EKO_INPUT_GPS_OFF,
} eko_input_t;

#define EKO_SUCCESS_DURATION_MS 1500u

typedef struct {
    bool rx;
    bool tx;
    bool low_battery;
    bool gps;
    bool success;
    uint32_t success_until_ms;
} eko_fsm_t;

void eko_fsm_init(eko_fsm_t *fsm);

void eko_fsm_handle(eko_fsm_t *fsm, eko_input_t input, uint32_t now_ms);

// Expires the transient SUCCESS state.
void eko_fsm_tick(eko_fsm_t *fsm, uint32_t now_ms);

eko_state_t eko_fsm_state(const eko_fsm_t *fsm);

const char *eko_state_name(eko_state_t state);
