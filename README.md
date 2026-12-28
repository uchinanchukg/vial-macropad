# Vial Macropad

Vial (QMK) firmware for my DIY 20-key macropad: 4 columns × 5 rows, two rotary encoders and an 8-LED RGB strip on a Raspberry Pi Pico (RP2040). Keys and encoders can be changed live in the [Vial](https://get.vial.today/) app without reflashing.

This replaces the CircuitPython/KMK firmware in [kmk-macropad](https://github.com/uchinanchukg/kmk-macropad). The default keymap, encoders and per-layer LEDs match that version.

## Hardware

| Part | Pins |
|---|---|
| Columns | GP27, GP26, GP22, GP21 |
| Rows | GP7, GP9, GP10, GP11, GP12 |
| Diodes | COL2ROW |
| Encoder 1 | GP17, GP16 |
| Encoder 2 | GP19, GP18 |
| RGB strip (8 × WS2812) | GP28 |

## Flashing

1. Hold the **BOOTSEL** button on the Pico while plugging it in. An `RPI-RP2` drive appears.
2. Copy `uchinanchukg_macropad20_vial.uf2` onto the drive. The Pico restarts as the macropad.
3. Open Vial. To unlock it for changes, hold the first two keys of the top row.

To go back to KMK, flash the CircuitPython `.uf2` the same way and copy the KMK files back.

## Layers

| Layer | Use | LEDs |
|---|---|---|
| 0 | Windows shortcuts | purple, breathing |
| 1 | Number pad | blue, breathing |
| 2 | Navigation | green, knight |
| 3 | macOS shortcuts | rainbow |

The top row of every layer switches layers. Encoder 1 controls screen brightness and encoder 2 controls volume. On the navigation layer they send Up/Down and Alt+Left/Alt+Right.

The per-layer LED colours are set in `layer_rgb` in `keymap.c`. Changing them needs a rebuild.

## Building

Needs a [vial-qmk](https://github.com/vial-kb/vial-qmk) checkout, the `qmk` Python package, and the [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads). The Homebrew `arm-none-eabi-gcc` formula lacks the C library and will not work.

```sh
TOOLCHAIN=/path/to/arm-gnu-toolchain/bin/arm-none-eabi- ./build.sh ../vial-qmk
```

`build.sh` copies `keyboards/uchinanchukg/macropad20` into vial-qmk, builds it and copies the `.uf2` here.
