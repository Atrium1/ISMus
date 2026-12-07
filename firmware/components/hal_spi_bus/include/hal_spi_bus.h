// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Shared SPI bus and chip-select manager. On ISMus One each device has its
// own CS GPIO; on ISMus Pro the CS lines come from a 74HC138 decoder, so only
// one device can be selected at a time. Every SPI user, including the SD card
// layer, must hold the bus between acquire and release.

#pragma once

#include "driver/spi_master.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "ismus_board.h"

esp_err_t hal_spi_bus_init(void);

spi_host_device_t hal_spi_bus_host(void);

// Locks the bus and asserts the device's chip select.
esp_err_t hal_spi_bus_acquire(ismus_spi_dev_t dev, TickType_t timeout);

// Deasserts every chip select and unlocks the bus.
void hal_spi_bus_release(void);
