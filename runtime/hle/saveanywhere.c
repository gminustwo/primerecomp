// Save here (F1 -> Quit tab, or F5): the game's own save, from any room, not only at a save station.
// The game's autosave (CStateManager::StartAutoSave, which the debug LARECOMP_AUTOSAVE_AT in runtime/hle/game.c
// also calls) writes the current slot. Loading a save starts in the room its header names, which CGameState::PreSave
// sets: done here as the game's own "save game at point" does it (save_now). (Not the world state's desired area,
// +0x40, which LARECOMP_SAVE_AREA sets, nor SetInitialState alone: neither reaches the save - checked on the Deck.)
// Runs from CStateManager::BeginFrame (rt_debug_autosave, the state
// manager in x0), between frames, on the game thread; the menu and the key only ask for it.
// Not while the game isn't in play (its pause screens, the map, a load, the title), in a cutscene, or with Samus dead.
//
// Back to the same spot (g_settings.save_here_exact): the save itself only knows the room, so where Samus stood (her
// transform, the world, the room and the save slot) goes to save_here.txt in the save folder, beside the game's own
// save_0/, once the save is committed. After a save is loaded (save.bin read, or a new player), the first moments of
// play in that world and room, in that slot, teleport her there (CPlayerMP1::Teleport, as LARECOMP_TELEPORT does). Any
// other save (a save station) removes the file: that save starts at its own room's start point as usual. Not for a
// save made in the Morph Ball (a tunnel would hold a standing Samus): that one starts at the room's start point.
// Not during the frigate's self-destruct countdown either: the save doesn't hold it.
// Frame counts below are at 60 fps, scaled to the frame rate (frames()). (test) LARECOMP_SAVE_HERE_AT=<frame>: Save
// here asked for at that frame, as F5 does.
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../hle.h"
#include "../platform.h"
#include "../settings.h"

#define GUEST_PTR_OK(p) ((p) >= GUEST_LO && (p) < GUEST_HI && !((p) & 7))
#define CINEMATIC_FRAMES 30   // (a cutscene seen this recently: no save - checked each frame of one, at any rate)
#define REQUEST_FRAMES 120    // (a request not run within this many frames - no game running - is dropped)
#define SETTLE_FRAMES 120     // (after a load: frames of play in the saved room before the teleport - its collision up)
#define GIVE_UP_FRAMES 900    // (after a load: frames of play without reaching the saved room, then no teleport)
#define COMMIT_FRAMES 600     // (a save of ours not committed within this many frames: the game didn't save)
#define SPOT_NAME "save_here.txt"
#define GAME_SLOT 0xffa9c     // (CGameState: the save slot - CGameState::SetSaveSlot)

typedef struct { uint8_t world[16], area[16]; float xf[12]; int slot; } Spot;

static _Atomic uint64_t g_request;     // the frame it was asked for (+1; 0: none), not run yet
static _Atomic uint64_t g_waiting;     // the frame our save started (0: none): its commit not seen yet
static _Atomic uint64_t g_cinematic;   // the frame a cutscene was last seen (save_here_cinematic_frame)
static _Atomic int g_loaded;           // save.bin was read: a save is being loaded (save_here_save_read)
static Spot g_pending;                 // where Samus stood at the request (written at its commit)
static bool g_pending_ok;
static char g_status[96];              // what the menu row shows (save_here_status)
static uint8_t *g_id;                  // (guest memory: the room PreSave takes by reference)
static float *g_xf;                    // (guest memory: the transform Teleport takes)
static char g_spot[1100];              // the spot file: beside the save's save_0/ (set from the save's own path)
static uint64_t g_last_player;         // after a load (restore_frame): the player last seen,
static int g_armed, g_in_play, g_in_room;  // and the teleport waiting for the saved room

// (the game torn down for a reboot in place: its guest memory, g_id and g_xf among it, is wiped, and its player gone)
RT_ON_RESET(save_here_reset) {
    g_id = NULL, g_xf = NULL;
    g_last_player = 0;
    g_armed = g_in_play = g_in_room = 0;
    atomic_store(&g_request, 0);
    atomic_store(&g_waiting, 0);
}

extern uint64_t vk_frame_counter(void);
extern bool game_in_play(void);
extern uint64_t game_player(void);
extern uint64_t g_world_state;
extern int game_frame_rate(void);

// A frame count at 60 fps, at the frame rate in use (a second is a second at 240 too)
static uint64_t frames(uint64_t at60) {
    int r = game_frame_rate();
    return at60 * (uint64_t)(r > 0 ? r : 60) / 60;
}

