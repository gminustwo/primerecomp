// Builds the game code library (runtime/gamelib.h) on the player's machine, from their own game files: the generator
// (tools/gen.py; shipped frozen as primegen/) turns exefs/main and exefs/sdk into C, the bundled compiler (zig/) builds
// that into <game_dir>/primegame.*. The C and the objects are deleted afterwards.
#pragma once
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    // now and then, from the calling thread: how far the whole build is (0..1) and what it's doing
    void (*progress)(double fraction, const char *step);
    int jobs;  // compiler processes at once (>= 1)
} GameBuildOpts;

// Builds it (a few minutes). false: why says what went wrong (details in the log).
bool gamebuild_run(const char *game_dir, const GameBuildOpts *opts, char *why, size_t why_size);

// The game code's x86-64 level for this CPU (issue #28): 3 with AVX2, FMA and BMI2 (built -march=x86-64-v3, as the
// Makefile's GENARCH), else 2 (x86-64-v2: SSE4.2 - slower, the ARM fused multiply-adds done in software); 0 on
// other CPUs. LARECOMP_CPU_LEVEL=2 pretends (tests).
int gamebuild_x86_level(void);
// The id file's text for a library built here: GAMELIB_SDK_ID "-sdk" where the game itself runs as this processor's own
// code (gamebuild_native), else GAMELIB_ID, "-v2" after it for an x86-64-v2 build (so a copy moved between an older and
// a newer PC builds its game code again for that one); and "+mods-<hash>" after that when mods switched on have code
// patches (.ips / .pchtxt, built in: switching one on or off builds the game code again)
const char *gamebuild_expected_id(void);
// Whether a library with this id file's text, or with this id compiled into it, serves here
bool gamebuild_id_fits(const char *id);
bool gamebuild_own_id_fits(const char *id);

// True where the game runs compiled for this PC's own processor (x86-64 with AVX2; runtime/native.c): the release has
// its program, and the library needs only the system library's part. LARECOMP_NATIVE=0 turns it off (tests).
bool gamebuild_native(void);
#ifdef __ANDROID__
// Whether the loaded game code is the app's own (gamelib.c; here, as a change to gamelib.h rebuilds everyone's)
bool gamelib_game_shipped(void);
#endif
// Puts that program into the game files' exefs folder, from the release's and the player's own main, unless this
// version's is there already. false: why says what went wrong.
bool gamebuild_native_program(const char *exefs, char *why, size_t why_size);
// Those code patch files (the mods switched on at this start, the lowest first): up to max of them in paths, and how
// many there are - runtime/loader.c applies them to the game's code and data as it loads them.
int gamebuild_code_patches(const char **paths, int max);

// True when the library at path is one this build loads: built with its GAMELIB_ID (the id file next to it; not
// loaded). In runtime/gamelib.c, declared here because gamelib.h is part of GAMELIB_ID (any edit to it has every
// player rebuild the game code after an update).
bool gamelib_current(const char *path);

#ifdef __cplusplus
}
#endif
