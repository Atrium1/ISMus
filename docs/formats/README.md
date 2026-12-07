# EkoOS file formats

EkoOS stores captured data on the microSD card as human-readable text
files, one capture per file, so they can be inspected, diffed and shared.

All formats share a header:

```text
Filetype: <type>
Version: <integer>
```

Lines after the header are `Key: value` pairs. Lines starting with `#` are
comments. Encoding is UTF-8, line endings LF.

| Type | Extension | Directory | Spec | Status |
|---|---|---|---|---|
| Infrared | `.ir` | `/ekoos/infrared/` | [infrared.md](infrared.md) | Draft (Phase 3) |
| Sub-GHz | `.sub` | `/ekoos/subghz/` | TODO (Phase 3) | Planned |
| NFC | `.nfc` | `/ekoos/nfc/` | TODO (Phase 3) | Planned |
| 125 kHz RFID | `.rfid` | `/ekoos/rfid/` | TODO (Phase 3) | Planned |

Parsers for these formats live in the firmware and are covered by host
tests in `firmware/tests/host/`.
