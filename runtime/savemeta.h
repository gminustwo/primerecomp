// PrimeRecomp's own metadata kept with the game's save (runtime/savemeta.c).
//
// Achievements and the latest play's completion are stored in save/save_0/primerecomp.dat, beside the game's
// save.bin, so a save carries them and SaveServ syncs them with it. The file is written atomically, only while the
// game has a save to carry it (a metadata-only folder is never a save), and is hidden from the game's own directory
// listing (runtime/services/fs.c).
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "completion.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { SAVEMETA_MAX_ACH = 64, SAVEMETA_ID_MAX = 64 };

typedef struct {
    char id[SAVEMETA_ID_MAX];  // the achievement's stable id (runtime/achievements.h)
    int64_t when;              // Unix time it was earned
} SaveMetaAch;

typedef struct {
    int n_ach;
    SaveMetaAch ach[SAVEMETA_MAX_ACH];
    bool has_completion;
    Completion completion;
} SaveMeta;

// The whole metadata file. exists: false when there is none yet (out is from the old root .txt files, if any).
// false: the file is there but couldn't be read or is corrupt (savemeta_file_error() says so).
bool savemeta_read(SaveMeta *out, bool *exists);
bool savemeta_file_error(void);

// Replace one section, preserving the other. true: written, or kept until the game has a save to write it beside.
bool savemeta_write_achievements(const SaveMetaAch *ach, int n);
bool savemeta_write_completion(const Completion *c, bool present);

// Write changes held back for a save that didn't exist yet (runtime/services/fs.c, after the game's Commit).
void savemeta_flush(void);

// Forget the in-memory copy: the next read starts from the file again (a save was imported).
void savemeta_reload(void);

// The game's save.bin exists: the metadata has a save to belong to.
bool savemeta_has_save(void);

// For logs and tests.
const char *savemeta_path(void);

#ifdef __cplusplus
}
#endif
