# ISMus hardware

| Path | Contents | Status |
|---|---|---|
| [bom/](bom/) | Bills of materials (Turkish suppliers) | Ready |
| [ismus-one/](ismus-one/) | Wiring guide; carrier-board KiCad project later | Wiring documented |
| [ismus-pro/](ismus-pro/) | KiCad project and fabrication outputs | Phase 6 |
| [libraries/](libraries/) | Shared KiCad symbols, footprints, 3D models | Empty |

Pin maps: [docs/pinout.md](../docs/pinout.md).

## Design rules (all boards)

Boards must be manufacturable by a domestic PCB maker:

- KiCad 8 or newer
- 2 layers, 1.6 mm FR-4, HASL finish
- Trace/space at least 0.2 mm, drill at least 0.3 mm
- RF modules on SMA bulkhead antennas, with keep-out zones under antennas

License: CERN-OHL-S-2.0 (see [LICENSE](LICENSE)).
