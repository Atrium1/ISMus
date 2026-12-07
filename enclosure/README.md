# ISMus enclosure

The enclosures are designed in **Fusion 360**. Because Fusion 360 is
proprietary, every design is published in two forms:

1. The `.f3d` source file (for Fusion users).
2. A **STEP** export, which can be opened and edited in free tools such as
   FreeCAD. Under CERN-OHL-S-2.0 both count as the design "Source".

Printable STL and 3MF exports are committed as well.

## Layout

```text
enclosure/
├─ ismus-one/
│  ├─ source/        ismus-one.f3d
│  └─ exports/       step/  stl/  3mf/
├─ ismus-pro/
│  ├─ source/        ismus-pro.f3d
│  └─ exports/       step/  stl/  3mf/
└─ print-profiles/   PETG and resin settings, tolerances, test-fit coupon
```

## Rules

- Every `.f3d` in `source/` must have a STEP file with the same base name in
  `exports/step/` and at least one STL in `exports/stl/`. CI checks this.
- Use M2 or M2.5 heat-set inserts for screw bosses.
- Keep the antenna exits clear; on ISMus Pro the antennas leave the top of the
  case like bat ears.

## Design parameters (to be set in Fusion user parameters)

| Parameter | Meaning |
|---|---|
| `wall` | Wall thickness |
| `board_w`, `board_l` | T-Display S3 / PCB size |
| `batt_w`, `batt_l`, `batt_h` | Battery pocket |
| `ant_x` | Antenna positions |
| `boss_d`, `insert_d` | Screw boss and insert diameters |
| `fit` | Clearance between parts |
