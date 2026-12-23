#!/usr/bin/env bash
# Flash the Keyball39 (RP2040) on Linux: each half is flashed as soon as it
# enters its bootloader.
#
#   ./flash.sh              both halves, newest build
#   ./flash.sh -1           only the half with the USB cable
#   ./flash.sh [-1] FILE    a specific .uf2
set -euo pipefail

name=keyball_keyball39_elie_promicro_rp2040.uf2
repo=$(realpath "$(dirname "$(realpath "$0")")/../../../../../..")
drive=/dev/disk/by-label/RPI-RP2
usb=/sys/bus/usb/devices

halves=2
if [ "${1:-}" = "-1" ]; then halves=1; shift; fi

fw=${1:-}
if [ -z "$fw" ]; then
    # newest of the vial-qmk build and a copy at the root of this repo
    for f in "$repo/../vial-qmk/$name" "$repo/$name"; do
        if [ -f "$f" ] && { [ -z "$fw" ] || [ "$f" -nt "$fw" ]; }; then fw=$f; fi
    done
fi
[ -f "$fw" ] || { echo "No firmware found. Build it first (see readme.md) or pass a .uf2 file." >&2; exit 1; }
[[ $fw == *.uf2 ]] || { echo "Not a .uf2 file: $fw" >&2; exit 1; }

keyboard_on() { cat "$usb"/*/idVendor 2>/dev/null | grep -qx 5957; }

# Wait for the bootloader drive. Sets moved=1 if the keyboard was unplugged and
# plugged back in meanwhile, which is how we know the cable changed halves.
wait_for_drive() {
    local gone=0
    moved=0
    until [ -e "$drive" ]; do
        if ! keyboard_on; then gone=1; elif [ $gone = 1 ]; then moved=1; fi
        sleep 0.2
    done
}

flash() {
    local dev mnt
    sleep 1
    dev=$(realpath "$drive")
    mnt=$(findmnt -nfo TARGET "$dev" || true)
    if [ -z "$mnt" ]; then
        udisksctl mount -b "$dev" >/dev/null
        mnt=$(findmnt -nfo TARGET "$dev")
    fi
    grep -q 'Board-ID: RPI-RP2' "$mnt/INFO_UF2.TXT" || { echo "$dev is not an RP2040 bootloader" >&2; exit 1; }
    echo "  Copying..."
    cp "$fw" "$mnt/"
    sync
    for _ in $(seq 100); do
        if [ ! -e "$drive" ] && keyboard_on; then echo "  Done, the keyboard is back."; return; fi
        sleep 0.2
    done
    echo "The keyboard did not come back within 20 s. Double-tap reset and try again." >&2
    exit 1
}

echo "Firmware: $(realpath "$fw") ($(date -r "$fw" '+%F %H:%M'))"
echo "This resets changes made in Vial. Never unplug the cable between the halves while powered."
echo
echo "Half 1: hold Space and press Q (or double-tap the reset button)."
wait_for_drive
flash

if [ $halves = 2 ]; then
    echo
    echo "Half 2: move the USB cable to the other half, then hold Space and press Q."
    while wait_for_drive; do
        flash
        [ $moved = 1 ] && break
        echo "  The cable did not move, so that was probably the same half again."
        echo "  Move the USB cable to the other half, then hold Space and press Q."
    done
    echo
    echo "Both halves are flashed. Move the USB cable back to your usual half."
fi
