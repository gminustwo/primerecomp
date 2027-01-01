// Cheats (the menu's Cheats tab): the hint timer, infinite energy, missiles and power bombs, Hard difficulty without
// finishing the game. All from the runtime, on
// the game's own data: the game code players built stays as it is (no patch, no new game code id).
#include <math.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../hle.h"
#include "../platform.h"
#include "../settings.h"

#define GUEST_PTR_OK(p) ((p) >= GUEST_LO && (p) < GUEST_HI && !((p) & 7))

// The player's state (CPlayerStateMP1): the game state (gpGameState, CGameStateMP1) holds it at +0x20 as an rc_ptr
// (CGameStateMP1::GetPlayerState). In it: +0x00 bit 0 alive (CPlayerStateMP1::Kill clears it), +0x0c the energy
// (CHealthInfoMP1: the energy, then the knockback resistance), +0x2c + 8 * item an item's amount and +0x30 + 8 * item
// its capacity (GetItemAmount / GetItemCapacity). Items (CPlayerStateMP1::EItemType): 4 missiles, 7 power bombs, 24
// energy tanks; the full energy is 99 + 100 per tank (GetMaxHealth).
enum { ITEM_MISSILES = 4, ITEM_POWER_BOMBS = 7, ITEM_ENERGY_TANKS = 24 };

static uint64_t game_state(void) {
    uint64_t gs = LD64(guest_sym("gpGameState"));
    return GUEST_PTR_OK(gs) ? gs : 0;
}

static uint64_t player_state(void) {
    uint64_t gs = game_state(), ps = gs ? LD64(gs + 0x20) : 0;
    return GUEST_PTR_OK(ps) ? ps : 0;
}

static float full_energy(uint64_t ps) { return (float)(int32_t)LD32(ps + 0x2c + 8 * ITEM_ENERGY_TANKS) * 100 + 99; }

static void refill(uint64_t ps, int item) {
    int32_t *amount = (int32_t *)(uintptr_t)(ps + 0x2c + 8 * item), cap = amount[1];
    if (cap > 0 && *amount < cap) *amount = cap;
}

// ---- Infinite energy
// Damage takes the energy off in CStateManagerGameLogicMP1::ApplyLocalDamage: the damagee's CHealthInfo, less the
// damage; Samus dies when it reaches 0. With the cheat on, that function gets a stand-in with plenty of energy instead
// of Samus' own (reprimed_player_hit in decomp/include/Reprimed.hpp). The hit still lands - the flash, the sound, the
// knockback - and her energy stays where it was, even for a hit bigger than it. Everything else that asks (the HUD,
// ApplyDamage before and after) gets her own. cheats_frame also keeps the energy full, for anything that takes it off
// some other way.
static float *g_stand_in;  // (guest memory: the game writes the reduced energy there)

RT_ON_RESET(cheats_reset) { g_stand_in = NULL; }

_Atomic unsigned g_player_hits;  // hits on Samus (runtime/hle/achievements.c: Meta Ridley's challenge), the cheat on or off

uint64_t cheats_player_hit(uint64_t health) {  // (Samus' CHealthInfoMP1; the one to take the damage from)
    atomic_fetch_add(&g_player_hits, 1);
    if (!g_settings.inf_energy) return health;
    if (!g_stand_in) g_stand_in = hle_alloc(16);
    const float *own = (const float *)(uintptr_t)health;
    g_stand_in[0] = 10000.0f;  // (small enough that a 0.01 tick of heat damage still counts as a hit: float steps)
    g_stand_in[1] = own[1];
    return (uint64_t)(uintptr_t)g_stand_in;
}

// ---- Unlock Hard difficulty (issue #64)
// The new-game Difficulty screen lists Hard once the game has been finished. The ending (CScriptSpecialFunctionMP1)
// makes gallery item 60 selectable (NGalleryItemsMP1 0x3c, "Metroid Prime completed": CSystemStateMP1::
// IsMetroidPrimeCompleted); the game copies its gallery items into the shared option store (CGameOptions, an enum
// option each: CGameOptionsMP1::PushToBaseGameOptions, whose table (skGalleryItems) has their keys and
// the state values at +0x14c: 0 locked, 1 new, 2 seen) and saves the store; the title menus' scripts read item 60 there.
// With the cheat on, on the title menus (CFrontEndManagerGOC::Think, called through a pointer: hle_override) item 60
// still locked in the store becomes "seen": Hard is listed, without the game's "Hard Mode Unlocked!" message (that's
// "new"). Checked each title frame, as loading the save puts the saved value back. The game saves the store with it
// (on the save slot screen), as after a real finish: Hard stays once the cheat is off, and the game counts as finished
// once - finishing it on Normal later takes the ending's already-finished branch (no item 59, the first finish's Extras
// unlock). Checked with a 100% save that never finished: no Hard before; Hard listed with it, and after it was off.
uint64_t guest_table(const char *name);  // (runtime/hle/decomp.c)
enum { GALLERY_COMPLETED = 60, GALLERY_LOCKED = 0, GALLERY_SEEN = 2 };
static GuestFn g_frontend_think;

static void rt_frontend_think(Cpu *c) {  // CFrontEndManagerGOC::Think(this, CStateManager&, float)
    uint64_t sm = c->x[1];
    g_frontend_think(c);
    if (!g_settings.unlock_hard) return;
    // (CStateManager::GameState: the CGameState; its +0xffb18 the option store, as CGameOptionsAccessorGOC reads it)
    uint64_t p = GUEST_PTR_OK(sm) ? LD64(sm + 8) : 0, gs = GUEST_PTR_OK(p) ? LD64(p + 8) : 0;
    uint64_t opts = GUEST_PTR_OK(gs) ? LD64(gs + 0xffb18) : 0;
    uint64_t items = guest_table("reprimed_gallery_items"), states = guest_table("reprimed_gallery_states");
    uint64_t key = items + 4 * GALLERY_COMPLETED, locked = states + 4 * GALLERY_LOCKED, seen = states + 4 * GALLERY_SEEN;
    static int said;
    if (!GUEST_PTR_OK(opts) || !items || !states) return;
    if (!LD32(key) || !LD32(locked) || LD32(locked) == LD32(seen)) {  // (the table isn't filled in as expected)
        if (!said++) LOG("[cheat] Hard difficulty: the game's gallery table isn't as expected, nothing changed\n");
        return;
    }
    static Cpu saved;  // (the game's thread only)
    saved = *c;
    c->x[0] = opts, c->x[1] = key;
    guest_call(c, guest_sym("_ZNK12CGameOptions12GetEnumValueERK14CDataEnumValue"));  // (a reference to the value)
    uint64_t v = c->x[0];
    if (v >= GUEST_LO && v < GUEST_HI && !(v & 3) && LD32(v) == LD32(locked)) {
        c->x[0] = opts, c->x[1] = key, c->x[2] = seen;
        guest_call(c, guest_sym("_ZN12CGameOptions12SetEnumValueERK14CDataEnumValueS2_"));
        if (said < 3) LOG("[cheat] Hard difficulty: unlocked, the Difficulty screen lists Hard%s\n",
                          ++said == 3 ? " (no more of these)" : "");
    }
    *c = saved;
}

