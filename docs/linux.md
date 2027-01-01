# PrimeRecomp on Linux (x86-64, aarch64)

Status: **x86-64 builds and runs.** The x86-64 AppImage (`make appimage`) was tested in WSL2 (Ubuntu 24.04) on Mesa's
software renderer (llvmpipe): the start screen, a full setup from the game files (game code generated and compiled
in 106 s on 32 threads), the title screen and a loaded save in Chozo Ruins. v0.0.2 ran on a Steam Deck at about 25
fps; v0.0.3 removes the Linux-only costs found behind that (below) and adds Steam Deck presets. Other real GPUs
(Intel ANV, NVIDIA) haven't been tried yet. aarch64 isn't built for PrimeRecomp yet.

## Steam Deck
The Steam Deck runs the x86-64 AppImage (current SteamOS has a newer glibc than the 2.35 it needs, RADV, and an AVX2
CPU). Set it up once in Desktop Mode; play it from Game Mode afterwards:

1. In Desktop Mode, copy `PrimeRecomp-<version>-linux-x86_64.AppImage` somewhere in your home folder (e.g.
   `~/Games/PrimeRecomp/`). In Dolphin: right-click it -> Properties -> Permissions -> "Is executable" (or
   `chmod +x` in Konsole).
2. Copy your own game files (the folder holding `exefs` and `romfs`) onto the Deck or its SD card.
3. Start the AppImage. On the start screen pick that folder under Game files folder, then **Set up game files**. It
   copies the game files to `~/.local/share/primerecomp` (about 8 GB on the internal drive) and recompiles the
   game for the Deck; that takes several minutes. Your copied game files can be deleted afterwards.
4. Add it to Steam: Steam (desktop) -> Games -> Add a Non-Steam Game to My Library -> Browse, set the file type to
   "All Files", pick the AppImage. It then shows up in Game Mode.
5. In Game Mode the Deck's controls arrive as Steam's Xbox controller: A confirms in menus, and in play the bottom
   button (A) jumps, as on a Switch. The PrimeRecomp menu opens with L3+R3 (press both sticks).
6. Gyro aiming uses the Deck's own gyro, Steam Input or not: Steam's Xbox controller has none, so PrimeRecomp reads
   the Deck's controller directly for its motion only (read-only: Steam Input and your layout stay in charge of the
   buttons and sticks). Pick it in the game: pause, Options -> Controls -> Control Scheme -> Hybrid (sticks, aiming
   by motion) or Pointer. The PrimeRecomp menu's Gameplay tab says "the Steam Deck's own gyro" when it's in use; a
   controller with a gyro of its own (DualSense, Switch Pro, Steam Controller...) takes over while it's the one in
   use, through Steam Input too (its own gyro is read the same way).

