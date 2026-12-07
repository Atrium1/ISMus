// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// System-wide event bus on the default esp_event loop. Apps and HAL code
// post these events; svc_eko turns them into Eko animations.

#pragma once

#include <stdint.h>

#include "esp_err.h"
#include "esp_event.h"

ESP_EVENT_DECLARE_BASE(EKO_EVENTS);

typedef enum {
    EKO_EVENT_RX_START,
    EKO_EVENT_RX_STOP,
    EKO_EVENT_TX_START,
    EKO_EVENT_TX_STOP,
    EKO_EVENT_SUCCESS,
    EKO_EVENT_BATTERY_LOW,
    EKO_EVENT_BATTERY_OK,
    EKO_EVENT_GPS_ON,
    EKO_EVENT_GPS_OFF,
} eko_event_id_t;

esp_err_t svc_events_init(void);

esp_err_t svc_events_post(eko_event_id_t id);