static GuestFn g_scan_start, g_scan_update;
static void rt_scan_start(Cpu *c);
static void rt_scan_update(Cpu *c);

void cheats_hooks_init(void) {  // (each boot, from game_hooks_init)
    uint64_t t = guest_sym("_ZN19CFrontEndManagerGOC5ThinkER13CStateManagerf");
    static bool thooked;
    g_frontend_think = dispatch_lookup(t);
    if (g_frontend_think && !thooked) hle_override(t, rt_frontend_think, "CFrontEndManagerGOC::Think"), thooked = true;
    uint64_t s = guest_sym("_ZN15CScanDisplayMP19StartScanE15CValueVersionIdIjjtLj16ELj16EERK23CScannableObjectInfoMP1P12CGuiTextPaneS6_"
                           "P10CGuiWidgetS8_S8_S8_f");
    uint64_t u = guest_sym("_ZN15CScanDisplayMP16UpdateEff");
    static bool shooked;
    g_scan_start = dispatch_lookup(s), g_scan_update = dispatch_lookup(u);
    if (g_scan_start && g_scan_update && !shooked)
        hle_override(s, rt_scan_start, "CScanDisplayMP1::StartScan"), hle_override(u, rt_scan_update, "CScanDisplayMP1::Update"), shooked = true;
}

// ---- Hint timer
// The hint system (the game's Options -> Hint System: the game state's +0x40 + 0x10e, CGameOptionsMP1::
// SetIsRedundantHintSystem) keeps a state per hint in CRedundantHintManagerMP1, the game state's +0x2a0: +0 their
// count, +8 the states (12 bytes each: +0 0 not yet / 1 counting down / 2 shown / 3 done, +4 the time left, +8 a
// second timer), +0x10 the hint shown now. The hints themselves are the universe's CRedundantHintMP1s
// (CUniverseInfoMP1::GetRedundantHintSet: +0 their count, +8 the hints, 0x38 bytes each: +0x00 the name, a
// rstl::string - its characters at +0, its length at +0x10 -, +0x18 the time it counts down from, +0x1c the time
// before it's shown again, +0x20 its text, +0x24 the time its text shows, 3 s a page, +0x28 the rooms it points to).
// CRedundantHintManagerMP1::Update, each frame:
//  1 (IncrementHint: a script found the player needs it): the time counts down from the hint's +0x18; at 0 it's shown
//    (state 2, the time = its text's time).
//  2: the time counts down to 0, the text shows (CStateManagerGameLogicMP1::UpdateRedundantHintSystem: a HUD memo, its
//    room marked on the map) while it's under the text's time. The player reaching that room, or the text done (the
//    second timer, 20 s), sets the time to the hint's +0x1c: it counts down again and the hint shows again.
// The game's waits are long: 15 to 40 minutes before most hints first show (a few right away: 0 or 9 s), 30 minutes
// before one shows again (the artifacts' 60). The hint timer (g_settings.hint_seconds, 0 = the game's own) cuts the
// first wait down to it, one already under way too (a shorter one stays as it is); once a hint has shown, the game's
// own wait before it shows again stands (a short timer cutting that too had the hint come back every few seconds).
// L3 (the left stick pressed in - whatever the player bound to it; g_settings.hint_on_l3) shows the next hint due at
// once: one counting down to its first showing, or one waiting to show again.
// LARECOMP_LOG_HINTS=1: the hints and their times, once, and each hint's changes ("[hint]").
static uint64_t hint_set(void) {
    uint64_t ui = LD64(guest_sym("gpUniverseInfo")), tok = GUEST_PTR_OK(ui) ? LD64(ui) : 0;
    uint64_t set = GUEST_PTR_OK(tok) ? LD64(tok + 0x10) : 0;  // (GetRedundantHintSet's cached pointer: loaded at boot)
    return GUEST_PTR_OK(set) ? set : 0;
}

static void hint_name(uint64_t hint, char *out, size_t cap) {
    uint64_t s = LD64(hint), n = LD64(hint + 0x10);
    if (!GUEST_PTR_OK(s & ~7ull) || n >= cap) n = 0;
    if (n) memcpy(out, (const void *)(uintptr_t)s, n);
    out[n] = 0;
}

enum { MAX_HINTS = 64 };

