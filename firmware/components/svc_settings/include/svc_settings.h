// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Persistent settings in NVS (namespace "ekoos"). Keys are at most 15
// characters.

#pragma once

#include <stdint.h>

#include "esp_err.h"

#define SVC_SETTINGS_KEY_STATUS_LED "status_led"

esp_err_t svc_settings_init(void);

// Returns def when the key has never been written.
uint8_t svc_settings_get_u8(const char *key, uint8_t def);

esp_err_t svc_settings_set_u8(const char *key, uint8_t value);
