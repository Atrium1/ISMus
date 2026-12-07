# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "svc_notify.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_common
    PRIV_REQUIRES ismus_board hal_expander hal_power svc_events svc_settings esp_timer
)