static void hint_frame(uint64_t gs) {
    static int log = -1;
    if (log < 0) log = getenv("LARECOMP_LOG_HINTS") && atoi(getenv("LARECOMP_LOG_HINTS"));
    uint64_t mgr = gs + 0x2a0, set = hint_set(), states = LD64(mgr + 8), hints = set ? LD64(set + 8) : 0;
    int32_t n = (int32_t)LD32(mgr);
    if (!set || !GUEST_PTR_OK(states) || !GUEST_PTR_OK(hints) || n <= 0 || n > MAX_HINTS || n != (int32_t)LD32(set))
        return;
    static bool listed;
    if (log && !listed) {
        listed = true;
        LOG("[hint] %d hints (hint system %s)\n", n, LD8(gs + 0x14e) ? "on" : "off");
        for (int i = 0; i < n; i++) {
            uint64_t h = hints + 0x38ull * i;
            char name[64];
            hint_name(h, name, sizeof name);
            float *t = (float *)(uintptr_t)(h + 0x18);
            LOG("[hint] %2d %-40s first %6.0f s, again %6.0f s, text %4.1f s, %d rooms\n", i, name, t[0], t[1], t[3],
                (int32_t)LD32(h + 0x28));
        }
    }
    static struct { uint32_t state; float t; } was[MAX_HINTS];  // (each hint a frame ago)
    static uint64_t was_states;
    static int forced = -1;  // (the hint L3 just brought up: for a second its showing is L3's, not the game's)
    static uint64_t forced_until;
    uint64_t now = plat_now_ns();
    if (forced >= 0 && now >= forced_until) forced = -1;
    bool fresh = was_states != states;  // (another game state or a loaded save)
    was_states = states;
    float wait = (float)g_settings.hint_seconds;
    for (int i = 0; i < n; i++) {
        uint32_t st = LD32(states + 12ull * i);
        float *t = (float *)(uintptr_t)(states + 12ull * i + 4);
        if (log && fresh && (st == 1 || st == 2)) LOG("[hint] %d: state %u, time %.1f (as loaded)\n", i, st, *t);
        else if (log && !fresh && (st != was[i].state || *t > was[i].t + 0.5f))
            LOG("[hint] %d: state %u -> %u, time %.1f -> %.1f\n", i, was[i].state, st, was[i].t, *t);
        if (!log && !fresh && i != forced) {
            // (always) each hint the game puts up by itself - its state moving on, or one waiting to come back
            // reaching its text's time - so a log tells the game's hints from L3's (issue #121's couldn't)
            float text = *(const float *)(uintptr_t)(hints + 0x38ull * i + 0x24);
            bool again = st == 2 && was[i].state == 2 && was[i].t >= text && *t < text && *t > 0;
            if (st != was[i].state || again) {
                char name[64];
                hint_name(hints + 0x38ull * i, name, sizeof name);
                if (again) LOG("[hint] %s shown again by the game\n", name);
                else LOG("[hint] %s: state %u -> %u (the game's)\n", name, was[i].state, st);
            }
        }
        if (wait > 0 && st == 1 && *t > wait) *t = wait;
        was[i].state = st, was[i].t = *t;
    }
    // L3 held: the next hint due shown now (at 0 a counting one shows - the game's own step -; one waiting to come
    // back shows while its time is under its text's). One just shown (its time run out, the game not yet back to its
    // wait before showing it again - about 20 s) is shown again; one still on screen is left as it is. Held for
    // HINT_HOLD_NS (real time: the same at any frame rate), once per hold, and only if R3 wasn't pressed meanwhile:
    // both sticks pressed in open Reprimed's menu. It used to be a tap: a player who clicks the stick in while
    // running, or to put the memo away, had the same hint come back again and again - seven times in 18 s in
    // issue #121's log, a hint the game itself would have kept back for another half hour.
    enum { HINT_HOLD_NS = 750000000 };
    extern _Atomic uint64_t g_input_buttons;  // (runtime/hle/input.c: bit 4 the left stick pressed, bit 5 the right)
    static bool l3_was, l3_armed;
    static uint64_t l3_since;
    uint64_t btn = g_input_buttons;
    bool l3 = (btn >> 4) & 1;
    if (l3 && !l3_was) l3_armed = true, l3_since = now;
    if (!l3 || ((btn >> 5) & 1)) l3_armed = false;
    l3_was = l3;
    if (l3_armed && now - l3_since >= HINT_HOLD_NS && g_settings.hint_on_l3) {
        l3_armed = false;  // (once per hold)
        int best = -1;
        float best_left = 0;
        for (int i = 0; i < n; i++) {
            uint32_t st = LD32(states + 12ull * i);
            float t = *(const float *)(uintptr_t)(states + 12ull * i + 4);
            float text = *(const float *)(uintptr_t)(hints + 0x38ull * i + 0x24);
            float left = st == 1 ? t : t - text;  // (time until it shows; under 0: shown just now)
            if ((st == 1 || st == 2) && (best < 0 || left < best_left)) best = i, best_left = left;
        }
        if (best >= 0) {
            float *t = (float *)(uintptr_t)(states + 12ull * best + 4);
            float text = *(const float *)(uintptr_t)(hints + 0x38ull * best + 0x24);
            bool st2 = LD32(states + 12ull * best) == 2;
            char name[64];
            hint_name(hints + 0x38ull * best, name, sizeof name);
            if (st2 && *t > 0 && *t < text) {
                LOG("[hint] L3: %s is on screen already\n", name);
            } else {
                *t = st2 ? text : 0.01f;
                forced = best, forced_until = now + 1000000000ull;
                if (best_left > 0) LOG("[hint] L3: %s shown now (it was due in %.0f s)\n", name, best_left);
                else LOG("[hint] L3: %s shown again\n", name);
            }
        } else {
            LOG("[hint] L3: no hint due (hint system %s)\n", LD8(gs + 0x14e) ? "on" : "off");
        }
    }
}

// ---- Upgrades
// The Cheats tab's Upgrades: Samus' items in the game being played, set from the menu the way the game's pickups set
// them - CPlayerStateMP1::AddPowerUp (the capacity, kept within the item's most: GetItemMax's table; the amount no
// more than it; the suit worn the best one she has: Phazon, then Gravity, then Varia), then for more of an item
// IncrPickUp (the counted items' amount up by as much; an energy tank fills the energy). Asked for on the menu's
// thread, done on the game's (cheats_frame, each state manager frame: a change made in the game's own pause screen
// lands when play goes on). It's the game's own state: a save at a save station keeps it, as it keeps a pickup.
// Items (EItemType, as Metroid Prime's): 0 power beam, 1 ice, 2 wave, 3 plasma, 4 missiles, 5 scan visor, 6 morph ball
// bombs, 7 power bombs, 8 flamethrower, 9 thermal visor, 10 charge beam, 11 super missile, 12 grapple beam, 13 x-ray
// visor, 14 ice spreader, 15 space jump boots, 16 morph ball, 17 combat visor, 18 boost ball, 19 spider ball, 20 power
// suit, 21 gravity, 22 varia, 23 phazon, 24 energy tanks, 26 an energy refill, 28 wavebuster, 29..40 the artifacts.
// LARECOMP_SET_ITEMS=<frame>:<item>=<capacity>[,<item>=<capacity>...] (test): those asked for at that frame.
enum { ITEMS = 41 };
#define ITEM_MAX_TABLE guest_table("reprimed_item_most")  // (CPlayerStateMP1::GetItemMax: the most of each item, 250 missiles ...)
#define COUNTED_ITEMS 0x1ffe1008490ull  // (IncrPickUp's: missiles, power bombs, charge beam, space jump, tanks, artifacts)
static _Atomic int g_item_want[ITEMS];  // a capacity asked for, + 1 (0: none)
static bool g_items_seen;               // a game has been in play since this boot (the menu may show its items)
static bool g_suit_load;                // a suit came or went: the arm is loaded again for the suit worn

