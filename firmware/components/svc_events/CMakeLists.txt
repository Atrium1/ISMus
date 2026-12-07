# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "svc_events.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_event
)
