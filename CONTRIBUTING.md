# Contributing to ISMus

Thanks for helping. ISMus is a hobby project, so please keep changes small and
focused.

## Ground rules

- **No copied code from AGPL projects** (for example Bruce) or from any project
  whose license is incompatible with GPL-3.0. Reading other projects for
  reference is fine; copying is not.
- **No fabricated facts.** Do not guess part numbers, pinouts, prices or APIs.
  If something is unconfirmed, write `TODO(verify)` and name the source to check.
- **Legal by design.** Jammers and attack features (for example WiFi deauth) are
  not accepted. See [SECURITY.md](SECURITY.md) and [docs/legal.md](docs/legal.md).
- **Licensing.** Every new file needs SPDX information, either as a header or
  via [REUSE.toml](REUSE.toml). CI runs `reuse lint`.

## Where things go

| Change | Directory | License |
|---|---|---|
| Firmware | `firmware/` | GPL-3.0-or-later |
| Scripts | `tools/` | GPL-3.0-or-later |
| Electronics, BOM | `hardware/` | CERN-OHL-S-2.0 |
| Case | `enclosure/` | CERN-OHL-S-2.0 |
| Art | `assets/` | CC-BY-SA-4.0 |
| Docs | `docs/` | CC-BY-SA-4.0 |

## Firmware

- C11, ESP-IDF style, 4-space indentation.
- Pins live only in `firmware/components/ismus_board/`. Never hard-code a GPIO
  number anywhere else.
- Add host tests in `firmware/tests/host/` for anything that does not touch
  hardware (parsers, state machines, file formats).
- New dependencies must be listed in `firmware/THIRD_PARTY.md` with version
  and license.

## Hardware and BOM

- BOM rows must point to a Turkish supplier and carry a `price_date`.
- PCB design rules: 2 layers, trace/space at least 0.2 mm, drill at least
  0.3 mm, HASL finish, so any domestic PCB maker can build it.

## Enclosure

The case is designed in Fusion 360. Always commit the `.f3d` source **and** a
STEP export, plus STL/3MF for printing. STEP keeps the design editable
without Fusion.

## Eko assets

Edit frame sources in `assets/eko/src/` and run
`python tools/eko_export.py`. Commit the regenerated files; CI checks that they
are up to date.

## Pull requests

- One topic per PR, with a short description and how you tested it.
- Hardware-affecting changes: say whether you tested on real hardware.
- Update `CHANGELOG.md` under "Unreleased".
