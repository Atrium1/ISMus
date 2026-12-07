// SPDX-FileCopyrightText: 2026 The ISMus contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "drv_pn532.h"

#define PROBE_TIMEOUT_MS 50

bool drv_pn532_probe(i2c_master_bus_handle_t bus, uint8_t addr)
{
    return bus && i2c_master_probe(bus, addr, PROBE_TIMEOUT_MS) == ESP_OK;
}
