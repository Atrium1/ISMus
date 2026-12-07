# EkoOS

EkoOS is the firmware for the ISMus family. It is written in C on top of
ESP-IDF and FreeRTOS, with LVGL for the user interface.

- Tested ESP-IDF version: **v5.4.1** (the version used by CI).
- Targets: `one` (ISMus One) and `pro` (ISMus Pro), selected with Kconfig.
- License: GPL-3.0-or-later. Dependencies: [THIRD_PARTY.md](THIRD_PARTY.md).

## Build

```sh
idf.py -B build-one -DSDKCONFIG=build-one/sdkconfig \
  -DSDKCONFIG_DEFAULTS="sdkconfig.defaults;sdkconfig.defaults.one" build
```

Use `pro` instead of `one` for ISMus Pro. More in
[docs/flashing.md](../docs/flashing.md).

## Architecture

```mermaid
flowchart TB
  subgraph apps [Apps]
    appAbout[About]
    appSettings[Settings]
    appFiles[Files]
  end
  subgraph services [Services]
    svcEvents[svc_events]
    svcEko[svc_eko]
    svcSettings[svc_settings]
    svcNotify[svc_notify]
    uiShell[ui_shell]
    appRegistry[app_registry]
  end
  subgraph hal [HAL]
    halDisplay[hal_display]
    halInput[hal_input]
    halExpander[hal_expander]
    halSpi[hal_spi_bus]
    halI2c[hal_i2c]
    halStorage[hal_storage]
    halPower[hal_power]
    halRadios[hal_subghz hal_nrf24 hal_lora]
    halOther[hal_nfc hal_ir hal_rfid125 hal_gps]
  end
  board[ismus_board]
  apps --> services
  apps --> hal
  services --> hal
  hal --> board
  svcEvents --> svcEko
```

## Layout

| Path | Purpose |
|---|---|
| `main/` | `app_main`, startup order, app table |
| `components/ismus_board/` | Pin maps for One and Pro (single source of truth) |
| `components/hal_*` | Hardware abstraction, one component per peripheral |
| `components/drv_*` | Chip drivers (MCP23017, PN532, MAX17048) |
| `components/svc_*` | Services: events, settings, notifications, Eko |
| `components/app_registry/` | App manifests and hardware-based filtering (plain C) |
| `components/ui_shell/` | Boot screen, main menu, app switching |
| `components/eko_assets/` | Wraps the generated Eko frames from `assets/eko/generated/` |
| `apps/` | One component per app |
| `tests/host/` | Host unit tests (Unity) for plain-C modules |

## Rules

- GPIO numbers only appear in `components/ismus_board/`.
- Everything that does not touch hardware goes into plain-C files with host
  tests (`app_registry`, `svc_eko/eko_fsm.c`, file-format parsers).
- SPI devices with manual chip select always go through
  `hal_spi_bus_acquire()` / `hal_spi_bus_release()`; on ISMus Pro this drives
  the 74HC138 decoder.
- SD card access goes through `hal_storage`, which takes the SPI bus lock.

## Phase 2 status

Implemented: board definitions, display + LVGL, input (buttons and MCP23017
joystick), I2C with bus recovery, SPI bus and chip-select manager, SD card,
battery voltage, PN532 and MAX17048 presence, event bus, settings, status LED,
Eko animation service, boot screen, main menu and placeholder apps.

Stubs that return `ESP_ERR_NOT_SUPPORTED`: sub-GHz, NRF24, LoRa, IR,
125 kHz RFID, GPS. These are filled in during Phase 3 and Phase 6.
