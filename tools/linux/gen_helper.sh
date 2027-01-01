#!/bin/bash
# tools/linux/gen_helper.sh <x86_64|aarch64> (inside the build container of that arch, tools/linux/appimage.sh): the
# game code generator frozen by PyInstaller (tools/primegen.spec, as `make gen-helper`) with Ubuntu 22.04's Python
# 3.12, into build/linux/<arch>/helper/primegen.
set -euo pipefail
cd "$(dirname "$0")/../.."
L=$PWD/build/linux/$1
V=$L/gen-venv
PKGS="capstone==5.0.9 unicorn==2.1.4 lz4==4.4.5 pyinstaller==6.22.3 numpy==2.6.0 zstandard==0.26.0"
# (the packages are part of the marker's name: a venv made for an older list is made again. v1.0.0's x86_64 helper came
# from one without numpy, and couldn't make costumes)
OK=$V/.ok-$(echo "$PKGS" | sha256sum | cut -c1-8)
if [ ! -f "$OK" ]; then
    rm -rf "$V" && python3.12 -m venv "$V"
    "$V/bin/python" -m pip install -q --upgrade pip
    "$V/bin/python" -m pip install -q $PKGS
    touch "$OK"
fi
mkdir -p build/helper  # (the costume converter's C library: tools/costumes/native.c)
${CC:-cc} -O2 -shared -fPIC -o build/helper/libcostumes.so tools/costumes/native.c
"$V/bin/python" -m PyInstaller --noconfirm --clean --log-level WARN --distpath "$L/helper" --workpath "$L/pyinstaller" \
    tools/primegen.spec
"$L/helper/primegen/primegen" costumes --help >/dev/null  # (its parts are all in it: this stops the build if not)
du -sh "$L/helper/primegen"