RT_ON_RESET(items_reset) {
    g_items_seen = g_suit_load = false;
    for (int i = 0; i < ITEMS; i++) g_item_want[i] = 0;
}

int cheats_item_most(int item) {
    if (item < 0 || item >= ITEMS) return 0;
    static int ok = -1;  // (the table where this game build has it: 250 missiles, 8 power bombs, 14 tanks)
    if (ok < 0) ok = LD32(ITEM_MAX_TABLE + 4 * ITEM_MISSILES) == 250 && LD32(ITEM_MAX_TABLE + 4 * ITEM_POWER_BOMBS) == 8 &&
                     LD32(ITEM_MAX_TABLE + 4 * ITEM_ENERGY_TANKS) == 14;
    return ok ? (int)LD32(ITEM_MAX_TABLE + 4ull * item) : 0;
}

// The item's capacity now (one asked for: that), -1 with no game in play since the boot
int cheats_item(int item) {
    extern int g_start_screen;
    if (item < 0 || item >= ITEMS || g_start_screen || !g_items_seen || !cheats_item_most(ITEM_MISSILES)) return -1;
    int w = g_item_want[item];
    if (w) return w - 1;
    uint64_t ps = player_state();
    return ps ? (int)LD32(ps + 0x30 + 8ull * item) : -1;
}

void cheats_item_set(int item, int capacity) {
    if (item < 0 || item >= ITEMS) return;
    int most = cheats_item_most(item);
    g_item_want[item] = (capacity < 0 ? 0 : capacity > most ? most : capacity) + 1;
}

static const char *const item_names[ITEMS] = {
    "power beam", "ice beam", "wave beam", "plasma beam", "missiles", "scan visor", "morph ball bombs", "power bombs",
    "flamethrower", "thermal visor", "charge beam", "super missile", "grapple beam", "x-ray visor", "ice spreader",
    "space jump boots", "morph ball", "combat visor", "boost ball", "spider ball", "power suit", "gravity suit",
    "varia suit", "phazon suit", "energy tanks", "item 25", "energy refill", "item 27", "wavebuster", "artifact 1",
    "artifact 2", "artifact 3", "artifact 4", "artifact 5", "artifact 6", "artifact 7", "artifact 8", "artifact 9",
    "artifact 10", "artifact 11", "artifact 12"};

static void item_set(uint64_t ps, int item, int cap) {
    int32_t *pu = (int32_t *)(uintptr_t)(ps + 0x2c + 8ull * item);  // amount, capacity
    int was = pu[1], amount_was = pu[0];
    if (cap == was) return;
    pu[1] = cap;  // (AddPowerUp)
    if (pu[0] > cap) pu[0] = cap;
    if ((item & ~3) == 20) {
        g_suit_load = true;
        const int32_t *it = (const int32_t *)(uintptr_t)(ps + 0x2c);
        *(int32_t *)(uintptr_t)(ps + 0x24) = it[2 * 23 + 1] > 0 ? 3 : it[2 * 21 + 1] > 0 ? 1 : it[2 * 22 + 1] > 0 ? 2 : 0;
    }
    if (cap > was && ((COUNTED_ITEMS >> item) & 1)) pu[0] = pu[0] + (cap - was) > cap ? cap : pu[0] + (cap - was);  // (IncrPickUp)
    if (item == ITEM_ENERGY_TANKS) {  // (more: filled up, as a tank does; fewer: no more than the new full)
        float *energy = (float *)(uintptr_t)(ps + 0xc), full = full_energy(ps);
        if (cap > was || *energy > full) *energy = full;
    }
    LOG("[cheat] upgrades: %s %d -> %d (amount %d -> %d)%s\n", item_names[item], was, cap, amount_was, pu[0],
        (item & ~3) == 20 ? (LD32(ps + 0x24) == 3 ? ", wearing the phazon suit" : LD32(ps + 0x24) == 1 ? ", wearing the gravity suit"
                             : LD32(ps + 0x24) == 2 ? ", wearing the varia suit" : ", wearing the power suit") : "");
}

// The Artifact Temple counts an artifact by its own part of the room, not by the item: a load unit for each that starts
// switched off, and that the room the artifact is found in switches on as it's picked up (a CScriptSpecialFunctionMP1
// there: CUniverseStateManager::SetEnvironmentVar with the temple's id, the unit's and 1), kept in the save. So an
// artifact from the menu switches its unit too (issue #110), and the temple shows it when the room next loads. Truth has
// none: it's found in the temple itself.
static const uint64_t temple_room[2] = {0x4ae3e9855722350aull, 0x3fb9222632366bb9ull};  // (07_Over_Stonehenge)
static const uint64_t temple_units[11][2] = {
    {0x47e658b125d25007ull, 0x9cfc64070eba83adull},  // Strength
    {0x4041333ecad01fe5ull, 0x63deff840b92aeafull},  // Elder
    {0x46241e0ef9867efdull, 0x8b08f6332e4cc9abull},  // Wild
    {0x4ffb2f0d2ee3a464ull, 0x327473680f539792ull},  // Lifegiver
    {0x4526f993efb0e9afull, 0x05a299d7d15824b0ull},  // Warrior
    {0x475f86b3c89cc2c3ull, 0x0a955c15d4c729a4ull},  // Chozo
    {0x49a8069fc736c8a2ull, 0x67df0ac5335952bdull},  // Nature
    {0x42d4df35cede3598ull, 0x1cf3c9cdc535cd85ull},  // Sun
    {0x47d05d2eb2f63244ull, 0x916f2243efb22ea4ull},  // World
    {0x4a39a6595638bf96ull, 0x6477f2d734ae4395ull},  // Spirit
    {0x4f8afe473a671c55ull, 0xc9b1cdcdb96d3aa3ull},  // Newborn
};
#define ITEM_TRUTH 29

