# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "drv_mcp23017.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_driver_i2c
)