// The spot file's place from the save's path (<save folder>/save_0/save.bin): <save folder>/save_here.txt
static void spot_place(const char *save_path) {
    char d[1100];
    snprintf(d, sizeof d, "%s", save_path);
    for (int up = 0; up < 2; up++) {
        char *a = strrchr(d, '/'), *b = strrchr(d, '\\');
        if (b > a) a = b;
        if (!a) return;
        *a = 0;
    }
    snprintf(g_spot, sizeof g_spot, "%s/%s", d, SPOT_NAME);
}

static void set_status(const char *s) { snprintf(g_status, sizeof g_status, "%s", s); }

static void hex(char *out, const uint8_t *b) {
    for (int i = 0; i < 16; i++) snprintf(out + 2 * i, 3, "%02x", b[i]);
}

// The actor's world transform: 3x4 rows, the translation in column 3 (as runtime/hle/game.c player_transform)
static float *player_transform(uint64_t player) {
    uint64_t e = GUEST_PTR_OK(player) ? LD64(player + 8) : 0, t = GUEST_PTR_OK(e) ? LD64(e + 0x20) : 0,
             m = GUEST_PTR_OK(t) ? LD64(t + 0x40) : 0;
    return m ? (float *)(uintptr_t)m : NULL;
}

static uint64_t game_state(void) {
    uint64_t gs = LD64(guest_sym("gpGameState"));
    return GUEST_PTR_OK(gs) ? gs : 0;
}

// ---- the spot file
static void spot_write(const Spot *s) {
    if (!g_spot[0]) return;
    char tmp[1110];
    snprintf(tmp, sizeof tmp, "%s.tmp", g_spot);
    FILE *f = fopen(tmp, "w");
    if (!f) { LOG("[save here] can't write %s\n", SPOT_NAME); return; }
    char w[33], a[33];
    hex(w, s->world), hex(a, s->area);
    fprintf(f, "slot %d\nworld %s\narea %s\nxf", s->slot, w, a);
    for (int i = 0; i < 12; i++) fprintf(f, " %.9g", s->xf[i]);
    fprintf(f, "\n");
    bool ok = fflush(f) == 0;
    fclose(f);
    if (!ok || !plat_replace_file(tmp, g_spot)) { remove(tmp); remove(g_spot); }
}

static bool spot_read(Spot *s) {
    FILE *f = g_spot[0] ? fopen(g_spot, "r") : NULL;
    if (!f) return false;
    char w[40] = "", a[40] = "";
    bool ok = fscanf(f, "slot %d world %32s area %32s xf", &s->slot, w, a) == 3 && strlen(w) == 32 && strlen(a) == 32;
    for (int i = 0; ok && i < 12; i++) ok = fscanf(f, "%f", &s->xf[i]) == 1;
    fclose(f);
    for (int i = 0; ok && i < 16; i++) {
        unsigned u = 0, v = 0;
        sscanf(w + 2 * i, "%2x", &u), sscanf(a + 2 * i, "%2x", &v);
        s->world[i] = (uint8_t)u, s->area[i] = (uint8_t)v;
    }
    return ok;
}

// ---- asking
void save_here_request(void) {
    atomic_store(&g_request, vk_frame_counter() + 1);
    set_status("Saving...");
    LOG("[save here] asked for\n");
}

// A request older than REQUEST_FRAMES is dropped (the start screen, a long load): it never saves later by surprise.
static bool expired(void) {
    uint64_t r = atomic_load(&g_request);
    if (!r || vk_frame_counter() + 1 <= r + frames(REQUEST_FRAMES)) return false;
    if (atomic_compare_exchange_strong(&g_request, &r, 0)) {
        set_status("Not now: only while playing");
        LOG("[save here] not run: no gameplay frame came\n");
    }
    return true;
}

// (the menu row's value: "" before the first one)
const char *save_here_status(void) {
    expired();
    return g_status;
}

// (runtime/hle/game.c rt_skip_cinematics: the game asks whether a cutscene may be skipped - one is playing)
void save_here_cinematic_frame(void) {
    uint64_t now = vk_frame_counter(), was = atomic_exchange(&g_cinematic, now);
    if (now > was + CINEMATIC_FRAMES) LOG("[save here] cutscene from frame %llu\n", (unsigned long long)now);
}

// (runtime/services/fs.c: save.bin read from its start - a save loaded, or about to be. Not a read in play or during
// a save of ours: a save may read the file first, and the pause screen holds no load)
void save_here_save_read(const char *path) {
    spot_place(path);
    if (game_in_play() || atomic_load(&g_waiting)) return;
    atomic_store(&g_loaded, 1);
}

