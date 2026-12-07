# Assets

Artwork for ISMus and EkoOS, licensed under CC-BY-SA-4.0 (see `LICENSE`).
CC-BY-SA-4.0 is one-way compatible with GPL-3.0, which is what allows the
generated frames to be linked into the firmware.

## Eko

Eko is the ISMus mascot: a pixel-art bat. Each animation maps to a state of
the Eko state machine in `firmware/components/svc_eko/include/eko_fsm.h`.

![Eko idle](eko/gifs/idle.gif)

| State | Shown when | Preview |
| --- | --- | --- |
| `idle` | nothing is happening | ![idle](eko/gifs/idle.gif) |
| `rx` | a radio is receiving | ![rx](eko/gifs/rx.gif) |
| `tx` | a radio is transmitting | ![tx](eko/gifs/tx.gif) |
| `success` | an action finished (1.5 s) | ![success](eko/gifs/success.gif) |
| `low_battery` | battery at or below 15 % | ![low_battery](eko/gifs/low_battery.gif) |
| `gps` | GPS is on | ![gps](eko/gifs/gps.gif) |

### Layout

```text
eko/
  src/animations.json   size, scale, palette and animation order
  src/<state>.txt       ASCII frames, separated by blank lines
  sheets/<state>.png    generated sprite sheets
  gifs/<state>.gif      generated previews
  generated/            generated LVGL image descriptors (eko_frames.c/.h)
```

### Editing Eko

1. Edit `eko/src/<state>.txt`. Each frame is 24x16 characters; every
   character is a key from the palette in `animations.json` (`.` is
   transparent).
2. Regenerate the outputs:

   ```sh
   pip install -r tools/requirements.txt
   python tools/eko_export.py
   ```

3. Commit the sources and the generated files together. CI runs
   `python tools/eko_export.py --check` and fails if they are out of sync.

Rules:

- The order of `animations` in `animations.json` must match `eko_state_t`.
  The firmware fails to compile if the counts differ.
- At most 16 palette entries, including the transparent one, because frames
  are stored as LVGL `I4` indexed images.
- Frames are scaled by an integer factor (nearest neighbour) to 96x64 on the
  device.
