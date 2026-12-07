// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// App manifests and hardware-based filtering. Plain C with no ESP-IDF
// dependency so it runs in host tests.

#pragma once

#include <stdbool.h>
#include <stddef.h>

#include "ismus_hw.h"

typedef struct {
    const char *id;
    const char *name;
    // LVGL symbol string (for example LV_SYMBOL_SETTINGS), may be NULL.
    const char *icon;
    ismus_hw_mask_t required_hw;
    // parent is the LVGL container the app draws into.
    void (*start)(void *parent);
    // Optional; called before the app screen is deleted.
    void (*stop)(void);
} ekoos_app_t;

bool ekoos_app_available(const ekoos_app_t *app, ismus_hw_mask_t present_hw);

// Copies the apps whose required hardware is present into out, keeping
// order. Returns the number of apps written.
size_t ekoos_app_filter(const ekoos_app_t *const *apps, size_t count, ismus_hw_mask_t present_hw,
                        const ekoos_app_t **out, size_t out_capacity);
