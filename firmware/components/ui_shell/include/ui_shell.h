// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Boot screen, main menu and app switching. Back (ESC) inside an app always
// returns to the menu.

#pragma once

#include <stddef.h>

#include "app_registry.h"
#include "esp_err.h"
#include "lvgl.h"

esp_err_t ui_shell_start(const ekoos_app_t *const *apps, size_t count, ismus_hw_mask_t present_hw);

ismus_hw_mask_t ui_shell_present_hw(void);

// Accent colour shared by the shell and apps.
lv_color_t ui_shell_accent(void);