static void temple_artifact(Cpu *c, int artifact, bool on) {  // (artifact 1 to 11; the state manager in x0)
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    guest_call(c, guest_sym("_ZN13CStateManager9GameStateEv"));
    uint64_t states = c->x[0] + 0xffae8;  // (its CUniverseStateManager)
    c->sp -= 48;  // (the ninth argument, the two ids)
    ST32(c->sp, 2);
    memcpy((void *)(uintptr_t)(c->sp + 16), temple_room, 16);
    memcpy((void *)(uintptr_t)(c->sp + 32), temple_units[artifact - 1], 16);
    c->x[0] = states, c->x[1] = c->sp + 16, c->x[2] = c->sp + 32, c->x[3] = on;
    c->x[4] = guest_sym("_ZN15CScriptLoadUnit20skLoadUnitEnvVarNameE"), c->x[5] = 0, c->x[6] = 1, c->x[7] = 0;
    guest_call(c, guest_sym("_ZN21CUniverseStateManager17SetEnvironmentVarERK9CObjectIdRK5CGuidiRKN4rstl12basic_stringIcNS6_11char_traitsIcEENS6_17rmemory_allocatorEEEiiii"));
    *c = *saved;
    free(saved);
    LOG("[cheat] artifact %d %s at the Artifact Temple\n", artifact + 1, on ? "counts" : "no longer counts");
}

// (the state manager in c->x[0]: cheats_frame's)
static void items_frame(Cpu *c, uint64_t ps, bool in_play) {
    static const char *test = (const char *)1;  // (the next "<frame>:<items>" of LARECOMP_SET_ITEMS, ';' between)
    if (test == (const char *)1) test = getenv("LARECOMP_SET_ITEMS");
    extern uint64_t vk_frame_counter(void);
    long at;
    if (test && sscanf(test, "%ld:", &at) == 1 && (long)vk_frame_counter() >= at) {
        const char *end = strchr(test, ';');
        for (const char *p = strchr(test, ':') + 1; p && (!end || p < end);) {
            int item, cap;
            if (sscanf(p, "%d=%d", &item, &cap) == 2) cheats_item_set(item, cap);
            p = strchr(p, ',');
            if (p) p++;
        }
        test = end ? end + 1 : NULL;
    }
    for (int i = 0; i < ITEMS; i++) {
        int w = atomic_exchange(&g_item_want[i], 0);
        if (!w) continue;
        item_set(ps, i, w - 1);
        if (i > ITEM_TRUTH) temple_artifact(c, i - ITEM_TRUTH, w > 1);
    }
    // The suit's look: CPlayerMP1::AsyncLoadSuit (the gun's arm and the grapple arm for the suit worn), as the game's
    // pickup does for the Phazon Suit (CScriptPickupMP1::Touch; Varia and Gravity come with a scene that loads it)
    extern uint64_t game_player(void);
    uint64_t player = game_player();
    if (g_suit_load && in_play && GUEST_PTR_OK(player) && GUEST_PTR_OK(c->x[0])) {
        g_suit_load = false;
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        c->x[1] = c->x[0];
        c->x[0] = player;
        guest_call(c, guest_sym("_ZN10CPlayerMP113AsyncLoadSuitER13CStateManager"));
        *c = *saved;
        free(saved);
    }
}

// (debug) LARECOMP_DAMAGE=<frame>:<amount>[,<frame>:<amount>...]: from that frame on, the next gameplay frame hits
// Samus for <amount> through ApplyLocalDamage, as an enemy's shot would (a power beam hit without knockback) - Infinite
// energy tested without an enemy around. Her energy before and after goes to the log ("[cheat]").
#define GAME_LOGIC_OFF 0x4e0150ull  // (the state manager's CStateManagerGameLogicMP1)
static float *g_hit;  // (guest memory: the hit's position, direction and CDamageInfoMP1)

RT_ON_RESET(cheats_debug_reset) { g_hit = NULL; }

static void debug_damage(Cpu *c, uint64_t ps) {
    enum { MAXHITS = 16 };
    static struct { long at; float amount; } hit[MAXHITS];
    static int nhit = -1, cur;
    if (nhit < 0) {
        nhit = 0;
        for (const char *e = getenv("LARECOMP_DAMAGE"); e && *e && nhit < MAXHITS;) {
            if (sscanf(e, "%ld:%f", &hit[nhit].at, &hit[nhit].amount) == 2) nhit++;
            e = strchr(e, ',');
            e = e ? e + 1 : NULL;
        }
    }
    extern uint64_t vk_frame_counter(void);
    extern uint64_t game_player(void);
    uint64_t sm = c->x[0], logic = GUEST_PTR_OK(sm) ? LD64(sm + GAME_LOGIC_OFF) : 0, player = game_player();
    if (cur >= nhit || (long)vk_frame_counter() < hit[cur].at || !GUEST_PTR_OK(player) || !GUEST_PTR_OK(logic) ||
        LD64(logic) != guest_sym("_ZTV25CStateManagerGameLogicMP1") + 0x10)
        return;
    if (!g_hit) g_hit = hle_alloc(64);
    memset(g_hit, 0, 64);
    g_hit[4] = 1;  // (the direction: x)
    g_hit[9] = g_hit[10] = hit[cur].amount;  // (CDamageInfoMP1: +0 the weapon, 0 the power beam; +4 / +8 the damage)
    float before = *(const float *)(uintptr_t)(ps + 0xc);
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[0] = logic;
    c->x[1] = (uint64_t)(uintptr_t)g_hit;
    c->x[2] = (uint64_t)(uintptr_t)(g_hit + 4);
    c->x[3] = player;
    uint32_t bits;
    memcpy(&bits, &hit[cur].amount, 4);
    c->v[0] = bits;
    c->x[4] = (uint64_t)(uintptr_t)(g_hit + 8);
    c->x[5] = 0xffffffffu;  // (no damager)
    c->x[6] = 0;
    guest_call(c, guest_sym("_ZN25CStateManagerGameLogicMP116ApplyLocalDamageERK9CVector3fS2_R9CActorMP1fRK14CDamageInfoMP115CValueVersionIdIjjtLj16ELj16EEb"));
    *c = *saved;
    free(saved);
    LOG("[cheat] LARECOMP_DAMAGE: hit for %g at frame %llu: energy %.1f -> %.1f (alive %d)\n", hit[cur].amount,
        (unsigned long long)vk_frame_counter(), before, *(const float *)(uintptr_t)(ps + 0xc), LD8(ps) & 1);
    cur++;
}

