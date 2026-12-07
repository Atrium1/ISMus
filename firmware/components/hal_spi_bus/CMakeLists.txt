# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "hal_spi_bus.c"
    INCLUDE_DIRS "include"
    REQUIRES ismus_board esp_driver_spi
    PRIV_REQUIRES esp_driver_gpio
)
