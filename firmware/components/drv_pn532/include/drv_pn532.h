// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later
//
// PN532 NFC controller over I2C. Phase 2 only detects the chip; frame
// handling (GetFirmwareVersion, InListPassiveTarget) arrives in Phase 3.

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "driver/i2c_master.h"

#define DRV_PN532_I2C_ADDR 0x24

bool drv_pn532_probe(i2c_master_bus_handle_t bus, uint8_t addr);
