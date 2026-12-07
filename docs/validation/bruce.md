# Hardware validation with stock Bruce

During Phase 1 we use stock [Bruce](https://github.com/pr3y/Bruce) firmware
builds for the LilyGO T-Display S3 only to check wiring, antennas and module
health. We do not fork, patch or vendor Bruce, and no Bruce code goes into
EkoOS.

## Pin differences

Bruce's T-Display S3 "custom board" mapping
(`boards/lilygo-t-display-s3/connections.md` in the Bruce repository) matches
ISMus One for SPI, CC1101, NRF24, SD, I2C and IR. TODO(verify) after each
Bruce release.

Bruce does not know about the MCP23017 joystick. Use the T-Display S3
buttons to navigate while validating.

## Checklist

Record date, Bruce version and result for each test.

| Module | Test | Result | Date | Bruce version | Notes |
|---|---|---|---|---|---|
| Display | Boots to menu | | | | |
| SD card | Files listed | | | | |
| CC1101 | Frequency analyzer sees a 433 MHz remote | | | | |
| CC1101 | Raw record and replay to own device | | | | |
| NRF24 | Spectrum / channel scan | | | | |
| PN532 | Reads NTAG / MIFARE UID | | | | |
| IR RX | Decodes a TV remote | | | | |
| IR TX | Sends power code to own TV | | | | |
| RDM6300 | Reads EM4100 card (if Bruce supports it) | | | | |
| Battery | Voltage shown | | | | |
