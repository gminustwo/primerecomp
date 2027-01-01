#!/bin/bash
# tools/android/apk.sh: build/android/Reprimed-<version>-android.apk - the runtime (make PLATFORM=android) with its
# libraries (tools/android/build_deps.sh) and SDL's Java activity, packaged by Gradle (android/, which Android Studio
# opens too). The phone is all a player needs: inside are the decompiled game compiled for it, without any game data
# (make game-lib), and the tools Setup builds the rest of the game code with from the player's own files (phone_tools.sh).
# --test [name]: a test build instead (android/app/build.gradle playtest), an app of its own next to the released one
# (io.github.primerecomp.playtest<name>) that reads the runtime's test switches from test.env in its data root, a
# KEY=value on each line, and may be profiled (simpleperf) -> build/android/Reprimed-<version>-android-test<name>.apk
# Uses Android Studio's SDK / NDK / JDK, or setup_sdk.sh's under build/android (tools/android/env.sh). Run from an
# MSYS2 shell on Windows.
set -euo pipefail
cd "$(dirname "$0")/../.."
. tools/android/env.sh
TEST= NAME=
[ "${1:-}" = --test ] && TEST=1 NAME=${2:-}
VERSION=$(sed -n 's/^#define LARECOMP_VERSION "\(.*\)"/\1/p' runtime/ui/launcher.mm)  # (as android/app/build.gradle)

tools/android/build_deps.sh  # (quick when built: it skips each part whose output exists)
[ -f build/decomp/main.template ] || { echo "make decomp first (build/decomp/main.template, the game's program)"; exit 1; }
tools/android/phone_tools.sh
MAKE=(make PLATFORM=android NDK="$NDK" ${PYTHON:+PY="$PYTHON"} -j"${JOBS:-$(getconf _NPROCESSORS_ONLN)}")  # (JOBS=<n>)
"${MAKE[@]}" build/android/build/libmain.so
"${MAKE[@]}" game-lib

# native libraries (stripped: libmain.so carries 100+ MB of debug info - the unstripped one stays in build/android/build
# for ndk-stack / addr2line on a crash's offsets)
J=$A/jniLibs/arm64-v8a
rm -rf "$A/jniLibs" && mkdir -p "$J"
for l in "$A"/deps/lib/libSDL3.so "$A"/deps/lib/libavutil.so "$A"/deps/lib/libavcodec.so "$A"/deps/lib/libavformat.so \
         "$A"/deps/lib/libswscale.so "$A"/deps/lib/libshaderc_shared.so "$A"/build/libmain.so \
         "$NDK/toolchains/llvm/prebuilt/$HOST/sysroot/usr/lib/aarch64-linux-android/libc++_shared.so"; do
    "$TC/llvm-strip" --strip-unneeded -o "$J/$(basename "$l")" "$l"
done

# the game (stripped already) with its program, and the phone's build tools: files Android unpacks at installation, which it
# only does with names like a library's
cp "$A/build/libprimemain.so" "$A"/tools/lib/*.so "$J/"
cp build/decomp/main.template "$J/libprimemain_program.so"

# assets: copied into the data root at the first start (runtime/paths.c)
rm -rf "$A/assets" && mkdir -p "$A/assets"
cp third_party/fonts/Baloo2/Baloo2-SemiBold.ttf third_party/fonts/Baloo2/OFL.txt "$A/assets/"
cp docs/icon/icon_1024.png "$A/assets/icon.png"
cp -r "$A/tools/licenses" "$A/assets/licenses"

# Gradle (its wrapper, android/gradlew: what Android Studio's Build > Build APK runs too)
[ -n "$JDK" ] && export JAVA_HOME="$JDK"
W() { cygpath -m "$1" 2>/dev/null || echo "$1"; }
echo "sdk.dir=$(W "$SDK")" > android/local.properties
GRADLE=./gradlew; [ $HOST = windows-x86_64 ] && GRADLE=./gradlew.bat
TYPE=release OUT=$A/Reprimed-$VERSION-android.apk
[ -n "$TEST" ] && TYPE=playtest OUT=$A/Reprimed-$VERSION-android-test$NAME.apk
(cd android && "$GRADLE" --no-daemon -q "assemble${TYPE^}" "-PtestName=$NAME")
cp "android/app/build/outputs/apk/$TYPE/app-$TYPE.apk" "$OUT"
echo "built $OUT ($(du -h "$OUT" | cut -f1))"
