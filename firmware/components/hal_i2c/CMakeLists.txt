# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "hal_i2c.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_driver_i2c ismus_board
    PRIV_REQUIRES esp_driver_gpio esp_rom
)
