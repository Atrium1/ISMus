# Building ISMus One

ISMus One is the budget build: a LilyGO T-Display S3 and off-the-shelf
modules, hand-wired on perfboard. A carrier PCB follows in Phase 4.

Status: draft. Photos will be added after the first build.

## Parts

See [hardware/bom/ismus-one.csv](../hardware/bom/ismus-one.csv). Estimated
total: about 3,800-4,300 TRY (prices dated 2026-12-07).

## Tools

- Soldering iron (temperature controlled), solder, flux
- Multimeter
- Wire stripper, flush cutters
- Dupont jumper wires for the breadboard stage

## Step 1: Breadboard first

Wire everything on a breadboard following [pinout.md](pinout.md) before
soldering anything. Validate each module with stock Bruce firmware
([validation/bruce.md](validation/bruce.md)).

## Step 2: Power

1. Connect the LiPo to the T-Display S3 battery connector (JST 1.25 mm,
   check polarity before plugging in).
2. Put the slide switch in series with the battery positive lead.
3. Power the modules from the T-Display S3 3V3 pin.
4. Add a 10 µF + 100 nF capacitor pair right at the NRF24 PA/LNA module.

> Photo placeholder: power wiring.

## Step 3: SPI devices (CC1101, NRF24, microSD)

| Wire | From GPIO | To |
|---|---|---|
| MOSI | 11 | CC1101 SI, NRF24 MOSI, SD MOSI |
| SCK | 12 | CC1101 SCLK, NRF24 SCK, SD SCK |
| MISO | 13 | CC1101 SO, NRF24 MISO, SD MISO |
| CC1101 CS | 2 | CC1101 CSn |
| CC1101 GDO0 | 21 | CC1101 GDO0 |
| NRF24 CS | 10 | NRF24 CSN |
| NRF24 CE | 3 | NRF24 CE |
| SD CS | 1 | SD CS |

## Step 4: I2C devices (PN532, MCP23017)

- Set the PN532 DIP switches to I2C mode.
- MCP23017 A0, A1, A2 to GND (address 0x20), RESET to 3V3.
- SDA to GPIO44, SCL to GPIO43, 4.7 kΩ pull-ups to 3V3 on both lines.
- Joystick to MCP23017 GPA0-GPA4, common to GND.

## Step 5: Infrared

- TSOP38238 OUT to GPIO18, VCC to 3V3, GND to GND.
- GPIO17 to a 1 kΩ resistor to the 2N2222 base. Two 940 nm IR LEDs in series
  with a current-limiting resistor from the supply to the collector, emitter
  to GND. TODO(verify): resistor value for the chosen LED current.

## Step 6: 125 kHz RFID

- RDM6300 runs at 5 V. Its TX output is 5 V TTL, so use a divider
  (for example 10 kΩ / 20 kΩ) into GPIO16. TODO(verify): RDM6300 datasheet.

## Soldering checklist

- [ ] All grounds connected to one point near the T-Display S3
- [ ] No 5 V on any ESP32-S3 pin
- [ ] I2C pull-ups present exactly once
- [ ] NRF24 decoupling capacitors fitted
- [ ] Antennas fitted before any transmit test
- [ ] Battery polarity checked with a multimeter

## Next

Flash EkoOS: [flashing.md](flashing.md).
