// Save sync (runtime/save_sync.h): the save folder save/save_0 - the game's save.bin, nothing else - goes to the
// player's save server after each save the game commits, and the server's newer save comes down before the game reads
// it, so a PC and a Steam Deck play on from the same save. The engine (runtime/savesync) does the work on its own
// thread; the port's hooks: runtime/main.c (start, before boot, back on the start screen), runtime/services/fs.c
// (around a save's commit), runtime/nvn/vulkan/device.c (at quit), and the Prelaunch / Quit tabs (status, a conflict's
// two answers).
#include "save_sync.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "paths.h"
#include "rt.h"

#ifdef _WIN32
#define SEP "\\"
#else
#define SEP "/"
#endif

const char *rt_version(void);                                     // runtime/ui/launcher.mm
bool playlog_presence(char *world, size_t cap, int *items_pct);  // runtime/hle/playlog.c

static void sync_log(const char *line) { LOG("[sync] %s\n", line); }

// Where the player is, sent with an upload ("Phendrana Drifts, 47% items"): the latest seen in a game (the engine's
// thread asks; playlog_presence is made for another thread's reads)
static const char *sync_note(void) {
    static char note[160];
    char world[96];
    int pct;
    if (playlog_presence(world, sizeof world, &pct)) snprintf(note, sizeof note, "%s, %d%% items", world, pct);
    return note;
}

// A scripted or screenshot test run: sync stays off (its saves are scratch copies), unless LARECOMP_SYNC_TEST=1 (a
// test of the sync itself, against a test server)
static const char *test_marker(void) {
    static const char *const vars[] = {
        "LARECOMP_INPUT", "LARECOMP_HOST_INPUT", "LARECOMP_BIND_TEST", "LARECOMP_NO_USER_INPUT", "LARECOMP_HIDDEN",
        "LARECOMP_LAUNCHER_SHOT", "LARECOMP_LAUNCHER_AUTOPLAY", "LARECOMP_LAUNCHER_KEYS", "LARECOMP_LAUNCHER_EXTRACT",
        "LARECOMP_LAUNCHER_SETUP", "LARECOMP_LAUNCHER_DELETE", "LARECOMP_WINDOW_SHOT", "LARECOMP_EXIT_AFTER_SHOT",
        "LARECOMP_SHOT_AT", "LARECOMP_SCREENSHOT_EVERY", "LARECOMP_REBOOT_AT", "LARECOMP_UPDATE_FROM",
        "LARECOMP_UPDATE_AUTO", "LARECOMP_SAVE_DIR", "LARECOMP_KBD_AUTO"};
    for (size_t i = 0; i < sizeof vars / sizeof *vars; i++)
        if (getenv(vars[i])) return vars[i];
    return NULL;
}

static bool is_absolute(const char *p) {
    return p[0] == '/' || p[0] == '\\' || (p[0] && p[1] == ':');
}

void save_sync_start(void) {
    const char *root = rt_data_root();
    char cfg[1200];
    snprintf(cfg, sizeof cfg, "%s" SEP "save_server.json", root);
    struct stat st;
    if (stat(cfg, &st) != 0) return;  // (off: nothing of it anywhere)
    const char *marker = test_marker(), *forced = getenv("LARECOMP_SYNC_TEST");
    if (marker && !(forced && atoi(forced))) {
        LOG("[sync] off: a test run (%s)\n", marker);
        return;
    }
    // the folder the game mounts as its save (runtime/services/fs.c: <save dir>/save_<type>, the game's is type 0)
    char base[1100], save_dir[1200];
    const char *env = getenv("LARECOMP_SAVE_DIR");
    if (env && *env && is_absolute(env)) snprintf(base, sizeof base, "%s", env);
    else if (env && *env) snprintf(base, sizeof base, "%s" SEP "%s", root, env);
    else snprintf(base, sizeof base, "%s" SEP "save", root);
    snprintf(save_dir, sizeof save_dir, "%s" SEP "save_0", base);
    char version[64];
    snprintf(version, sizeof version, "Reprimed %s", rt_version());
    // (the game's working copies mid-save: runtime/services/fs.c, never a save of their own)
    static const char *const skip[] = {"*.pending", NULL};
    RecompSavesSetup s = {0};
    s.game = "primerecomp";  // (the saves' name on the server: the port's own until v1.0.0, so they stay found)
    s.set = "saves";
    s.user_dir = root;
    s.save_dir = save_dir;
    s.skip = skip;
    s.port_version = version;
    s.log = sync_log;
    s.note = sync_note;
    recomp_saves_start(&s);
}