// (runtime/services/fs.c commit_files: a save file committed)
void save_here_committed(const char *path) {
    const char *name = strrchr(path, '/');
    if (!name || strcmp(name + 1, "save.bin")) return;
    spot_place(path);
    if (!atomic_exchange(&g_waiting, 0)) {  // (someone else's save: a save station, the options)
        if (!remove(g_spot)) LOG("[save here] another save: %s removed, it loads at its own start point\n", SPOT_NAME);
        return;
    }
    if (g_pending_ok) spot_write(&g_pending);
    else remove(g_spot);
    time_t t = time(NULL);
    struct tm tm;
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char s[80];
    snprintf(s, sizeof s, "Saved at %02d:%02d%s", tm.tm_hour, tm.tm_min, g_pending_ok ? "" : " (room start)");
    set_status(s);
    LOG("[save here] committed %s%s\n", path, g_pending_ok ? ", spot noted" : ", no spot (in the Morph Ball)");
}

// ---- saving
static const char *why_not(uint64_t mgr) {
    if (!game_in_play()) return "Not now: only while playing";
    // the frigate's self-destruct countdown (CStateManagerGameLogicMP1 +0xb38, seconds left; runtime/hle/achievements.c)
    uint64_t logic = GUEST_PTR_OK(mgr) ? LD64(mgr + 0x4e0150) : 0;
    if (GUEST_PTR_OK(logic) && LD64(logic) == guest_sym("_ZTV25CStateManagerGameLogicMP1") + 0x10) {
        float left;
        memcpy(&left, (const void *)(uintptr_t)(logic + 0xb38), 4);
        if (left > 0) return "Not now: the self-destruct countdown is running";
    }
    uint64_t now = vk_frame_counter(), cin = atomic_load(&g_cinematic);
    if (cin && now <= cin + CINEMATIC_FRAMES) return "Not now: a cutscene is playing";
    uint64_t gs = game_state(), ps = gs ? LD64(gs + 0x20) : 0;
    if (!GUEST_PTR_OK(ps) || !(LD8(ps) & 1)) return "Not now: Samus isn't alive";
    if (!GUEST_PTR_OK(g_world_state)) return "Not now: no room yet";
    static const uint8_t zero[16];
    if (!memcmp((const uint8_t *)(uintptr_t)g_world_state + 0x10, zero, 16)) return "Not now: no room yet";
    return NULL;
}

static void save_now(Cpu *c) {
    uint8_t *ws = (uint8_t *)(uintptr_t)g_world_state;
    uint64_t gs = game_state(), pl = game_player(), mgr = c->x[0];
    const float *m = player_transform(pl);
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    // What the game's own "save game at point" does (CSettingsMenuManagerGOC::OnAction_SaveGameAtPoint): the game
    // state readied for a save in that room (CGameState::PreSave: the start room - the save's header - and the
    // slot), the inventory committed (CPlayerState::CommitInventory, level 3), then CStateManager::StartAutoSave. The
    // room as the game's autosave takes it (CSaveGameInterfaceMP1::UpdateBaseGameStateForSave: the state manager's
    // CGameAreaManager, +0x4e0140, GetCurrentAreaAssetId). Loading starts there, at the room's own start point.
    uint64_t areas = LD64(mgr + 0x4e0140), room = 0;
    if (GUEST_PTR_OK(areas)) {
        c->x[0] = areas;
        guest_call(c, guest_sym("_ZNK16CGameAreaManager21GetCurrentAreaAssetIdEv"));
        room = c->x[0];
    }
    *c = *saved;
    guest_call(c, guest_sym("_ZN13CStateManager9GameStateEv"));
    uint64_t game = c->x[0];
    if (!room || room < GUEST_LO || room >= GUEST_HI || !GUEST_PTR_OK(game)) {
        *c = *saved;
        free(saved);
        set_status("Not saved: no room found");
        LOG("[save here] no room (area manager %llx, room %llx, game state %llx): not saved\n",
            (unsigned long long)areas, (unsigned long long)room, (unsigned long long)game);
        return;
    }
    if (!g_id) g_id = hle_alloc(16);
    uint8_t *id = g_id;
    memcpy(id, (const void *)(uintptr_t)room, 16);
    // (the spot: on foot only - +0x4d4 the morph ball state, 0 unmorphed, as runtime/hle/game.c reads it)
    g_pending_ok = gs && m && LD32(pl + 0x4d4) == 0;
    if (g_pending_ok) {
        memcpy(g_pending.world, (const void *)(uintptr_t)gs, 16);
        memcpy(g_pending.area, id, 16);
        memcpy(g_pending.xf, m, sizeof g_pending.xf);
        g_pending.slot = (int)LD32(game + GAME_SLOT);
    }
    char was[33], now[33], cur[33];
    hex(now, id), hex(was, (const uint8_t *)(uintptr_t)(game + 0xffa8c)), hex(cur, ws + 0x10);
    c->x[0] = game, c->x[1] = (uint64_t)(uintptr_t)id;
    guest_call(c, guest_sym("_ZN10CGameState7PreSaveERK9CObjectId"));
    *c = *saved;
    guest_call(c, guest_sym("_ZN13CStateManager9GameStateEv"));
    guest_call(c, guest_sym("_ZN10CGameState11PlayerStateEv"));
    c->x[1] = 3;
    guest_call(c, guest_sym("_ZN12CPlayerState15CommitInventoryEN12NPlayerState17EPersistenceLevelE"));
    LOG("[save here] start room %s (was %s; world state's %s), at %.2f %.2f %.2f, autosave started\n", now, was, cur,
        m ? m[3] : 0.f, m ? m[7] : 0.f, m ? m[11] : 0.f);
    atomic_store(&g_waiting, vk_frame_counter() ? vk_frame_counter() : 1);
    *c = *saved;
    guest_call(c, guest_sym("_ZN13CStateManager13StartAutoSaveEv"));
    *c = *saved;
    free(saved);
}

