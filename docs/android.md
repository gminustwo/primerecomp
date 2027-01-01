# Reprimed on Android (experimental)

**Status:** the Android build (arm64-v8a; Vulkan 1.3, so Android 13+ in practice) runs on a real phone: a Galaxy
S23+ (Snapdragon 8 Gen 2, Adreno 740, 8 GB, Android 13) goes through five rooms in three minutes at 1080 lines
(2274 x 1080, no upscaling), at 58 to 60 fps.
Not tried yet: other phones, a whole game, a controller on the phone, sound. It also reaches the title screen in the
Android 15 emulator on an Apple Silicon Mac (v0.0.6).

Known on that phone:

- **Memory** is the tight part: about 6 GB in use in play, 1 to 1.4 GB free. Android closes most other apps, and ends
  the game if it grows (`lowmemorykiller` in `logcat.txt`, the log just stops). Two things keep it that low: the
  pipelines out of use are freed (this driver gives each one whose shader runs out of registers 24 MB of its own), and
  the graphics memory is the game's heap itself, not a copy (`[vk] guest heap made of the GPU's memory`).
- **Heat**: after two to three minutes the phone reports thermal status 3 (severe) and may lower the graphics chip's
  clock.
- Shaders with dual-source blending (five on that route) are refused by the driver (`[vk] pipeline creation failed: -13`): what they
  draw is missing. The helmet's frame is black.
- The event loop never sleeps: SDL 3.4.18's `SDL_WaitEventTimeout` wakes itself on Android (the marker event it adds to
  the queue ends its own wait), so one processor core is busy all the time - over half of all the processor time the
  app uses. Not corrected yet.
- No 64-bit integers in this driver's shaders (pairs of 32-bit words instead) and no page write tracking in an app
  (the vertex cache is off).

## Setting it up

The phone is all you need:

1. Install `Reprimed-<version>-android.apk` from [Releases](https://github.com/gminustwo/reprimed/releases) (Android
   asks once to allow apps from the browser or file manager you open it with).
2. Copy your own game files to the phone: the `exefs` and `romfs` folders together in a folder of their own (e.g.
   `Download/Prime`; Android doesn't hand an app the whole Download folder), or your `.nup` package.
3. Open Reprimed, choose that folder (Android asks to allow it) or the package, then **Set up game files**. It copies
   the game files (about 7 GB) and builds the console's system library for your phone: about 3 minutes on a Galaxy
   S23+. It goes on with the screen off or another app open (slower: about 6 minutes), with its progress in a
   notification; if Android ends it anyway, the next start takes it up again. Setup needs about 8 GB of free space; your own copy can be deleted after it.
4. **Play**.

A new version is installed over the old one and keeps everything (the start screen says when there is one). The game's
own code comes with the app; the system library is only built again when a version changes it, from the files already
there.

Not there on a phone: making costumes and the GameCube doors from your discs, and RetroAchievements. Touch controls
don't exist either: a controller is needed.

## How it works

The runtime is `libmain.so` in an APK (SDL3's Java activity around it), with SDL3, FFmpeg and shaderc built for
Android. The game itself is `libprimemain.so`, compiled from `decomp/` without any of the game's data (`make
PLATFORM=android game-lib`). What has to come from the player's own files is the console's system library
(`exefs/sdk`): the app recompiles it on the phone into `primegame.so` in its private folder, with the same generator and
compiler as the computers' setup (`tools/android/phone_tools.sh`: Python, Capstone, Unicorn and Zig, packed as
`lib*.so` files, since an app may only start programs from its library folder). `runtime/gamelib.c` joins the two.

## Building (Windows: MSYS2 UCRT64 shell; macOS / Linux: a terminal)

With **Android Studio** (2026.2 or newer): in its SDK Manager, install Android SDK Platform 35 and, under SDK Tools,
NDK (Side by side) 30. The scripts use its SDK, NDK and JDK (`tools/android/env.sh`; `ANDROID_HOME` / `JAVA_HOME`
pick others):

    tools/android/build_deps.sh          # SDL3, shaderc, FFmpeg for arm64-v8a  (build/android/deps)
    make decomp                          # the decompiled game's program  (build/decomp/main.template)
    tools/android/apk.sh                 # -> build/android/Reprimed-<version>-android.apk

`apk.sh` builds the runtime (`libmain.so`), the game (`libprimemain.so`) and the phone's build tools
(`phone_tools.sh`), stages them with the libraries and assets in `build/android`, and runs Gradle (`android/gradlew`). After it has run once, `android/` also opens as a project in Android Studio: Build >
Generate App Bundles or APKs > Build APK(s) packages the staged libraries again, and Run installs it on a device or
emulator. Rebuild the native code with `apk.sh` (Android Studio doesn't compile it). The version comes from the PC
builds' (`runtime/ui/launcher.mm`).

Without Android Studio, everything can go under `build/android` instead (nothing system-wide, about 5 GB): run
`tools/android/setup_sdk.sh` first (JDK 21, the SDK command-line tools, platform 35, NDK 30; `--emulator`: also the
emulator, below), then the two commands above.

For development, all of the game code can also be built on the computer, from your own game files' `exefs` (the AArch64 generator mode, as on Linux aarch64 and macOS, but for
Android's guest window at `0x10_0000_0000` - below):

    cd tools
    ./venv/bin/python gen_window.py sdk  <exefs>/sdk  0x1006000000 ../generated-android/sdk --hle ../runtime/hle/hle_symbols.txt --simd asm
    ./venv/bin/python gen_window.py main <exefs>/main.decomp 0x1000000000 ../generated-android/main --simd asm --decomp
    cd .. && make PLATFORM=android build/android/build/primegame.so   # (+ .id)

(`main.decomp` is the game built from its source in `decomp/`: `make decomp`, as for the other systems.)

(Windows: `./venv/Scripts/python`. On a Mac set up for the macOS version, `<exefs>` is
`~/Library/Application Support/io.github.reprimed/extracted/exefs`. A `primegame.so` made for v0.0.6, at
`0x70_0000_0000` in `generated-aarch64`, isn't loaded any more: the log says so; make it again as above.)

## Running

On a device with USB debugging on, or in the emulator:

    tools/android/deploy.sh [game folder] --log

installs the APK, copies the game code library made on the computer and the game files (`exefs`, `romfs`: about 7 GB the first time) into
the app's folder on the shared storage (`/sdcard/Android/data/io.github.primerecomp/files`, the data root: saves,
settings and `reprimed.log` live there too), starts the game, and after a minute saves `reprimed.log` and
`logcat.txt` next to the script. The game folder defaults to this checkout's `private/game`, else the macOS / Linux
version's own `extracted/`.

## Testing on a phone

`tools/android/apk.sh --test [name]` builds a package of its own, `io.github.primerecomp.playtest[name]`: it's installed
beside the release, can be profiled with the NDK's simpleperf, and reads `LARECOMP_` switches from `test.env` (one
`NAME=value` a line) in its folder, since an app gets no environment. A few that matter on a phone:

- `LARECOMP_VK_OPT=1` (optimized SPIR-V) draws models black there, and the SPIR-V cache keeps what it made for later
  starts without the switch: only together with `LARECOMP_VK_NO_SPIRV_CACHE=1`.
- `LARECOMP_VK_NO_INT64=1`, `LARECOMP_VK_FLAT_STACKS=1` and `LARECOMP_VK_LEAN_PIPES=1` give a computer the phone's
  shaders and pipeline handling, to compare pictures.

## The emulator on an Apple Silicon Mac

The arm64 system image runs natively there, so this is the real APK as on a phone - except the GPU: Vulkan goes
through the emulator to the Mac's MoltenVK, with whatever features that passes on (the renderer wants Vulkan 1.3).

    tools/android/setup_sdk.sh --emulator   # + emulator, Android 15 arm64 image, virtual device "Reprimed"
                                            #   (8 GB RAM, 32 GB storage, host GPU)
    tools/android/emulator.sh               # starts it, waits for the boot
    tools/android/deploy.sh --log           # (the first copy of the game files takes a few minutes)

Or with Android Studio: Device Manager -> a Pixel 8, Android 15 (API 35) **arm64-v8a** image, Show Advanced Settings:
RAM 8192 MB, internal storage 32 GB, graphics Hardware; start it, then `deploy.sh --log` (it finds Android Studio's
adb in `~/Library/Android/sdk`).

The keyboard works as on the PC (the emulator passes it through); a controller usually doesn't reach the emulator.

## What the first runs will tell

- **The guest address range**: the game's memory is a fixed 12.5 GB window, at `0x10_0000_0000` on Android
  (`0x70_0000_0000` on a computer). A phone with a 39-bit address space (512 GB) has its system libraries all through
  `0x70_0000_0000` before the app starts - v0.0.6 stopped there on a POCO F5 (issue #20). On a PC the program
  re-executes itself until it gets its window; an Android app can't, so if something already sits there the log says
  `FATAL: guest address range ... is not free` with what holds it (`[guest] taken:` lines).
- **Vulkan**: `[vk]` lines name the device and what it lacks (the emulator's, then each phone's driver).
- **Crashes**: `logcat.txt` has the native backtrace; `build/android/build/libmain.so` and `primegame.so` keep their
  symbols for `ndk-stack` / `llvm-addr2line`.
