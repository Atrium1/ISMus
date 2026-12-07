# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "ui_shell.c"
    INCLUDE_DIRS "include"
    REQUIRES app_registry
    PRIV_REQUIRES ismus_board hal_display hal_input hal_power svc_eko esp_app_format
)
