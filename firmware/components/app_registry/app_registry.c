// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "app_registry.h"

bool ekoos_app_available(const ekoos_app_t *app, ismus_hw_mask_t present_hw)
{
    return app && app->start && (app->required_hw & ~present_hw) == 0;
}

size_t ekoos_app_filter(const ekoos_app_t *const *apps, size_t count, ismus_hw_mask_t present_hw,
                        const ekoos_app_t **out, size_t out_capacity)
{
    size_t written = 0;
    for (size_t i = 0; i < count && written < out_capacity; i++) {
        if (ekoos_app_available(apps[i], present_hw)) {
            out[written++] = apps[i];
        }
    }
    return written;
}