// ---- back to the spot after a load
static void restore_frame(Cpu *c) {
    static Spot spot;
    uint64_t pl = game_player();
    bool fresh = atomic_exchange(&g_loaded, 0);
    if (pl && pl != g_last_player) g_last_player = pl, fresh = true;  // (a new game instance: loaded, or an elevator)
    if (fresh) {
        g_armed = g_settings.save_here_exact && spot_read(&spot);
        g_in_play = g_in_room = 0;
        if (g_armed) LOG("[save here] a save loaded: back to the saved spot if it starts in that room\n");
    }
    if (!g_armed || !game_in_play()) return;
    if (++g_in_play > frames(GIVE_UP_FRAMES)) {
        g_armed = 0;
        LOG("[save here] not in the saved room: no teleport\n");
        return;
    }
    uint64_t gs = game_state(), now = vk_frame_counter(), cin = atomic_load(&g_cinematic);
    if (!gs || !GUEST_PTR_OK(g_world_state) || memcmp((const void *)(uintptr_t)gs, spot.world, 16) ||
        memcmp((const uint8_t *)(uintptr_t)g_world_state + 0x10, spot.area, 16)) {
        g_in_room = 0;
        return;
    }
    if ((cin && now <= cin + CINEMATIC_FRAMES) || ++g_in_room < frames(SETTLE_FRAMES)) return;
    g_armed = 0;
    float *m = player_transform(pl);
    if (!m || LD32(pl + 0x4d4) != 0) return;
    // (the slot it was saved from: another slot saved in the same room keeps its own start point)
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    guest_call(c, guest_sym("_ZN13CStateManager9GameStateEv"));
    uint64_t game = c->x[0];
    *c = *saved;
    int slot = GUEST_PTR_OK(game) ? (int)LD32(game + GAME_SLOT) : -1;
    if (slot != spot.slot) {
        free(saved);
        LOG("[save here] slot %d loaded, the spot is slot %d's: no teleport\n", slot, spot.slot);
        return;
    }
    if (!g_xf) g_xf = hle_alloc(64);
    float *xf = g_xf;
    memcpy(xf, spot.xf, 48);
    LOG("[save here] slot %d: teleport from %.2f %.2f %.2f to the saved spot %.2f %.2f %.2f\n", slot, m[3], m[7], m[11],
        xf[3], xf[7], xf[11]);
    c->x[0] = pl;
    c->x[1] = (uint64_t)(uintptr_t)xf;
    c->x[2] = saved->x[0];  // (the state manager)
    c->x[3] = 0;
    guest_call(c, guest_sym("_ZN10CPlayerMP18TeleportERK12CTransform4fR13CStateManagerb"));
    *c = *saved;
    free(saved);
}

// Each gameplay frame, from rt_debug_autosave (the state manager in x0; every register put back)
void save_here_frame(Cpu *c) {
    restore_frame(c);
    static long test_at = -2;  // (test) LARECOMP_SAVE_HERE_AT=<frame>
    if (test_at == -2) test_at = getenv("LARECOMP_SAVE_HERE_AT") ? atol(getenv("LARECOMP_SAVE_HERE_AT")) : -1;
    if (test_at >= 0 && (long)vk_frame_counter() >= test_at) test_at = -1, save_here_request();
    uint64_t w = atomic_load(&g_waiting);
    if (w && vk_frame_counter() > w + frames(COMMIT_FRAMES) && atomic_compare_exchange_strong(&g_waiting, &w, 0)) {
        set_status("Not saved: the game didn't save");
        LOG("[save here] the autosave never committed\n");
    }
    if (!atomic_load(&g_request) || expired()) return;
    // (the pause screen or a load: the request waits a moment for play; a cutscene or death cancels it)
    if (!game_in_play()) return;
    atomic_store(&g_request, 0);
    const char *no = why_not(c->x[0]);
    if (no) {
        set_status(no);
        LOG("[save here] %s\n", no);
        return;
    }
    save_now(c);
}
