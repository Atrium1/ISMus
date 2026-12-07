# Third-party software

EkoOS itself is GPL-3.0-or-later. It is built with the components below.
They are downloaded at build time and are not stored in this repository.

| Component | Used for | License | Source |
| --- | --- | --- | --- |
| ESP-IDF v5.4.1 | SDK, drivers, FreeRTOS, FatFs, NVS | Apache-2.0 (FreeRTOS kernel: MIT) | [espressif/esp-idf](https://github.com/espressif/esp-idf) |
| LVGL ~9.2.2 | Graphics and widgets | MIT | [lvgl/lvgl](https://github.com/lvgl/lvgl) |
| esp_lvgl_port ~2.4.4 | LVGL task, display and lock glue | Apache-2.0 | [espressif/esp-bsp](https://github.com/espressif/esp-bsp/tree/master/components/esp_lvgl_port) |
| Unity v2.6.0 | Host unit tests only (not in firmware) | MIT | [ThrowTheSwitch/Unity](https://github.com/ThrowTheSwitch/Unity) |

Planned, not yet included:

| Component | Planned use | License |
| --- | --- | --- |
| RadioLib | CC1101, NRF24 and SX1262 drivers (Phase 3) | MIT |

Everything here is permissive and GPL-3.0 compatible. The Eko artwork in
`assets/` is CC-BY-SA-4.0, which is one-way compatible with GPL-3.0.

Rules for adding a dependency:

- It must be GPL-3.0 compatible. No AGPL, proprietary or "non-commercial"
  code.
- Add it to the table above in the same pull request.
- Do not copy code from other firmware projects (for example Bruce). Read
  their documentation, then write our own implementation.
