// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// microSD card on the shared SPI bus, mounted at HAL_STORAGE_ROOT. All
// access must go through this API so the SPI bus lock is respected.

#pragma once

#include <stdbool.h>

#include "esp_err.h"

#define HAL_STORAGE_ROOT "/sdcard"

typedef bool (*hal_storage_entry_cb_t)(const char *name, bool is_dir, void *ctx);

esp_err_t hal_storage_init(void);

bool hal_storage_mounted(void);

// Calls cb for every entry in path (relative to HAL_STORAGE_ROOT) until cb
// returns false.
esp_err_t hal_storage_list(const char *path, hal_storage_entry_cb_t cb, void *ctx);
