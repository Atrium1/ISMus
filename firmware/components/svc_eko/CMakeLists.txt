# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "eko_fsm.c" "svc_eko.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES svc_events hal_display eko_assets esp_timer
)
