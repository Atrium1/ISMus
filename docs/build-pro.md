# Building ISMus Pro

ISMus Pro adds a second CC1101 (868 MHz), a second NRF24, an SX1262 LoRa
module, a NEO-6M GPS, a bigger battery and a fuel gauge, all on a custom
2-layer PCB. The PCB is designed in Phase 6.

Status: planned. This guide is a skeleton.

## Parts

See [hardware/bom/ismus-pro.csv](../hardware/bom/ismus-pro.csv). Estimated
total: about 7,000-8,500 TRY (prices dated 2026-12-07).

## Architecture

The T-Display S3 only has 13 free GPIOs, so the Pro board adds glue logic:

- **74HC138** turns three GPIOs into seven SPI chip selects.
- **74HC4053** shares one GDO0 line between the two CC1101s and one UART RX
  line between the GPS and the RDM6300.
- **MCP23017** handles the joystick, NRF24 CE lines, LoRa reset and busy,
  switch selects and power enables.

The full map is in [pinout.md](pinout.md#ismus-pro).

## PCB fabrication

The board must be buildable by a domestic PCB manufacturer:

- 2 layers, 1.6 mm FR-4, HASL
- Trace/space at least 0.2 mm
- Drill at least 0.3 mm

Fabrication outputs will be in `hardware/ismus-pro/fab/`.

## Assembly steps

1. Solder the 3.3 V regulator and check the output voltage before fitting
   anything else. TODO(verify): regulator part, local availability.
2. Solder the logic ICs (74HC138, 74HC4053, MCP23017, MAX17048).
3. Fit module headers.
4. Fit the T-Display S3 last.

> Photo placeholder: assembled Pro PCB.

## Soldering checklist

- [ ] Regulator output 3.3 V with no load
- [ ] 74HC138 address pull-downs fitted (decoder idles on Y0)
- [ ] Bulk capacitors at each radio module
- [ ] SMA antennas fitted before any transmit test
