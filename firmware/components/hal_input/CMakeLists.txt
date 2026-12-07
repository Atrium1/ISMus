# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "hal_input.c"
    INCLUDE_DIRS "include"
    REQUIRES ismus_board
    PRIV_REQUIRES esp_driver_gpio hal_expander
)
