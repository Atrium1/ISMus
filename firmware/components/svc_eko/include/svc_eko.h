// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Eko animation service. Listens to EKO_EVENTS, runs eko_fsm and swaps the
// animation of every Eko widget when the state changes.

#pragma once

#include "eko_fsm.h"
#include "esp_err.h"
#include "lvgl.h"

esp_err_t svc_eko_init(void);

// Creates an Eko widget that follows the current state. Call with the
// display lock held.
lv_obj_t *svc_eko_create_widget(lv_obj_t *parent);

eko_state_t svc_eko_state(void);
