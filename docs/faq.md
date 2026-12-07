# FAQ

## Is ISMus a Flipper Zero clone?

No. It is inspired by Flipper Zero but uses different hardware (ESP32-S3
instead of STM32WB55) and its own firmware, EkoOS. No Flipper code, design
files or artwork are used.

## Can it run Flipper Zero firmware or apps?

No. The hardware is different.

## Why not just use Bruce firmware?

Bruce is great and we use it to validate the hardware during the build.
EkoOS exists so the project can have its own architecture, UI, mascot and
license (GPL-3.0). No Bruce code is copied into EkoOS.

## Can ISMus emulate NFC cards like Flipper Zero?

Mostly no. The PN532 has very limited card emulation compared with the
ST25R3916 used in Flipper Zero, and it does not support NFC-V. ISMus focuses
on reading NFC tags.

## Can it write 125 kHz cards?

Not with the RDM6300, which only reads EM4100 cards.

## Why does ISMus Pro say "one radio at a time"?

The T-Display S3 has only 13 free GPIOs. ISMus Pro shares the SPI bus and
some signal lines between radios through a decoder and an analog switch. See
[pinout.md](pinout.md#pro-limitations).

## Why is the case designed in Fusion 360 if everything is open?

It is the tool the maintainer uses. Every `.f3d` file is published together
with a STEP export, so anyone can edit the case in free tools such as FreeCAD.

## Where can I buy parts in Turkey?

See the BOMs in [hardware/bom/](../hardware/bom/). Every row lists a Turkish
supplier.
