#!/usr/bin/env bash
# Build the firmware in ../vial-qmk, next to this repo. The first run downloads it.
set -euo pipefail

commit=dd43959ae5c08d8a28d38a1acf7b04e86b14a344 # vial-kb/vial-qmk, branch vial
here=$(dirname "$(realpath "$0")")
repo=$(realpath "$here/../../../../../..")
qmk=$(dirname "$repo")/vial-qmk

if [ ! -d "$qmk" ]; then
    git clone --filter=blob:none https://github.com/vial-kb/vial-qmk.git "$qmk"
    git -C "$qmk" checkout -q "$commit"
fi
if ! git -C "$qmk" merge-base --is-ancestor "$commit" HEAD; then
    echo "$qmk is older than $commit, which this keymap needs. Move it away and run this again." >&2
    exit 1
fi
git -C "$qmk" submodule update --init --depth 1 lib/chibios lib/chibios-contrib lib/pico-sdk lib/printf lib/lufa
[ -e "$qmk/keyboards/keyball" ] || ln -s "$repo/qmk_firmware/keyboards/keyball" "$qmk/keyboards/keyball"
# Apply the patch unless it already is
git -C "$qmk" apply --check --reverse "$here/vial-qmk.patch" 2>/dev/null || git -C "$qmk" apply "$here/vial-qmk.patch"

cd "$qmk"
nix-shell "$repo/shell.nix" --run "make -j$(( ($(nproc) + 1) / 2 )) SKIP_GIT=yes keyball/keyball39:elie"
