# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "hal_power.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES ismus_board esp_adc hal_i2c drv_max17048
)
