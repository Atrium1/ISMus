// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Shared access to the MCP23017 GPIO expander. Pin numbers come from
// ismus_board_t.expander (ISMUS_EXP_GPA/GPB).

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

esp_err_t hal_expander_init(void);

bool hal_expander_present(void);

esp_err_t hal_expander_read(uint16_t *value);

esp_err_t hal_expander_get_pin(uint8_t pin, bool *level);

esp_err_t hal_expander_set_pin(uint8_t pin, bool level);
