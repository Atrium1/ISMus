# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later

idf_component_register(
    SRCS "app_main.c" "app_table.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES
        ismus_board
        hal_i2c hal_expander hal_display hal_input hal_spi_bus hal_storage hal_power
        hal_nfc hal_subghz hal_nrf24 hal_lora hal_ir hal_rfid125 hal_gps
        svc_events svc_settings svc_notify svc_eko
        app_registry ui_shell
        about settings files
)
