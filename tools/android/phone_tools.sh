#!/bin/bash
# tools/android/phone_tools.sh: what the Android app builds its game code library with on the phone itself, without a
# computer -> build/android/tools/lib (libraries for the APK) and build/android/tools/licenses. The compiler (Zig), a
# Python, Capstone, Unicorn and the generator (tools/gen.py and its modules). Android runs programs only from an app's
# library folder, so they go into the APK as libraries (phone/main.c). apk.sh runs this. The downloads, all pinned by
# their SHA-256, are kept in build/android/tools-src; a part that is built already is skipped (-f: everything again).
set -euo pipefail
cd "$(dirname "$0")/../.."
. tools/android/env.sh
PY=${PYTHON:-$( (ls tools/venv/Scripts/python.exe tools/venv/bin/python 2>/dev/null || true) | head -1)}
PY=${PY:-python3}
SRC=$A/tools-src W=$A/tools-work OUT=$A/tools
[ "${1:-}" = -f ] && rm -rf "$W" "$OUT"
mkdir -p "$SRC" "$W/lib"
M() { cygpath -m "$1" 2>/dev/null || echo "$1"; }  # (native programs: Windows paths there)
fetch() {  # file, sha256, url
    [ -f "$SRC/$1" ] || { curl -fsSL --proto '=https' -o "$SRC/$1.part" "$3" && mv "$SRC/$1.part" "$SRC/$1"; }
    got=$( (shasum -a 256 2>/dev/null || sha256sum) < "$SRC/$1" | cut -d' ' -f1)
    [ "$got" = "$2" ] || { echo "$1: sha256 $got, expected $2"; exit 1; }
}
# (Zig 0.15.2, not the computers' 0.17: known to run inside an app, whose system calls Android filters)
ZIG=zig-aarch64-linux-0.15.2 PYV=3.14.2 CS=capstone-5.0.7 UC=unicorn-2.1.4
fetch $ZIG.tar.xz 958ed7d1e00d0ea76590d27666efbf7a932281b3d7ba0c6b01b0ff26498f667f https://ziglang.org/download/0.15.2/$ZIG.tar.xz
fetch python-$PYV.tar.gz d842ed92a662e41f8008ad2ec6b0cb36e5872c64f073f5abfce7f8279a1c761c \
    https://www.python.org/ftp/python/$PYV/python-$PYV-aarch64-linux-android.tar.gz
fetch $CS.tar.gz 796bdd69b05fa124fc2aa2e74b9a0b3d4c4e7f3e02add5e583cf2f3bca282ede \
    https://files.pythonhosted.org/packages/dd/9c/28b11f64e2425774efb21c206a6e952cfce6e3e2ef3e4b63cdae32ccd8a5/$CS.tar.gz
fetch $UC.tar.gz 00567a70e323f749b419cd86bee4f9115beab7ebba32194581c090cbb7c59cff \
    https://files.pythonhosted.org/packages/b2/1b/b4248aa8422e86de690cf8e85cf8feae4c33405a097d1ebe71570bdaa6f5/$UC.tar.gz
unpack() { [ -d "$W/$2" ] || { rm -rf "$W/new" && mkdir "$W/new" && tar -xf "$SRC/$1" -C "$W/new" "${@:3}" && mv "$W/new" "$W/$2"; }; }
unpack $ZIG.tar.xz zig --strip-components=1
unpack python-$PYV.tar.gz python --exclude='*/lib/lib[cs]*' --exclude='*/lib/python3.14/test'  # (SSL, SQLite: not used)
unpack $CS.tar.gz capstone --strip-components=1
unpack $UC.tar.gz unicorn --strip-components=1

T=(--target=aarch64-linux-android30 -O2 -fPIC -w "-ffile-prefix-map=$(M "$PWD")=.")
L=(-Wl,-z,max-page-size=16384 -s)
P=$W/python/prefix C=$W/capstone/src
"$TC/clang" "${T[@]}" "-I$P/include/python3.14" tools/android/phone/main.c "-L$P/lib" -lpython3.14 '-Wl,-rpath,$ORIGIN' -pie \
    "${L[@]}" -o "$W/lib/libprimegen.so"
[ -f "$W/lib/libcapstone.so" ] || "$TC/clang" "${T[@]}" -shared -DCAPSTONE_HAS_ARM64 -DCAPSTONE_USE_SYS_DYN_MEM -DCAPSTONE_SHARED \
    "-I$C/include" "-I$C" "$C"/*.c "$C"/arch/AArch64/*.c -Wl,-soname,libcapstone.so "${L[@]}" -o "$W/lib/libcapstone.so"
if [ ! -f "$W/lib/libunicorn.so" ]; then
    CMAKE=${CMAKE:-$( (ls -d "$SDK"/cmake/*/bin/cmake "$SDK"/cmake/*/bin/cmake.exe 2>/dev/null || true) | sort -V | tail -1)}
    CMAKE=${CMAKE:-cmake}
    NINJA=$( (ls -d "$(dirname "$CMAKE")"/ninja "$(dirname "$CMAKE")"/ninja.exe 2>/dev/null || true) | head -1)
    NINJA=${NINJA:-ninja}
    "$CMAKE" -S "$(M "$W/unicorn/src")" -B "$(M "$W/unicorn-build")" -G Ninja -DCMAKE_MAKE_PROGRAM="$(M "$(command -v "$NINJA")")" \
        -DCMAKE_TOOLCHAIN_FILE="$(M "$NDK/build/cmake/android.toolchain.cmake")" -DANDROID_ABI=arm64-v8a \
        -DANDROID_PLATFORM=android-30 -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DUNICORN_ARCH=aarch64 \
        -DUNICORN_BUILD_TESTS=OFF -DUNICORN_INSTALL=OFF "-DCMAKE_C_FLAGS=-w -ffile-prefix-map=$(M "$PWD")=." \
        -DCMAKE_SHARED_LINKER_FLAGS=-Wl,-z,max-page-size=16384
    "$CMAKE" --build "$(M "$W/unicorn-build")"
    "$TC/llvm-strip" --strip-unneeded -o "$W/lib/libunicorn.so" "$(ls "$W"/unicorn-build/libunicorn.so* | head -1)"
fi
"$PY" tools/android/phone/pack.py "$(M "$W")" "$(M "$OUT")"
du -sh "$OUT/lib" | cut -f1
