// Loads the recompiled game code library (runtime/gamelib.h).
#include "gamelib.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

#include "android_files.h"
#include "gamebuild.h"  // (gamelib_current)
#include "paths.h"
#include "rt.h"

static const GameLibTables *g_tables;
static char g_error[256];
static char g_failed[300];  // (gamelib_failure: a library its id file called current, that didn't load)

// The library's id file (<library>.id, written next to it by the build): its GAMELIB_ID, read without loading it - with
// "-v2" after it for one built for x86-64-v2, which a CPU without AVX2 needs (gamebuild_expected_id)
static bool id_matches(const char *lib) {
    char path[1100], id[128] = {0};
    snprintf(path, sizeof path, "%s.id", lib);
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    size_t n = fread(id, 1, sizeof id - 1, f);
    fclose(f);
    while (n && (id[n - 1] == '\n' || id[n - 1] == '\r')) id[--n] = 0;
    return gamebuild_id_fits(id);
}

static bool exists(const char *p) {
    FILE *f = fopen(p, "rb");
    if (f) fclose(f);
    return f != NULL;
}

// The places to look, in order (gamelib.h). Returns how many were filled.
#define PLACES 4
static int candidates(const char *game_dir, char out[PLACES][1100]) {
    int n = 0;
    const char *env = getenv("LARECOMP_GAME_LIB");
    if (env && *env) snprintf(out[n++], 1100, "%s", env);
    char exe_side[1024];
    if (rt_resource(GAMELIB_NAME, NULL, exe_side, sizeof exe_side) && exists(exe_side))
        snprintf(out[n++], 1100, "%s", exe_side);
    if (game_dir) snprintf(out[n++], 1100, "%s/%s", game_dir, GAMELIB_NAME);
#ifdef __ANDROID__  // (built on the phone: in the app's private folder; game_dir's: brought over from a computer)
    if (android_private_dir()) snprintf(out[n++], 1100, "%s/%s", android_private_dir(), GAMELIB_NAME);
#endif
    return n;
}

bool gamelib_current(const char *path) { return exists(path) && id_matches(path); }

bool gamelib_present(const char *game_dir) {
    if (g_tables) return true;
    char c[PLACES][1100];
    int n = candidates(game_dir, c);
    for (int i = 0; i < n; i++)
        if (gamelib_current(c[i])) return true;
    return false;
}

#ifdef __ANDROID__
// Android mounts the shared storage (the data root, Android/data/<package>/files) without exec: the library is loaded
// from a copy in the app's private folder, made again when its size or time differs. (Only one brought over from a
// computer: the phone's own is built in the private folder.)
#include <sys/stat.h>
static const char *private_copy(const char *path) {
    static char out[1100];
    const char *dir = android_private_dir();
    struct stat a, b;
    if (!dir || !strncmp(path, dir, strlen(dir)) || stat(path, &a) != 0) return path;
    snprintf(out, sizeof out, "%s/copied-%s", dir, GAMELIB_NAME);
    if (stat(out, &b) == 0 && b.st_size == a.st_size && b.st_mtime >= a.st_mtime) return out;
    FILE *in = fopen(path, "rb"), *o = fopen(out, "wb");
    bool ok = in && o;
    static char buf[1 << 20];
    for (size_t n; ok && (n = fread(buf, 1, sizeof buf, in)) > 0;) ok = fwrite(buf, 1, n, o) == n;
    if (in) fclose(in);
    if (o && fclose(o) != 0) ok = false;
    LOG("[gamelib] %s -> %s: %s\n", path, out, ok ? "copied" : "copy failed");
    return ok ? out : path;
}
#endif

#ifdef _WIN32
static void close_lib(HMODULE h) { FreeLibrary(h); }
#else
static void close_lib(void *h) { dlclose(h); }
#endif

static const GameLibTables *open_lib(const char *path) {
#ifdef __ANDROID__
    path = private_copy(path);
#endif
#ifdef _WIN32
    HMODULE h = LoadLibraryA(path);
    if (!h) { snprintf(g_error, sizeof g_error, "can't load %s (error %lu)", path, GetLastError()); return NULL; }
    GameLibEntry entry = (GameLibEntry)(void *)GetProcAddress(h, GAMELIB_ENTRY);
#else
    void *h = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (!h) { snprintf(g_error, sizeof g_error, "%s", dlerror()); return NULL; }
    GameLibEntry entry = (GameLibEntry)dlsym(h, GAMELIB_ENTRY);
#endif
    if (!entry) { snprintf(g_error, sizeof g_error, "%s: not game code", path); close_lib(h); return NULL; }
    const GameLibTables *t = entry();
    if (!t || t->abi != GAMELIB_ABI || !t->id || !gamebuild_own_id_fits(t->id)) {
        // (its id file said otherwise - issue #148: unloaded, so the start screen can build it again over it)
        snprintf(g_error, sizeof g_error, "%s was built for another version (its own id %s, this build's %s)", path,
                 t && t->id ? t->id : "none", GAMELIB_ID);
        close_lib(h);
        return NULL;
    }
    // generated for this build's guest window (rt.h GUEST_WINDOW): each module's functions start just past its base
    static const struct { const char *name; uint64_t base; } mods[] = GAME_MODULES;
    for (uint32_t m = 0; m < t->nmods && m < GAME_NMODULES; m++)
        if (*t->counts[m] && t->addrs[m][0] - mods[m].base >= 0x1000000) {
            snprintf(g_error, sizeof g_error, "%s was generated for the guest window at %llx, this build's is at %llx",
                     path, (unsigned long long)(t->addrs[m][0] & ~0xFFFFFFFull), (unsigned long long)GUEST_WINDOW);
            close_lib(h);
            return NULL;
        }
    return t;
}

