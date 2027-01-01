# Building PrimeRecomp on Windows (x86-64)

Status: part of main. Builds and runs the game on Vulkan (with your own game files); `make dist` packages the
release zip.

## One-time setup
Run in PowerShell from the repo root:

    powershell -ExecutionPolicy Bypass -File tools\setup_windows.ps1

This installs MSYS2 (UCRT64: clang, lld, make, SDL3, FFmpeg, Vulkan loader + headers, shaderc, Vulkan Memory
Allocator, validation layers), Python 3.12 for the tools (`tools\venv`: unicorn, capstone, lz4) and switches the
clone to LF line endings.

## Build
From an MSYS2 UCRT64 shell, or Git Bash with MSYS2 first on PATH:

    export PATH="/c/msys64/ucrt64/bin:/c/msys64/usr/bin:$PATH"
    make gen        # once: build the game from its source in decomp/ and your own game files (extracted/exefs)
    make -j         # -> build/primerecomp.exe and the game code library build/primegame.dll
    make decomp     # after a change in decomp/, then make -j again
    make native     # the same source for the PC's own processor: faster (below)

`make native` compiles the same source for x86-64 processors with AVX2 (a few minutes): the game then runs as this
processor's own code instead of the recompiled one, which halves the time its logic takes (`LARECOMP_NATIVE=0` goes back to
the recompiled one, to compare). Packages need it: Setup then only recompiles the console's system library.

Without `generated/` only the app is built: the start screen builds the game code itself when you set up the game
files (as for players), given the generator and the compiler (`make gen-helper`, `tools/fetch_zig.sh`).
`make runtime-objs` compiles the runtime only (quick check).

Run from a shell that has `C:\msys64\ucrt64\bin` on PATH (SDL3, FFmpeg, Vulkan, shaderc DLLs).

## Package
    make gen-helper     # the game code generator without Python (build/helper/primegen)
    tools/fetch_zig.sh  # the compiler the start screen builds the game code with (build/zig)
    make dist           # -> build/dist/PrimeRecomp-<version>-windows.zip (no game code inside)

The zip's `PrimeRecomp/` folder holds `primerecomp.exe` (icon from `docs/icon/icon.ico`, via windres),
`primegen/`, `zig/` and the DLLs. No installer: game files, saves and settings are kept next to the exe, so
the folder must be writable (the app says so and quits if it isn't, e.g. under Program Files). A source checkout
with `extracted/` in the starting folder keeps using that folder instead.

## Differences from macOS
- Guest window 0x70_0000_0000..0x73_2000_0000 is reserved with VirtualAlloc and committed per region
  (kernel regions, modules, HLE heap); stray first touches are committed by a vectored exception handler.
- AArch64 FP/SIMD instructions are lowered to C (`gen.py --simd=c`, the default on non-arm64 hosts) instead of
  inline-asm passthrough.
- Renderer: the same on both, Vulkan (runtime/nvn/vulkan; macOS through MoltenVK, docs/macos.md); shaders are
  translated to GLSL and compiled with shaderc. On Windows the Vulkan functions are loaded at startup (`VKGL=1`, the
  default: runtime/nvn/vulkan/vkfn.h), from the system's loader or - for a GPU or driver without Vulkan, or Graphics >
  Graphics API: OpenGL - from runtime/nvn/gl, the part of Vulkan the renderer uses implemented on OpenGL 4.5 (SPIR-V to
  GLSL through SPIRV-Cross, MSYS2's static library). Drivers with Vulkan 1.1 / 1.2 only: runtime/nvn/vulkan/compat.c.
  `make VKGL=0` links the Vulkan loader as before, without the OpenGL renderer.
- "Quit to Start Screen" reboots the game in place on both (runtime/main.c); the only re-exec left is the startup
  retry when the guest window is taken, which on Windows starts a new process and exits.

## Tests
- `tools/test_translate.sh`: shader translator fuzz (GLSL compiles and validates; its MSL comparison takes a
  reference translator from LAS Recomp's history, REF=<commit>, which this repository doesn't have).
- `tools/test_vk_pipelines.sh`: fuzzed shaders through the backend's compile/reflection into real pipelines.
- `LARECOMP_VK_VALIDATION=1` with `VK_ADD_LAYER_PATH` pointing at `C:\msys64\ucrt64\bin`: Khronos validation layer.
- Older drivers on a newer GPU: `LARECOMP_VK_API=1.1` or `1.2` uses the device at that version, and
  `LARECOMP_VK_COMPAT=all` (or any of `rendering,sync2,eds,timeline`) takes compat.c's way for those parts.
- OpenGL: `LARECOMP_RENDERER=opengl` (or `vulkan`) overrides the setting; `LARECOMP_GL_DEBUG=1` reports OpenGL errors
  in the log (synchronous: slow); `LARECOMP_GL_DUMP=<folder>` writes each shader that fails to compile there.
- The guest heap mirrored instead of imported (as on OpenGL): `LARECOMP_VK_GMEM_MIRROR=1`.
- Run test windows directly, not under MSYS `timeout` (it stalls the window).
