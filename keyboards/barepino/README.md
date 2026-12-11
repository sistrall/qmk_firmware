# barepino

A trimmed-down [cheapino](https://github.com/tompi/cheapino) by Thomas Haukland
(@tompi). Same RP2040 controller, same multiplexed 8×12 matrix, same
`LAYOUT_split_3x5_3` community layout.

* Keyboard Maintainer: [sistrall](https://github.com/sistrall)
* Hardware Supported: RP2040 (Waveshare RP2040-Zero footprint), single WS2812 on `GP16`

Make example for this keyboard (after setting up your build environment):

    make barepino:default

Flashing example for this keyboard:

    make barepino:default:flash

## What was trimmed vs. the cheapino

* No `cheapino.c` equivalent — the keyboard does not define
  `keyboard_post_init_user` or `layer_state_set_user`, so keymaps (and the
  `sistrall` userspace) are free to define them without a link conflict. This
  also drops the startup LED colour dance and the per-layer RGB hue, so
  `DEFERRED_EXEC_ENABLE` is no longer needed.
* NKRO is off (`force_nkro` dropped).

## Encoder

The encoder is wired into the matrix, not to QMK's encoder driver, so `matrix.c`
decodes it via `fix_encoder_action()` and clears its matrix row before the row
reaches the keymap.

`default_encoder.c` provides a **weak** implementation (click = `KC_MPLY`,
rotation = volume). To customise it per keymap, drop an `encoder.c` into the
keymap defining a non-weak `fix_encoder_action()` and add `SRC += encoder.c` to
the keymap's `rules.mk` — that is what
`qmk_userspace/keyboards/barepino/keymaps/sistrall` does.

## Bootloader

Enter the bootloader in 3 ways:

* **Bootmagic reset**: Hold down the key at (0,0) in the matrix (usually the top left key or Escape) and plug in the keyboard
* **Physical reset button**: Briefly press the button on the back of the PCB - some may have pads you must short instead
* **Keycode in layout**: Press the key mapped to `QK_BOOT` if it is available