To keep those 8 GB on the SD card instead, move `~/.local/share/primerecomp` there before the setup and leave a
link in its place (`ln -s /run/media/deck/<card name>/primerecomp ~/.local/share/primerecomp`), or keep the AppImage on
the card with an empty `portable.txt` next to it ([portable](#running-the-appimage) below). The folder picker is a
desktop file dialog, which is why the setup is done in Desktop Mode. The log is
`~/.local/share/primerecomp/primerecomp.log`: attach it to bug reports.

### Performance on the Deck
On its first start on a Deck (no `primerecomp.ini` yet) PrimeRecomp picks its **steady 30 fps** preset: 30 fps at
full game speed, rendered at 1280 x 720, 4x texture filtering, no anti-aliasing. The Graphics tab has both presets
under "Steam Deck": **Preset: steady 30 fps** and **Preset: 60 fps** (960 x 540 scaled up with AMD FSR 1, 2x
filtering). Either can be changed afterwards like any option.

Display -> **Show FPS** shows the frame rate and, below it, what a frame takes in milliseconds: GAME (the game's world
update), RENDER (the game's drawing and PrimeRecomp's translation of it to Vulkan, on the CPU) and GPU. The largest is
the limit: a lower internal resolution helps only when GPU is the largest. The log has the same figures every two
seconds (`per frame: game ... render ... gpu ... ms` on the `[vk] t=` lines).

Below 60 fps the game keeps its full speed (down to 20 fps): each frame runs as many of the game's 1/60 s steps as
the time it took. (Before v0.0.3 a frame ran at most one, so 25 fps was 42% speed - slow motion.)

What made v0.0.2 slow on Linux, measured on Windows with its page write tracking turned off
(`LARECOMP_NO_WRITE_WATCH=1`, which is how Linux runs): sparse (streamed) textures were copied out and hashed whole
every eighth frame to see whether they changed (~5 ms a frame on an i9 - a sample of their bytes decides now); and
the game's fence polls (each frame, for its exposure readback and its frame fences) waited for the GPU to finish, so
the CPU and the GPU took turns instead of working at the same time (now a poll answers at once; the readback lands
in guest memory when its submission is done).

Measured on a Steam Deck itself, the largest cost was one Windows can't show: the guest heap (3.3 GB) was given to
the GPU as host memory, an amdgpu "userptr" buffer, whose every page the kernel walks again at each submission that
uses it - ~5 ms a submission, ~15 ms a frame. Where `/dev/udmabuf` is usable (SteamOS: yes) the heap is now shareable
memory handed to the GPU as dma-bufs, ordinary GPU memory; and with that, Linux has page write tracking too
(userfaultfd + PAGEMAP_SCAN, Linux 6.7+), so texture checks skip unwritten memory and the vertex cache is on, as on
Windows. On the Deck's frigate: the render thread's time per frame 15.2 -> 8.4 ms (holding 60 fps with headroom).
`LARECOMP_NO_DMABUF=1` / `LARECOMP_NO_WRITE_WATCH=1` turn them off.

## Running the AppImage
    chmod +x PrimeRecomp-<version>-linux-x86_64.AppImage
    ./PrimeRecomp-<version>-linux-x86_64.AppImage

Needs: a distribution with glibc 2.35 or newer (Ubuntu 22.04, Debian 12, Fedora 36, Arch, ...), a Vulkan 1.1 driver or newer
(Mesa RADV / ANV / NVK / Turnip / Asahi Honeykrisp, or NVIDIA's), and on x86-64 a CPU with SSE4.2 (2008 or newer;
with AVX2, 2013 or newer, the game code is built to run faster).
The start screen asks for the folder with your own game files and sets them up.

Everything the app writes lives in `~/.local/share/primerecomp` (`$XDG_DATA_HOME/primerecomp`): game files (`extracted/`),
saves, settings (`primerecomp.ini`), shader caches, imported fonts. Started without a terminal the log is
`~/.local/share/primerecomp/primerecomp.log` (from a terminal it prints there instead; the run before is
`primerecomp.previous.log`). `LARECOMP_DATA_ROOT=<dir>` uses another folder.

Portable: with a file named `portable.txt` next to the AppImage (its contents don't matter), or a set-up game's
`extracted/` folder there, everything above lives in the AppImage's own folder instead, wherever PrimeRecomp is started
from. To keep a setup and saves you already have, move what's in `~/.local/share/primerecomp` into that folder first;
otherwise the start screen asks for the game files again.

Controllers work as on the other systems (SDL3's gamepad support, bundled): Xbox, PlayStation (DualShock 4,
DualSense), Switch Pro / Joy-Con, 8BitDo and other pads through the kernel's drivers, plugged in or paired while the
game runs. For SDL's own drivers (rumble, LEDs and gyro on PlayStation / Switch pads) the user needs access to
`/dev/hidraw*`, which most distributions give with Steam's udev rules (`steam-devices`, or Steam installed); without
them the controller still works through the kernel driver. Started from Steam with Steam Input on, the game sees
Steam's virtual Xbox controller (its A confirms in menus).

If the AppImage won't start with a FUSE error, install your distribution's `fuse3` package (the AppImage runtime
needs `fusermount3`), or run it as `./PrimeRecomp-...-linux-x86_64.AppImage --appimage-extract-and-run`.

## Building from source
Ubuntu / Debian packages (other distributions: the same libraries under their names; SDL3 3.2 or newer):

    sudo apt install clang lld make pkg-config python3-venv libsdl3-dev libavformat-dev libavcodec-dev \
        libavutil-dev libswscale-dev libvulkan-dev libshaderc-dev libvulkan-memory-allocator-dev glslc vulkan-tools

Then from the repo root:

    python3 -m venv tools/venv && tools/venv/bin/pip install lz4 capstone unicorn
    make -j         # the start screen only (no game code yet): set up the game files there, or put extracted/ here
    make gen        # once: build the game from its source in decomp/ and your own game files
    make -j         # -> build/primerecomp and the game code library build/primegame.so
    make decomp     # after a change in decomp/, then make -j again
    make native     # x86-64 only: the same source for the PC's own processor, faster (below)

`make native` compiles the same source for x86-64 processors with AVX2 (a few minutes): the game then runs as this
processor's own code instead of the recompiled one, which halves the time its logic takes (`LARECOMP_NATIVE=0` goes back to
the recompiled one, to compare). Packages need it: Setup then only recompiles the console's system library.

The game's source needs clang 20 or newer. Ubuntu 24.04's `clang` is 18: there, install `clang-20 lld-20` too and give
`DECOMP_CLANG=clang-20 DECOMP_LLD=ld.lld-20` to `make gen`, `make decomp` and
`make native`.

Run `./build/primerecomp` from the repo root: with `extracted/` in the starting folder it uses that folder for
everything (dev mode) instead of `~/.local/share/primerecomp`.

`ARCH` picks the target, separately from the OS: the generated code differs per arch (aarch64 runs the guest's
FP/SIMD as inline asm, like Apple Silicon; x86-64 lowers it to C with `-march=x86-64-v3`, like Windows). `make gen`
passes the matching `--simd`. A cross build (`ARCH=aarch64` on an x86-64 machine, `SYSROOT=<arm64 root filesystem>`)
keeps its own `generated-aarch64/` and `build/aarch64/`. Distributions that name shaderc's library
`libshaderc_shared.so` need `SHADERC=-lshaderc_shared`.

## AppImages
Needs podman, and for aarch64 QEMU user emulation with binfmt (`sudo apt install podman qemu-user qemu-user-binfmt`).

    make appimage                # this machine's arch -> build/dist/PrimeRecomp-<version>-linux-<arch>.AppImage
    make appimage ARCH=aarch64   # cross-compiled from x86-64 (natively on an arm64 machine, below)
    make appimages               # both

On an arm64 machine the aarch64 AppImage is built natively, all in the arm64 container (no sysroot, no QEMU). That
includes an Apple Silicon Mac: `brew install podman`, `podman machine init --cpus 12 --memory 16384 --now`, then
`tools/linux/appimage.sh aarch64` from the checkout (in your home folder, which the podman VM shares).

Everything is built in Ubuntu 22.04 containers (`tools/linux/Containerfile`), so the result runs on glibc 2.35+:
SDL3, an LGPL-only FFmpeg (only the movie codecs, as on Windows / macOS), and shaderc from pinned sources
(`tools/linux/build_deps.sh`), then the game against them (`tools/linux/package.sh`). aarch64 is cross-compiled in
the amd64 container against the arm64 image's root filesystem (`build/linux/aarch64/sysroot`). The game code generator
helper (`tools/linux/gen_helper.sh`, PyInstaller) is frozen in a container of its own arch (on arm64 under QEMU). No
game code goes in: the start screen's setup generates and compiles it on the player's machine (`primegen`, `zig cc`).
From Windows, the same works inside WSL2 (Ubuntu with `podman` installed; build from a copy of the checkout on the
WSL file system, not under `/mnt`).

The AppImage holds `primerecomp`, `primegen/`, `zig/`, the start screen font and the bundled libraries (SDL3,
FFmpeg, shaderc). Not bundled: glibc, libstdc++, the Vulkan loader and the GPU drivers (always the system's). No game
files or fonts.

## Differences from macOS / Windows
- Platform layer `runtime/platform/linux.c`: like macOS, the guest window (0x70_0000_0000..0x73_2000_0000) is one
  read/write mapping (`MAP_NORESERVE`), crashes are caught with `sigaction` on an alternate stack.
- The HLE / service / reset tables are ELF sections found through the linker's `__start_` / `__stop_` symbols.
- Renderer: the Windows Vulkan backend unchanged. The guest heap is a memfd imported as udmabuf dma-bufs in one
  sparse buffer (platform/linux.c plat_guest_shared, exec.c gmem_import_dmabuf) and page write tracking is
  userfaultfd's asynchronous write protection read with PAGEMAP_SCAN (as Wine's GetWriteWatch; Windows:
  `MEM_WRITE_WATCH`). Without `/dev/udmabuf` access, or before Linux 6.7, the heap is a host-pointer import as before,
  with no write tracking: the vertex / index data is read in place (crossing PCIe on a discrete GPU) and texture
  changes are found by sampling (runtime/nvn/vulkan/textures.c).
- Without the user's Switch fonts the game text uses DejaVu Sans (TrueType; the game's font engine can't use CFF
  fonts such as Noto Sans CJK).
- Pages: 4K and 16K kernels (Asahi) work; 64K-page kernels (some ARM servers) are not supported.

## Testing on ARM (aarch64): what to report
The aarch64 AppImage is experimental: built on x86-64, only its start screen has run (emulated): reports from real hardware
(Asahi Linux, Snapdragon laptops, Raspberry Pi 5 and other boards) are what tells whether it works. Please include:

1. **Distribution and kernel**: `cat /etc/os-release | head -3; uname -r; getconf PAGESIZE`
2. **GPU and Vulkan driver**: `vulkaninfo --summary` (package `vulkan-tools`); at least the devices section with
   `deviceName`, `driverName` and `driverInfo`.
3. **What happened**: start screen? extraction? in game? where it stopped, any visual problems (screenshots help).
   With a controller: its model, and whether it works (the log names it: `[input] gamepad: ...`).
4. **The log**: `~/.local/share/primerecomp/primerecomp.log` (or the terminal output when started from a terminal).
   A crash writes `*** signal ...` and a backtrace there; attach the whole file.
5. **A crash backtrace with gdb** when the log's isn't enough:

       ./PrimeRecomp-<version>-linux-aarch64.AppImage --appimage-extract    # -> squashfs-root/
       cd ~/.local/share/primerecomp
       gdb -batch -ex 'handle SIGSEGV nostop noprint pass' -ex run -ex 'thread apply all bt 20' \
           --args ~/squashfs-root/usr/bin/primerecomp > gdb.txt 2>&1

   (Adjust the `squashfs-root` path to where you extracted it. The game itself uses SIGSEGV for memory watches, hence
   the `handle` line; a real crash still ends in the backtrace. Attach `gdb.txt`.)
