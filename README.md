# ISMus

**ISMus** is an open-source, multi-radio handheld tool for exploring the radio
world around you: sub-GHz remotes, NFC and 125 kHz RFID tags, infrared and
2.4 GHz devices. It runs **EkoOS**, its own firmware, and its mascot is
**Eko**, a pixel-art bat that reacts to what the device is doing.

Inspired by Flipper Zero. Everything here is our own work and fully open:
schematics, PCB, bill of materials, firmware, enclosure, artwork and docs.

> **About the repository name:** this repository is called `ISMus-One`, but it
> hosts the **whole ISMus family**: both **ISMus One** and **ISMus Pro**.

[Türkçe README](README.tr.md)

## The family

| | ISMus One | ISMus Pro |
|---|---|---|
| Goal | Budget, price-performance | Advanced, more radios |
| Build | Hand-wired on perfboard, later a carrier PCB | Custom 2-layer PCB |
| MCU + display | LilyGO T-Display S3 | LilyGO T-Display S3 |
| Sub-GHz | 1x CC1101 (433 MHz) | 2x CC1101 (433 + 868 MHz) |
| NFC 13.56 MHz | PN532 | PN532 |
| RFID 125 kHz | RDM6300 (read) | RDM6300 (read) |
| 2.4 GHz | 1x NRF24L01+ PA/LNA | 2x NRF24L01+ PA/LNA |
| Infrared | TX + RX | TX + RX |
| LoRa | - | SX1262 |
| GPS | - | NEO-6M |
| Battery | ~1800 mAh LiPo | 3000 mAh LiPo + fuel gauge |
| Estimated cost (TRY, Dec 2026) | ~3,800-4,300 | ~7,000-8,500 |

See [docs/cost.md](docs/cost.md) for the dated cost breakdown.

## Repository layout

| Path | Contents | License |
|---|---|---|
| [`firmware/`](firmware/) | EkoOS (ESP-IDF) | GPL-3.0-or-later |
| [`hardware/`](hardware/) | Wiring, KiCad projects, BOMs | CERN-OHL-S-2.0 |
| [`enclosure/`](enclosure/) | Fusion 360 sources, STEP/STL/3MF exports | CERN-OHL-S-2.0 |
| [`assets/`](assets/) | Eko sprites, brand | CC-BY-SA-4.0 |
| [`tools/`](tools/) | Asset and BOM scripts | GPL-3.0-or-later |
| [`docs/`](docs/) | Build guides, pinout, formats, legal | CC-BY-SA-4.0 |

## Status

Early development. See the roadmap below and [CHANGELOG.md](CHANGELOG.md).

- [x] Phase 0: repository scaffolding, licenses, CI
- [ ] Phase 1: ISMus One breadboard, validated with stock Bruce firmware
- [ ] Phase 2: EkoOS skeleton (compiles in CI; hardware bring-up pending)
- [ ] Phase 3: EkoOS v0.1 MVP apps
- [ ] Phase 4: ISMus One enclosure and carrier board
- [ ] Phase 5: full Eko asset set
- [ ] Phase 6: ISMus Pro PCB and Pro-only apps
- [ ] Phase 7: ISMus Pro enclosure
- [ ] Phase 8: docs polish, v1.0

## Getting started

1. Read the [pinout](docs/pinout.md) and the [ISMus One build guide](docs/build-one.md).
2. Order parts from the [BOM](hardware/bom/) (Turkish suppliers only).
3. Build and flash EkoOS: see [docs/flashing.md](docs/flashing.md).

## Legal and safety

ISMus is a learning and research tool. Use it **only on devices you own or
are authorized to test**. Transmitting is regulated: read
[docs/legal.md](docs/legal.md) before using any transmit feature, and
[docs/lipo-safety.md](docs/lipo-safety.md) before building.

## Licensing

ISMus follows the [REUSE](https://reuse.software/) specification. See
[LICENSE](LICENSE) for the summary and [LICENSES/](LICENSES/) for full texts.
