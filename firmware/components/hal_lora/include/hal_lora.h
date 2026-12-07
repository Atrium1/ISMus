// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// SX1262 LoRa radio (ISMus Pro only). Stub until Phase 6.

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

esp_err_t hal_lora_init(void);

bool hal_lora_present(void);

esp_err_t hal_lora_send(const uint8_t *data, size_t len);
