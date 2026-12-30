# Keyball39 keymap (RP2040, ball on the right)

![Layout](keyball39.svg)

Personal Keyball39 layout (forked from [Yowkees/keyball](https://github.com/Yowkees/keyball)). Layers from `custom-miryoku` (Corne), trackball keys and combos from `charybdis-keymap`.

Keymap source: [`qmk_firmware/keyboards/keyball/keyball39/keymaps/elie/`](qmk_firmware/keyboards/keyball/keyball39/keymaps/elie/) (static PNG: [`keyball39.png`](keyball39.png)).

## LEDs

Base: adjustable, rainbow at first. Extra: purple. Gaming: pink. Button: yellow. Nav: cyan.
Rownum: lime. Media: magenta. Num: green. Sym: orange. Fun: teal.

On Button, the right half shows the pointer speed instead: blue is slow, green is the
default (1000 CPI), red-orange is fast (2200 CPI and up). After pressing a scroll speed key
it shows the scroll speed on the same scale, until a CPI key or the end of the layer.

With the bootloader key, the half on USB blinks red, then stays red. A double-tap on
reset enters the bootloader without this, because the keymap never runs.

## Build

```sh
./qmk_firmware/keyboards/keyball/keyball39/keymaps/elie/build.sh
```

The first run downloads `vial-kb/vial-qmk` (about 700 MB) to `../vial-qmk`, next to this repo,
at the commit written in the script. `vial-qmk.patch` lets the keymap set its own tapping
terms, fixes QMK's Python on 3.14, and stops the right half from writing the left half's LEDs
outside its LED memory, which froze it at startup. QMK 0.22.14, which the rest of this repo uses, is too
old for this keymap.

## Scrolling

Smooth: the ball sends 1/120ths of a wheel click (`POINTING_DEVICE_HIRES_SCROLL_ENABLE`).
Apps that don't support it still scroll one click at a time.

## Flash

On Linux, run the flash script and follow the steps: it copies the newest build
to each half as soon as it enters its bootloader (hold Space and press Q). Pass `-1`
to only flash the half with the USB cable. By hand, copy the same `.uf2` to the `RPI-RP2`
drive of each half.

```sh
./qmk_firmware/keyboards/keyball/keyball39/keymaps/elie/flash.sh
```

Things to know:

- Each half stores its own Vial settings. Only the half with the USB cable is used, so
  keep plugging in the same one.
- Flashing a new build resets the keys, combos and Base color to the ones in `keymap.c`.
- Hold Q and P to unlock Vial.
- There is no QMK Settings tab: timings stay in `keymap.c` and `config.h`.

## Upstream Keyball

This repository is forked from [Yowkees/keyball](https://github.com/Yowkees/keyball) and keeps the upstream hardware docs and design files (for example, the Keyball39 build guide in [English](keyball39/doc/rev1/buildguide_en.md) / [日本語](keyball39/doc/rev1/buildguide_jp.md)).

`achordion.c`/`.h` come from `getreuer/qmk-modules` (Apache-2.0).
