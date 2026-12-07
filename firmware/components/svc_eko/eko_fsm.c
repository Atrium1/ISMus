// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "eko_fsm.h"

#include <string.h>

void eko_fsm_init(eko_fsm_t *fsm)
{
    memset(fsm, 0, sizeof(*fsm));
}

void eko_fsm_handle(eko_fsm_t *fsm, eko_input_t input, uint32_t now_ms)
{
    switch (input) {
    case EKO_INPUT_RX_START:
        fsm->rx = true;
        break;
    case EKO_INPUT_RX_STOP:
        fsm->rx = false;
        break;
    case EKO_INPUT_TX_START:
        fsm->tx = true;
        break;
    case EKO_INPUT_TX_STOP:
        fsm->tx = false;
        break;
    case EKO_INPUT_SUCCESS:
        fsm->success = true;
        fsm->success_until_ms = now_ms + EKO_SUCCESS_DURATION_MS;
        break;
    case EKO_INPUT_BATTERY_LOW:
        fsm->low_battery = true;
        break;
    case EKO_INPUT_BATTERY_OK:
        fsm->low_battery = false;
        break;
    case EKO_INPUT_GPS_ON:
        fsm->gps = true;
        break;
    case EKO_INPUT_GPS_OFF:
        fsm->gps = false;
        break;
    }
}

void eko_fsm_tick(eko_fsm_t *fsm, uint32_t now_ms)
{
    // Signed difference keeps this correct across uint32 wrap-around.
    if (fsm->success && (int32_t)(now_ms - fsm->success_until_ms) >= 0) {
        fsm->success = false;
    }
}

eko_state_t eko_fsm_state(const eko_fsm_t *fsm)
{
    if (fsm->tx) {
        return EKO_STATE_TX;
    }
    if (fsm->rx) {
        return EKO_STATE_RX;
    }
    if (fsm->success) {
        return EKO_STATE_SUCCESS;
    }
    if (fsm->low_battery) {
        return EKO_STATE_LOW_BATTERY;
    }
    if (fsm->gps) {
        return EKO_STATE_GPS;
    }
    return EKO_STATE_IDLE;
}

const char *eko_state_name(eko_state_t state)
{
    static const char *const names[EKO_STATE_COUNT] = {
        [EKO_STATE_IDLE] = "idle",
        [EKO_STATE_RX] = "rx",
        [EKO_STATE_TX] = "tx",
        [EKO_STATE_SUCCESS] = "success",
        [EKO_STATE_LOW_BATTERY] = "low_battery",
        [EKO_STATE_GPS] = "gps",
    };
    return state < EKO_STATE_COUNT ? names[state] : "unknown";
}
