# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

if(CONFIG_ISMUS_BOARD_PRO)
    set(board_src "board_pro.c")
else()
    set(board_src "board_one.c")
endif()

idf_component_register(
    SRCS ${board_src}
    INCLUDE_DIRS "include"
    REQUIRES esp_driver_gpio esp_driver_spi
)
