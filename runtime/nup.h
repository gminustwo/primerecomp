// Nintendo Switch .nup game packages (runtime/nup.c): the game's files already extracted and packed in one file - the
// exefs and romfs of each title (the base game, an update), each file stored as is or zstd-compressed. No keys: nothing
// in it is encrypted. Setup unpacks the title it needs into its own exefs / romfs folders, as it copies a folder.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    NUP_OK = 0,
    NUP_NOT_PACKAGE,  // not a .nup at all (by its first bytes)
    NUP_UNREADABLE,   // a .nup, but cut short or damaged
    NUP_NO_GAME,      // no title with an exefs/main and a romfs
    NUP_VERSION,      // no title with the wanted build (why: the builds there)
    NUP_WRITE,        // a file couldn't be written (the disk full?)
};

// Whether the file at path starts as a .nup package does.
bool nup_is_package(const char *path);

// Unpacks the title of the package at path whose exefs/main (an NSO) has a module ID starting with want[0..want_n)
// into exefs_dir and romfs_dir (made here). progress(done, total): bytes written so far of all the title's files.
// NUP_OK, or why it couldn't (why: a line for the log and the player).
int nup_extract(const char *path, const uint8_t *want, size_t want_n, const char *exefs_dir, const char *romfs_dir,
                void (*progress)(uint64_t done, uint64_t total), char *why, size_t why_size);

#ifdef __cplusplus
}
#endif
