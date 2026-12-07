# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "app_about.c"
    INCLUDE_DIRS "include"
    REQUIRES app_registry
    PRIV_REQUIRES ui_shell ismus_board esp_app_format
)