#ifdef __ANDROID__
// The system library built on the phone comes without the game's part, which the app carries compiled (libprimemain.so):
// one set of tables from the two. false: that part is missing or another version's.
static bool g_joined;
static bool join_game(void) {
    static GameLibTables both;
    static const uint64_t *addrs[GAME_NMODULES], *counts[GAME_NMODULES];
    static const GuestFn *fns[GAME_NMODULES];
    static const unsigned char *resumable[GAME_NMODULES];
    if (*g_tables->counts[0]) return true;
    char path[1100];
    void *h = android_app_library("libprimemain.so", path, sizeof path) ? dlopen(path, RTLD_NOW | RTLD_LOCAL) : NULL;
    GameLibEntry entry = h ? (GameLibEntry)dlsym(h, GAMELIB_ENTRY) : NULL;
    const GameLibTables *game = entry ? entry() : NULL;
    if (!game || game->abi != GAMELIB_ABI || strcmp(game->id, GAMELIB_ID) || !*game->counts[0]) {
        const char *e = h ? NULL : dlerror();
        snprintf(g_error, sizeof g_error, "the game's own code in this app can't be used: %s", e ? e : "another version's");
        return false;
    }
    for (uint32_t m = 0; m < GAME_NMODULES; m++) {
        const GameLibTables *t = m ? g_tables : game;
        addrs[m] = t->addrs[m], counts[m] = t->counts[m], fns[m] = t->fns[m], resumable[m] = t->resumable[m];
    }
    both = *g_tables;
    both.addrs = addrs, both.counts = counts, both.fns = fns, both.resumable = resumable;
    g_tables = &both;
    return g_joined = true;
}
bool gamelib_game_shipped(void) { return g_joined; }
#endif

// Tried again after a failure (the start screen may have built it since: issue #148); kept once loaded.
bool gamelib_load(const char *game_dir, char *why, size_t why_size) {
    if (!g_tables) {
        g_failed[0] = 0;
        snprintf(g_error, sizeof g_error, "the game code hasn't been built: set up the game files on the start screen");
        char c[PLACES][1100];
        int n = candidates(game_dir, c);
        const char *env = getenv("LARECOMP_GAME_LIB");
        char tried_err[256] = "";  // (the error of one its id file called current: the one that matters)
        for (int i = 0; i < n && !g_tables; i++) {
            if (!exists(c[i])) continue;
            bool given = i == 0 && env && *env;  // LARECOMP_GAME_LIB: loaded as given, the library's own id decides
            if (!given && !id_matches(c[i])) {
                snprintf(g_error, sizeof g_error, "%s was built for another version", c[i]);
                LOG("[gamelib] %s: its id file is for another version\n", c[i]);
                continue;
            }
            g_tables = open_lib(c[i]);
#ifdef __ANDROID__
            if (g_tables && !join_game()) g_tables = NULL;
#endif
            if (!g_tables) {
                LOG("[gamelib] %s: %s\n", c[i], g_error);
                snprintf(tried_err, sizeof tried_err, "%s", g_error);
                if (!given) {  // (its id file is wrong about it: gone, so it's built again - not tried as current again)
                    char idp[1100];
                    snprintf(idp, sizeof idp, "%s.id", c[i]);
                    LOG("[gamelib] %s: %s\n", idp, remove(idp) == 0 ? "removed: the game code is built again" : "couldn't be removed");
                }
            }
            if (g_tables) {
                unsigned long long nf = 0;
                for (uint32_t m = 0; m < g_tables->nmods; m++) nf += *g_tables->counts[m];
                LOG("[gamelib] %s (%llu functions in %u modules)%s\n", c[i], nf, g_tables->nmods,
                    gamebuild_x86_level() == 2 ? ", built for x86-64-v2 (this CPU has no AVX2 / FMA: slower)" : "");
            }
        }
        if (!g_tables && tried_err[0])
            snprintf(g_error, sizeof g_error, "%s", tried_err), snprintf(g_failed, sizeof g_failed, "%s", tried_err);
    }
    if (!g_tables && why) snprintf(why, why_size, "%s", g_error);
    return g_tables != NULL;
}

const GameLibTables *gamelib_tables(void) { return g_tables; }

// The last load's failure of a library its id file called current ("" none): the start screen says it. (Declared where
// it's used, not in gamelib.h: that file is part of the game code's id, GAMELIB_ID - a change there rebuilds everyone's.)
const char *gamelib_failure(void) { return g_failed; }
