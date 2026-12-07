// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Menu order. New apps are added here and in main/CMakeLists.txt.

#include "app_table.h"

#include "app_about.h"
#include "app_files.h"
#include "app_settings.h"

const ekoos_app_t *const ekoos_apps[] = {
    &app_files,
    &app_settings,
    &app_about,
};

const size_t ekoos_app_count = sizeof(ekoos_apps) / sizeof(ekoos_apps[0]);
