// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "svc_events.h"

#include "freertos/FreeRTOS.h"

ESP_EVENT_DEFINE_BASE(EKO_EVENTS);

esp_err_t svc_events_init(void)
{
    esp_err_t err = esp_event_loop_create_default();
    return err == ESP_ERR_INVALID_STATE ? ESP_OK : err;
}

esp_err_t svc_events_post(eko_event_id_t id)
{
    return esp_event_post(EKO_EVENTS, id, NULL, 0, pdMS_TO_TICKS(10));
}
