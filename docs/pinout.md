# Pinout

This is the authoritative pin map for both ISMus boards. The firmware copy
lives in `firmware/components/ismus_board/` and must match this file.

> ISMus requires the **non-touch** LilyGO T-Display S3. The touch version uses
> GPIO 16, 17, 18 and 21 for the touch controller, which ISMus needs.

## T-Display S3 fixed resources

Source: LilyGO `T-Display-S3` repository, `examples/factory/pin_config.h`
(checked 2026-12-07).

| Function | GPIO |
|---|---|
| LCD D0-D7 (i80 8-bit) | 39, 40, 41, 42, 45, 46, 47, 48 |
| LCD WR / RD / DC / CS / RST | 8 / 9 / 7 / 6 / 5 |
| LCD backlight | 38 |
| LCD + peripheral power enable | 15 |
| Button 1 (BOOT) - ISMus "Back" | 0 |
| Button 2 - ISMus "OK" | 14 |
| Battery voltage (ADC) | 4 |
| Native USB D- / D+ | 19 / 20 |
| Octal PSRAM (reserved) | 35, 36, 37 |

Strapping pins: 0, 3, 45, 46. The EkoOS console uses USB-Serial-JTAG, so
UART0 (GPIO 43/44) is free for other use.

Free GPIOs on the headers (13): **1, 2, 3, 10, 11, 12, 13, 16, 17, 18, 21, 43, 44**.

## ISMus One

All 13 header GPIOs are used. The joystick sits on an MCP23017 I2C expander.

| GPIO | Signal | Connected to |
|---|---|---|
| 11 | SPI MOSI | CC1101, NRF24, SD |
| 12 | SPI SCK | CC1101, NRF24, SD |
| 13 | SPI MISO | CC1101, NRF24, SD |
| 2 | CC1101 CS | CC1101 CSn |
| 21 | CC1101 GDO0 | CC1101 GDO0 (raw RX/TX data) |
| 10 | NRF24 CS | NRF24 CSN |
| 3 | NRF24 CE | NRF24 CE |
| 1 | SD CS | microSD module CS |
| 44 | I2C SDA | PN532, MCP23017 |
| 43 | I2C SCL | PN532, MCP23017 |
| 17 | IR TX | 2N2222 base (via resistor) driving 2x IR LED |
| 18 | IR RX | TSOP38238 OUT |
| 16 | UART RX | RDM6300 TX via 5 V to 3.3 V divider |

MCP23017 (I2C address 0x20, A0-A2 to GND):

| Pin | Signal |
|---|---|
| GPA0 | Joystick up |
| GPA1 | Joystick down |
| GPA2 | Joystick left |
| GPA3 | Joystick right |
| GPA4 | Joystick center |
| GPA5 | Status LED |
| GPA6-GPB7 | Spare |

Notes:

- GPIO3 is a strapping pin for JTAG source selection; it only matters if the
  related eFuse is burned. TODO(verify): ESP32-S3 datasheet, strapping pins.
- GPIO43/44 carry the ROM boot log (UART0) for a moment after reset. EkoOS
  initializes I2C after boot and runs an I2C bus recovery first.
- PN532 address 0x24 in I2C mode. TODO(verify): NXP PN532 user manual.

## ISMus Pro

Same 13 GPIOs, plus a 74HC138 chip-select decoder, a 74HC4053 analog switch
and an MCP23017. Only one SPI device can be selected at a time.

| GPIO | Signal | Connected to |
|---|---|---|
| 11 | SPI MOSI | all SPI devices |
| 12 | SPI SCK | all SPI devices |
| 13 | SPI MISO | all SPI devices |
| 1 | CS_A0 | 74HC138 A0 (pull-down) |
| 2 | CS_A1 | 74HC138 A1 (pull-down) |
| 10 | CS_A2 | 74HC138 A2 (pull-down) |
| 21 | SUBGHZ_GDO0 | 74HC4053 channel A common |
| 3 | LORA_DIO1 | SX1262 DIO1 |
| 16 | UART RX | 74HC4053 channel B common |
| 17 | IR TX | IR LED driver |
| 18 | IR RX | TSOP38238 OUT |
| 44 | I2C SDA | PN532, MCP23017, MAX17048 |
| 43 | I2C SCL | PN532, MCP23017, MAX17048 |

74HC138 outputs (active low):

| Output | Device |
|---|---|
| Y0 | Idle (no device) |
| Y1 | CC1101 #1 (433 MHz) |
| Y2 | CC1101 #2 (868 MHz) |
| Y3 | NRF24 #1 |
| Y4 | NRF24 #2 |
| Y5 | microSD |
| Y6 | SX1262 LoRa |
| Y7 | Spare |

74HC4053:

| Channel | Common | X0 | X1 | Select |
|---|---|---|---|---|
| A | GPIO21 | CC1101 #1 GDO0 | CC1101 #2 GDO0 | MCP23017 GPB1 |
| B | GPIO16 | GPS TX | RDM6300 TX (after divider) | MCP23017 GPB2 |

MCP23017 (I2C address 0x20):

| Pin | Signal |
|---|---|
| GPA0-GPA4 | Joystick up, down, left, right, center |
| GPA5 | NRF24 #1 CE |
| GPA6 | NRF24 #2 CE |
| GPA7 | LoRa RST |
| GPB0 | LoRa BUSY (input, polled) |
| GPB1 | 74HC4053 select A |
| GPB2 | 74HC4053 select B |
| GPB3 | GPS power enable |
| GPB4 | RDM6300 power enable |
| GPB5 | Status LED |
| GPB6-GPB7 | Spare |

MAX17048 fuel gauge: I2C address 0x36. TODO(verify): Analog Devices datasheet.

### Pro limitations

- Only one SPI device is active at a time (enforced by the decoder).
- Raw sub-GHz capture or replay works on one CC1101 at a time.
- GPS and 125 kHz RFID cannot run at the same time (shared UART RX).
- NRF24 CE toggles and LoRa BUSY polling go over I2C, so they take roughly
  100 µs each.
- A separate 3.3 V regulator feeds the radios. TODO(verify): T-Display S3
  3V3 rail capacity in the LilyGO schematic.
