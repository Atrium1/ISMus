# Infrared format (`.ir`)

Status: draft, to be finalized in Phase 3.

```text
Filetype: EkoOS Infrared
Version: 1
#
Name: power
Type: parsed
Protocol: NEC
Address: 0x04
Command: 0x08
#
Name: vol_up
Type: raw
Frequency: 38000
Duty_cycle: 0.33
Timings_us: 9000 4500 560 560 560 1690
```

| Key | Meaning |
|---|---|
| `Name` | Button name, starts a new signal block |
| `Type` | `parsed` (decoded protocol) or `raw` (timings) |
| `Protocol` | Protocol name, for `parsed` |
| `Address`, `Command` | Hex values, for `parsed` |
| `Frequency` | Carrier in Hz, for `raw` |
| `Duty_cycle` | Carrier duty cycle 0-1, for `raw` |
| `Timings_us` | Alternating mark/space durations in microseconds, for `raw` |