// ---- Moon jump (after Fl4sh's Eden cheat of that name, which patches the game's code - code a recompiled game doesn't
// run): while the game's B - jump - is held in play, Samus' upward speed is kept at MOON_SPEED or more, so she rises
// for as long as it's held, however high; let go, she falls as ever. Her velocity through the game's own
// CPhysicsActorMP1::GetVelocityWR (a reference) / SetVelocityWR (the upward part, y, only: steering stays hers), before
// the player thinks each frame. LARECOMP_MOON_LOG=1: the velocity of the first frames of each hold.
#define MOON_SPEED 9.0f  // (units a second: a jump's own start is about 10)
static float *g_moon_vel;   // (guest memory: SetVelocityWR's vector)

RT_ON_RESET(moon_reset) { g_moon_vel = NULL; }

static void moon_jump_frame(Cpu *c) {
    extern _Atomic uint64_t g_input_buttons;  // (runtime/hle/input.c: the Switch buttons the game was given; B bit 1)
    extern uint64_t game_player(void);        // (runtime/hle/game.c: the CPlayerMP1 of the latest gameplay frame)
    static int held, logged = -1;
    if (logged < 0) logged = getenv("LARECOMP_MOON_LOG") ? 0 : 1000;
    uint64_t pl = game_player(), sm = c->x[0];
    if (!(g_input_buttons & 2) || !GUEST_PTR_OK(pl)) { held = 0; return; }
    if (!g_moon_vel) g_moon_vel = hle_alloc(16);
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[0] = pl, c->x[1] = sm;
    guest_call(c, guest_sym("_ZNK16CPhysicsActorMP113GetVelocityWRERK13CStateManager"));
    float v[3] = {0, 0, 0};  // (it returns a reference: the velocity's address in x0, a zero vector's without one)
    uint64_t vp = c->x[0];
    if (vp >= GUEST_LO && vp + 12 <= GUEST_HI && !(vp & 3)) memcpy(v, (const void *)(uintptr_t)vp, 12);
    if (logged < 600 && held < 20) {
        LOG("[cheat] moon jump: frame %d of the hold, velocity %.2f %.2f %.2f\n", held, v[0], v[1], v[2]);
        logged++;
    }
    held++;
    if (v[1] < MOON_SPEED) {
        g_moon_vel[0] = v[0], g_moon_vel[1] = MOON_SPEED, g_moon_vel[2] = v[2];
        *c = *saved;
        c->x[0] = pl, c->x[1] = sm, c->x[2] = (uint64_t)(uintptr_t)g_moon_vel;
        guest_call(c, guest_sym("_ZN16CPhysicsActorMP113SetVelocityWRER13CStateManagerRK9CVector3f"));
    }
    *c = *saved;
    free(saved);
}

// ---- Faster scanning (Gameplay tab, g_settings.scan_speed; discussion #170)
// CPlayerMP1::UpdateScanningState, each tick of a scan (+0x584 1): +0x588, the time scanned, goes up by the tick and is
// held to the object's own scan time; that over the scan time is the bar, kept with the save (a scan let go early
// starts over), and at 1 the scan is done. +0x590 is the time since this scan began, a tick at a time too, held to
// nothing. So a scan at N times the speed is the time scanned given N - 1 times what +0x590 went up by, before the
// player's next tick - the same at any frame rate -, and an instant one more time than any scan takes.
static void scan_frame(void) {
    extern uint64_t game_player(void);
    static float seen;  // (+0x590 as last seen in this scan)
    static uint32_t target;
    uint64_t pl = game_player();
    if (getenv("LARECOMP_SCAN_LOG") && GUEST_PTR_OK(pl)) {  // (debug: each scan's start and end, with the game's times)
        static uint32_t was;
        static uint64_t t0;
        uint32_t st = LD32(pl + 0x584);
        const float *t = (const float *)(uintptr_t)(pl + 0x588);
        if (st != was) LOG("[scan] state %u -> %u, target %08x, %.0f ms after the last change\n", was, st,
                           LD32(pl + 0x594), (double)(plat_now_ns() - t0) / 1e6), t0 = plat_now_ns();
        if (was != 1 && st == 1 && atoi(getenv("LARECOMP_SCAN_LOG")) > 1)  // (2: as if never scanned)
            *(float *)(uintptr_t)(pl + 0x588) = 0;
        else if (st == 1) LOG("[scan] scanned %.3f s, %.3f of it, %.3f s since it began\n", t[0], t[1], t[2]);
        was = st;
    }
    if ((g_settings.scan_speed == 1 && !g_settings.instant_scan) || !GUEST_PTR_OK(pl) || LD32(pl + 0x584) != 1) { seen = 0, target = 0; return; }
    float *scanned = (float *)(uintptr_t)(pl + 0x588), since = *(const float *)(uintptr_t)(pl + 0x590);
    if (LD32(pl + 0x594) != target || since < seen) seen = 0, target = LD32(pl + 0x594);  // (another scan)
    if (g_settings.instant_scan) *scanned = 1000;
    else if (since > seen) *scanned += (since - seen) * (float)(g_settings.scan_speed - 1);
    seen = since;
}

// ---- Instant scanning (a mod: runtime/modstore.c, g_settings.instant_scan; discussion #224)
// The scan itself: scan_frame. What it shows is CScanDisplayMP1's: StartScan opens it with the time the object has been
// scanned for (s0) - at least all it takes, and the game shows it as it does something scanned before: the text there
// at once instead of typed out, the pictures without the lights that look for their places first, no "added to the Log
// Book" to press a button at. Update then fades it in over half a second (+0x248, up by twice the tick): in full from
// the start here. It still fades out as the game has it. (+0x20: 1 scanning, 2 that notice, 3 the text)
static GuestFn g_scan_start, g_scan_update;
static void rt_scan_start(Cpu *c) {
    const float all = 1e6f;
    if (g_settings.instant_scan) memcpy(&c->v[0], &all, sizeof all);
    g_scan_start(c);
}
static void rt_scan_update(Cpu *c) {
    uint64_t d = c->x[0];
    if (g_settings.instant_scan && LD32(d + 0x20) - 1 < 3) *(float *)(uintptr_t)(d + 0x248) = 1;
    g_scan_update(c);
}

