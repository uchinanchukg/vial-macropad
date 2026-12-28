#!/bin/sh
# Copies the keyboard into a vial-qmk checkout and builds it.
# Usage: ./build.sh [path/to/vial-qmk]   (default: ../vial-qmk)
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
QMK=${1:-$HERE/../vial-qmk}
mkdir -p "$QMK/keyboards/uchinanchukg"
rm -rf "$QMK/keyboards/uchinanchukg/macropad20"
cp -R "$HERE/keyboards/uchinanchukg/macropad20" "$QMK/keyboards/uchinanchukg/"
cd "$QMK"
make uchinanchukg/macropad20:vial ${TOOLCHAIN:+TOOLCHAIN=$TOOLCHAIN}
cp uchinanchukg_macropad20_vial.uf2 "$HERE/"
