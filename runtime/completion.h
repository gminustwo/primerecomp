// Completion (issue #101): how much of the game the latest play has found - the items as the game counts them, the
// Log Book's scans, each area's rooms explored - read from the game's own data as it's played (runtime/hle/
// achievements.c, with the achievements' readers, whether achievements are on or not) and kept in
// save/save_0/primerecomp.dat with the save (runtime/savemeta.c), so the start screen shows it too. The menu's
// Completion tab: runtime/ui/achievements_ui.mm.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { COMPLETION_AREAS = 7 };  // the Frigate Orpheon, Tallon Overworld, ... Impact Crater

typedef struct {
    int64_t when;             // Unix time it was last read in play
    int difficulty;           // 0 Casual, 1 Normal, 2 Hard; -1 not known
    double play_time;         // seconds, as the game shows it
    int items_pct;            // the game's item percentage (its Inventory's)
    int missiles;             // capacity, of 250: the Missile Launcher's 5 and 49 expansions of 5
    int energy_tanks;         // of 14
    int power_bombs;          // capacity, of 8: the Power Bomb's 4 and 4 expansions of 1
    uint32_t upgrades;        // bit per upgrade the item percentage counts (completion_upgrade_name), 18 of them
    uint16_t artifacts;       // bit per Chozo Artifact (completion_artifact_name), 12
    int scans_done, scans_total;  // the Log Book's (scans_total 0: not known)
    int rooms_visited[COMPLETION_AREAS], rooms_total[COMPLETION_AREAS];  // (rooms_total 0: not known)
    bool mapped[COMPLETION_AREAS];  // its map station used
} Completion;

// The latest play's (from primerecomp.dat before any play this run). false: none known.
bool completion_get(Completion *out);
const char *completion_area_name(int area);
int completion_upgrade_count(void);           // (18)
const char *completion_upgrade_name(int i);
const char *completion_artifact_name(int i);  // (0-11: Truth ... Newborn)

#ifdef __cplusplus
}
#endif