// ---- Scan dash (a mod: runtime/modstore.c, g_settings.scan_dash; discussion #174)
// Locked on to an enemy, a jump with the stick held sideways is a dash (CPlayerMP1::ComputeDash). The GameCube game's
// first version let it start from a scan target too; from then on, and here, SidewaysDashAllowed refuses with the Scan
// Visor on. A dash that's begun isn't asked about the visor again, so with the option on it's begun here, as the jump
// has started, on the conditions the game has for the rest: locked on, on foot, the stick at its edge and more to the
// side than forward. The state is ComputeDash's: +0x558 dashing, +0x55c which way and how much, +0x560 its time, +0x568
// dashed; and the jump's rise cut to a tenth.
// (a dash keeps low: a tenth of the jump's rise, once it shows in her velocity)
static bool dash_flatten(Cpu *c, uint64_t pl, uint64_t sm) {
    bool done = false;
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[0] = pl, c->x[1] = sm;
    guest_call(c, guest_sym("_ZNK16CPhysicsActorMP113GetVelocityWRERK13CStateManager"));
    uint64_t vp = c->x[0];
    if (vp >= GUEST_LO && vp + 12 <= GUEST_HI && !(vp & 3)) {
        const float *v = (const float *)(uintptr_t)vp;
        if (v[1] > 0.5f) {
            if (!g_moon_vel) g_moon_vel = hle_alloc(16);
            g_moon_vel[0] = v[0], g_moon_vel[1] = v[1] * 0.1f, g_moon_vel[2] = v[2];
            *c = *saved;
            c->x[0] = pl, c->x[1] = sm, c->x[2] = (uint64_t)(uintptr_t)g_moon_vel;
            guest_call(c, guest_sym("_ZN16CPhysicsActorMP113SetVelocityWRER13CStateManagerRK9CVector3f"));
            done = true;
        }
    }
    *c = *saved;
    free(saved);
    return done;
}

static void scan_dash_frame(Cpu *c, uint64_t ps) {
    extern _Atomic uint64_t g_input_buttons;  // (the Switch buttons the game was given; B bit 1)
    extern _Atomic int g_input_lx, g_input_ly;
    extern uint64_t game_player(void);
    static bool was_down;
    static uint64_t until;  // (a jump pressed on a scan target: until when it can become a dash)
    static float way;
    static int logs, flatten;
    bool down = g_input_buttons & 2, pressed = down && !was_down;
    was_down = down;
    uint64_t pl = game_player(), sm = c->x[0];
    if (!g_settings.scan_dash || !GUEST_PTR_OK(pl)) { until = 0, flatten = 0; return; }
    if (flatten > 0) flatten = LD8(pl + 0x558) && !dash_flatten(c, pl, sm) ? flatten - 1 : 0;
    if (LD8(pl + 0x558) || (LD8(pl + 0x1075) & 0x30) || LD32(pl + 0x4e0) != 1 || LD32(pl + 0x4d4) != 0 ||
        LD32(ps + 0x18) != 2 || LD32(ps + 0x1c) != 2) {
        until = 0;
        return;
    }
    if (pressed) {
        float x = g_input_lx / 32767.0f, y = g_input_ly / 32767.0f;
        until = fabsf(x) >= 0.75f && fabsf(x) >= fabsf(y) ? plat_now_ns() + 100000000ull : 0;
        way = x;
        return;
    }
    if (!until || !(*(const float *)(uintptr_t)(pl + 0x428) > 0)) return;  // (+0x428: the jump's time, once she's jumped)
    bool late = plat_now_ns() > until;
    until = 0;
    if (late) return;
    *(uint8_t *)(uintptr_t)(pl + 0x558) = 1;
    *(float *)(uintptr_t)(pl + 0x55c) = way;
    *(float *)(uintptr_t)(pl + 0x560) = 0;
    *(uint8_t *)(uintptr_t)(pl + 0x568) = 1;
    if (logs++ < 20) LOG("[cheat] scan dash to the %s\n", way < 0 ? "left" : "right");
    flatten = dash_flatten(c, pl, sm) ? 0 : 6;
}

// ---- Phazon Beam anywhere (Cheats tab, g_settings.phazon_beam; discussion #168)
// The game turns the beam into the Phazon Beam while Samus stands in one of the Impact Crater's Phazon pools with the
// Phazon Suit. The gun (CPlayerGunMP1, the player's +0x690) keeps it in its flags, +0x784: 0x2000000 "in a pool",
// 0x4000000 "change the beam" (set on the way in; while it's set the d-pad's beams don't answer). CPlayerGunMP1::
// ProcessInput takes it from there (HandlePhazonChange, ProcessPhazonMorph): the beam loads, the cannon changes shape,
// +0x60 goes 0 -> 1 -> 3; the first flag gone, it changes back (3 -> 2 -> 0) and clears the second. With the cheat on,
// the right stick pressed in (which the game does nothing with; Controls tab: Right stick press, P on the keyboard)
// sets and clears those flags the way a pool does, so everything else is the game's own: the shape, the sound, the
// message, the beam. Set again each frame, as leaving a real pool, a new area or a load clears them. The change back
// is the game's too; in a real pool it sets its flags again by itself.
enum { GUN_IN_PHAZON = 0x2000000, GUN_PHAZON_CHANGE = 0x4000000 };
static bool g_phazon_on;

static void phazon_frame(void) {
    extern _Atomic uint64_t g_input_buttons;  // (runtime/hle/input.c: bit 4 the left stick pressed, bit 5 the right)
    extern uint64_t game_player(void);
    static bool r3_was, r3_alone;
    static uint32_t state_was;
    uint64_t btn = g_input_buttons, pl = game_player(), gun = GUEST_PTR_OK(pl) ? LD64(pl + 0x690) : 0;
    bool r3 = btn >> 5 & 1, l3 = btn >> 4 & 1;
    if (!GUEST_PTR_OK(gun)) { r3_was = r3; return; }
    if (r3 && !r3_was) r3_alone = true;
    if (l3) r3_alone = false;  // (both sticks pressed in: Reprimed's menu)
    bool pressed = !r3 && r3_was && r3_alone && LD32(pl + 0x4d4) == 0;  // (+0x4d4: in the Morph Ball)
    r3_was = r3;
    bool was = g_phazon_on;
    if (!g_settings.phazon_beam) g_phazon_on = false;
    else if (pressed) g_phazon_on = !g_phazon_on;
    uint32_t flags = LD32(gun + 0x784);
    if (g_phazon_on) ST32(gun + 0x784, flags | GUN_IN_PHAZON | GUN_PHAZON_CHANGE);
    else if (was) ST32(gun + 0x784, flags & ~(uint32_t)GUN_IN_PHAZON);
    if (was != g_phazon_on) LOG("[cheat] Phazon Beam: %s\n", g_phazon_on ? "on" : "off");
    uint32_t state = LD32(gun + 0x60);
    if (state != state_was && g_settings.phazon_beam)
        LOG("[cheat] Phazon Beam: the gun %s\n", state == 0 ? "has its own beam" : state == 1 ? "is loading the Phazon Beam" :
            state == 2 ? "is loading its own beam" : state == 3 ? "has the Phazon Beam" : "is changing");
    state_was = state;
}

