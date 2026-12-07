# Building and flashing EkoOS

## Option 1: Prebuilt binaries

Tagged releases on GitHub include merged binaries:

- `ekoos-ismus-one.bin`
- `ekoos-ismus-pro.bin`

Flash with [esptool](https://github.com/espressif/esptool):

```sh
esptool.py --chip esp32s3 --port <PORT> write_flash 0x0 ekoos-ismus-one.bin
```

If the board does not enter download mode, hold the BOOT button (GPIO0)
while plugging in USB.

## Option 2: Web flasher

A browser flasher based on ESP Web Tools will be published on GitHub Pages
in Phase 8.

## Option 3: Build from source

Requirements: ESP-IDF (see `firmware/README.md` for the tested version).

```sh
cd firmware

# ISMus One
idf.py -B build-one -DSDKCONFIG=build-one/sdkconfig \
  -DSDKCONFIG_DEFAULTS="sdkconfig.defaults;sdkconfig.defaults.one" build

# ISMus Pro
idf.py -B build-pro -DSDKCONFIG=build-pro/sdkconfig \
  -DSDKCONFIG_DEFAULTS="sdkconfig.defaults;sdkconfig.defaults.pro" build

# Flash and open the console (USB-Serial-JTAG)
idf.py -B build-one -p <PORT> flash monitor
```

## Host tests

```sh
cmake -S firmware/tests/host -B firmware/tests/host/build
cmake --build firmware/tests/host/build
ctest --test-dir firmware/tests/host/build --output-on-failure
```
