// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// User notifications: the status LED on the expander and a battery watcher
// that posts EKO_EVENT_BATTERY_LOW / EKO_EVENT_BATTERY_OK.

#pragma once

#include <stdbool.h>

#include "esp_err.h"

esp_err_t svc_notify_init(void);

void svc_notify_status_led(bool on);
