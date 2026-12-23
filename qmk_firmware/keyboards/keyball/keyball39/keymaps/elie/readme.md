# Keyball39 keymap (RP2040, ball on the right)

Layers from `custom-miryoku` (Corne), trackball keys and combos from `charybdis-keymap`.

## Build

Needs QMK 0.22.14 in `../qmk_firmware-0.22.14`, with `keyboards/keyball` symlinked to
this repo's `qmk_firmware/keyboards/keyball`. On Python 3.14, also replace `ast.Num`
with `ast.Constant` and `node.n` with `node.value` in `lib/python/qmk/math.py`.

    cd ../qmk_firmware-0.22.14
    nix-shell ../keyball/shell.nix --run "make SKIP_GIT=yes keyball/keyball39:elie"

Flash the same `.uf2` to both halves.

`achordion.c`/`.h` come from getreuer/qmk-modules (Apache-2.0): QMK 0.22.14 predates
`CHORDAL_HOLD`.