// ---- Next / previous beam or visor (Controls tab: keyboard and mouse bindings; issue #133, as PrimeHack has them):
// the beam or visor `step` places on from Samus' current one (0: that one), skipping those she hasn't got, in the
// game's own order - the d-pad's directions clockwise from up: the beams Power, Wave, Ice, Plasma; the visors Combat,
// Scan, Thermal, X-Ray. Its place in that order (runtime/hle/input.c presses its direction); -1: none (no game in play,
// the Morph Ball, nothing else to pick). The player state's beam +0x08 (0 Power, 1 Ice, 2 Wave, 3 Plasma) and visor
// +0x18 (0 Combat, 1 X-Ray, 2 Scan, 3 Thermal); the items (playlog.c's names) say which she has.
int cheats_cycle(bool visor, int step, char *name, size_t cap) {
    static const int beam_val[4] = {0, 2, 1, 3}, beam_item[4] = {0, 2, 1, 3};
    static const int visor_val[4] = {0, 2, 3, 1}, visor_item[4] = {17, 5, 9, 13};
    static const char *const beam_name[4] = {"Power Beam", "Wave Beam", "Ice Beam", "Plasma Beam"};
    static const char *const visor_name[4] = {"Combat Visor", "Scan Visor", "Thermal Visor", "X-Ray Visor"};
    extern bool game_in_play(void);
    extern uint64_t game_player(void);
    uint64_t ps = player_state(), pl = game_player();
    if (!ps || !game_in_play() || (GUEST_PTR_OK(pl) && LD32(pl + 0x4d4) != 0)) return -1;  // (+0x4d4: morphed)
    const int *val = visor ? visor_val : beam_val, *item = visor ? visor_item : beam_item;
    int32_t v = (int32_t)LD32(ps + (visor ? 0x18 : 0x08));
    int cur = -1;
    for (int i = 0; i < 4; i++) if (val[i] == v) cur = i;
    if (cur < 0 || !step) return cur;
    const int32_t *it = (const int32_t *)(uintptr_t)(ps + 0x2c);
    int at = cur;
    for (int n = 0; n < 4; n++) {
        at = (at + (step > 0 ? 1 : 3)) % 4;
        bool has = (visor && at == 0) || it[2 * item[at]] > 0 || it[2 * item[at] + 1] > 0;
        if (has && at != cur) {
            if (name) snprintf(name, cap, "%s -> %s", (visor ? visor_name : beam_name)[cur], (visor ? visor_name : beam_name)[at]);
            return at;
        }
    }
    return -1;
}

// Each frame, from CStateManager::BeginFrame (runtime/hle/game.c rt_debug_autosave: the state manager in x0)
void cheats_frame(Cpu *c) {
    { extern void atmo_cheats_frame(void); atmo_cheats_frame(); }  // (the mods' Atmosphere cheat files: atmocheats.c)
    extern bool game_in_play(void);
    uint64_t gs = game_state(), ps = player_state();
    if (!gs || !ps) return;
    if (g_items_seen) items_frame(c, ps, game_in_play());
    if (!game_in_play()) return;
    g_items_seen = true;
    if (g_settings.stereo) {  // (stereoscopic 3D: the reticles' depth, game.c)
        extern void stereo_aim_frame(Cpu *c, uint64_t logic, uint64_t player);
        extern uint64_t game_player(void);
        uint64_t logic = GUEST_PTR_OK(c->x[0]) ? LD64(c->x[0] + GAME_LOGIC_OFF) : 0, player = game_player();
        if (GUEST_PTR_OK(player) && GUEST_PTR_OK(logic) && LD64(logic) == guest_sym("_ZTV25CStateManagerGameLogicMP1") + 0x10)
            stereo_aim_frame(c, logic, player);
    }
    debug_damage(c, ps);
    {   // (the log: the cheats in play, as they change)
        static int was = -1;
        int now = g_settings.inf_energy | g_settings.inf_missiles << 1 | g_settings.inf_power_bombs << 2 |
                  g_settings.hint_seconds << 3;
        if (now != was) {
            const int32_t *it = (const int32_t *)(uintptr_t)(ps + 0x2c);
            LOG("[cheat] energy %s, missiles %s, power bombs %s, hint timer %d s (energy %.0f of %.0f, missiles %d "
                "of %d, power bombs %d of %d)\n", g_settings.inf_energy ? "on" : "off",
                g_settings.inf_missiles ? "on" : "off", g_settings.inf_power_bombs ? "on" : "off",
                g_settings.hint_seconds, *(const float *)(uintptr_t)(ps + 0xc), full_energy(ps),
                it[2 * ITEM_MISSILES], it[2 * ITEM_MISSILES + 1], it[2 * ITEM_POWER_BOMBS], it[2 * ITEM_POWER_BOMBS + 1]);
            was = now;
        }
    }
    if (g_settings.inf_energy && (LD8(ps) & 1)) {
        float *energy = (float *)(uintptr_t)(ps + 0xc), full = full_energy(ps);
        if (*energy < full) *energy = full;
    }
    if (g_settings.inf_missiles) refill(ps, ITEM_MISSILES);
    if (g_settings.inf_power_bombs) refill(ps, ITEM_POWER_BOMBS);
    if (g_settings.moon_jump) moon_jump_frame(c);
    scan_frame();
    scan_dash_frame(c, ps);
    phazon_frame();
    hint_frame(gs);
}
