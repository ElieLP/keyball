# Keyball39 keymap (RP2040, ball on the right)

Layers from `custom-miryoku` (Corne), trackball keys and combos from `charybdis-keymap`.

![Layout](draw/keyball39.svg)

## LEDs

Base: adjustable, rainbow at first. Extra: purple. Gaming: pink. Button: yellow. Nav: cyan.
Rownum: lime. Media: magenta. Num: green. Sym: orange. Fun: teal.

On Button, the right half shows the pointer speed instead: blue is slow, green is the
default (1000 CPI), red-orange is fast (2200 CPI and up). After pressing a scroll speed key
it shows the scroll speed on the same scale, until a CPI key or the end of the layer.

With the bootloader key, the half on USB blinks red, then stays red. A double-tap on
reset enters the bootloader without this, because the keymap never runs.

## Build with Vial

Needs vial-kb/vial-qmk at `b1f7f46af8` in `../vial-qmk` (later commits move to a newer
QMK than Keyball supports), with its `chibios`, `chibios-contrib`, `pico-sdk`, `printf`
and `lufa` submodules and `keyboards/keyball` symlinked to this repo's
`qmk_firmware/keyboards/keyball`. Apply `vial-qmk.patch` once: it lets the keymap set its
own tapping terms and fixes QMK's Python on 3.14.

    cd ../vial-qmk
    git apply ../keyball/qmk_firmware/keyboards/keyball/keyball39/keymaps/elie/vial-qmk.patch
    nix-shell ../keyball/shell.nix --run "make SKIP_GIT=yes keyball/keyball39:elie"

## Flash

On Linux, run `./flash.sh` from this folder and follow the steps: it copies the newest build
to each half as soon as it enters its bootloader (hold Space and press Q). `./flash.sh -1`
only flashes the half with the USB cable. By hand, copy the same `.uf2` to the `RPI-RP2`
drive of each half.

Things to know:

- Each half stores its own Vial settings. Only the half with the USB cable is used, so
  keep plugging in the same one.
- Flashing a new build resets the keys, combos and Base color to the ones in `keymap.c`.
- Hold Q and P to unlock Vial.
- There is no QMK Settings tab: timings stay in `keymap.c` and `config.h`.

## Build without Vial

Same steps with QMK 0.22.14 in `../qmk_firmware-0.22.14`. Only the `lib/python` part of
the patch applies there.

`achordion.c`/`.h` come from getreuer/qmk-modules (Apache-2.0): QMK 0.22.14 predates
`CHORDAL_HOLD`.
