# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "hal_storage.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES ismus_board hal_spi_bus fatfs sdmmc esp_driver_sdspi
)
