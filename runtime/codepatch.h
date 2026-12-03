// Code patches from mods (runtime/codepatch.c): Atmosphere's exefs patches - IPS / IPS32 (<build id>.ips) and
// IPSwitch's .pchtxt (@nsobid-<build id>) - applied to an NSO's memory image. The same files and rules as the
// generator's (tools/nso.py apply_patches), which builds a patch's code changes into the game code: this side applies
// them to the game's code and data as they're loaded (runtime/loader.c), the data being read from the game files at
// each start.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// The patch file at path applied to image (size bytes; offsets count from the NSO's 0x100-byte header) if it's for
// build_id: true, with *changes and *bytes. false: msg says why not (made for another build, not readable).
bool codepatch_apply(const char *path, const uint8_t build_id[32], uint8_t *image, size_t size, int *changes,
                     size_t *bytes, char *msg, size_t msg_size);

#ifdef __cplusplus
}
#endif
