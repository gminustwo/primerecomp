// What the runtime asks about the running game: the renderers' frame logs and the window's framing. Link's
// Awakening's answers (its level name from PlayerStatus, widescreen framing per room) went with the rest of its game
// code (git history: runtime/hle/widescreen.c); Metroid Prime Remastered's belong here.
#include <math.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../hle.h"
#include "../kernel.h"
#include "../platform.h"
#include "../settings.h"

int g_start_screen;  // runtime/ui/launcher.mm: the start screen is up - before the first boot nothing is loaded

// Current area, for the logs ("-": not known)
const char *game_level_name(void) { return "-"; }

// Frame rate (Video tab "Frame rate", LARECOMP_FPS): the frames presented per second and the game's simulation rate.
// The game steps a fixed 1/60 s per simulation tick (CGameArchitectureSupport::Update; rt_frame_step below says how
// much time a frame adds); at 90, 120, 144 or 240 every place that builds that 1/60 builds 1/90 ... 1/240 instead
// (tools/patches.py STEP_SITES), so the game runs at the same speed with 1.5 to 4 times the steps (90: for 90 Hz
// screens - a Steam Deck OLED's - and 180 Hz ones). 30: a frame every 1/30 s, two ticks each
// (slower machines: a steady 30 at full speed). (No uncapped rate since 2026-10-27, at the user's request: the game
// runs a tick every frame however short the frame was, so one needed a tick of each frame's own time.)
static bool frame_rate_ok(int r) { return r == 30 || r == 60 || r == 90 || r == 120 || r == 144 || r == 240; }
int game_frame_rate(void) {
    static int env = -2;
    if (env == -2) {
        int e = getenv("LARECOMP_FPS") ? atoi(getenv("LARECOMP_FPS")) : -1;
        env = frame_rate_ok(e) ? e : -1;
    }
    return env > 0 ? env : g_settings.frame_rate;
}

uint32_t rt_sim_step_bits(int negative) {
    int fps = game_frame_rate();
    float step = 1.0f / (fps > 60 ? fps : 60);
    uint32_t b;
    memcpy(&b, &step, 4);
    return negative ? b | 0x80000000u : b;
}

// CExplosionMP1::Think's step for an effect made for a 60 Hz clock (tools/patches.py, 0x7000d0e494 `fmov d1, x9`): with
// its weapon's FC60 flag (of the player's shots only Ice, Missile and Super Missile: SamGunFxMP1.pak) the explosion's
// effect advances by a fixed (double)(float)1/60 a tick instead of the tick's dt - at 240 ticks a second it played out
// 4 times too fast (issue #187: Ice Beam and missile impacts gone at once). d1 = the tick's step, as a double: bit for
// bit the game's 1/60 at 60 and 30 fps.
uint64_t rt_explosion_step(void) {
    uint32_t sb = rt_sim_step_bits(0);
    float s;
    memcpy(&s, &sb, 4);
    double d = s;
    uint64_t r;
    memcpy(&r, &d, 8);
    return r;
}

// CPlayerMP1::GetDampedClampedVelocityWR's air drag (tools/patches.py, 0x7000cee3ec `fmul s8, s0, s1`): s0 = Samus'
// horizontal speed / her mass, s1 = 3.5 - the speed she loses this tick in the air after a jump, which the game takes
// per tick. Times the tick's share of 1/60 s, as the function's other friction is (dt * 60): at 120 she slowed twice
// as fast as at 60 and running jumps fell short - 9.8 units instead of 12.2 (issue #12). Exactly the game's at 60.
void rt_air_drag(Cpu *c) {
    float a, b, r;
    uint32_t ab = (uint32_t)c->v[0], bb = (uint32_t)c->v[1], sb = rt_sim_step_bits(0);
    memcpy(&a, &ab, 4);
    memcpy(&b, &bb, 4);
    r = a * b;
    if (sb != 0x3c888889u) {  // (not 1/60: the 90 to 240 fps step)
        float step;
        memcpy(&step, &sb, 4);
        r *= step * 60.0f;
    }
    uint32_t rb;
    memcpy(&rb, &r, 4);
    c->v[8] = (__uint128_t)rb;
}

// CPlayerMP1::GetActualBallMaxVelocity(mgr, dt) (tools/patches.py, 0x7000cf1a10 `fmul s3, s2, s8`): the ball camera's
// estimate of the Morph Ball's top speed (CBallCameraMP1::UpdatePlayerMovement), max + friction - friction * mass *
// max / (acceleration * dt) - a formula for the game's 1/60 s tick. The ball's own physics scale their friction by
// dt * 60, so its real top speed is the same at any frame rate, but the estimate fell with dt: underwater
// (acceleration 8000, friction 0.25, max 15, mass 200) from 9.625 at 60 to 4.000001 at 120, and the camera divides the
// ball's speed above 4 by (estimate - 4) - its distance and spring jumped every tick (issue #105: the camera shaking in
// Morph Ball underwater, only at 120). s3 = acceleration (s2) times 1/60: bit for bit the game's at 60 (its dt is
// 0x3c888889 there), the same estimate at any frame rate.
void rt_ball_top_speed(Cpu *c) {
    float a, r;
    uint32_t ab = (uint32_t)c->v[2], rb;
    memcpy(&a, &ab, 4);
    r = a * (1.0f / 60.0f);
    memcpy(&rb, &r, 4);
    c->v[3] = (__uint128_t)rb;
}

// Model detail (Video tab "Model detail", LARECOMP_MODEL_DETAIL=0/1/2; issue #126). The game draws each model at one
// of up to four levels of detail, 0 the most detailed, picked as it's drawn (CRenderModel::PickLodLevel / -Levels and
// their callers) from the NModelLod::CPickParams of the render pass's CSceneRenderContext (+0x91c) - the main view, the
// shadow maps, the HUD's and map's views, each built fresh (NModelLod::BuildParamsFrom*). By the model's rule: by its
// size on the screen - level n while its distance squared is under thresholds[n] (+0x34; +0x30 of them: the game's
// 450, 300 and 150 pixels of a 900-line screen) times its bounding radius squared - or by its distance from the
// camera, times a scale (+0x48: the camera's field of view over the default one, set by the pass). The level then gets
// a bias (+0x40, 0) and a floor (+0x44, 0 when docked). The context's constructor hands its copy here once it's made
// (tools/patches.py): High has every swap happen at twice the distance (thresholds times 4, the scale halved),
// Highest keeps level 0 (thresholds infinite, the scale 0: as if each model were right in front of the camera).
// Original leaves the game's own. (Fl4sh's "Improved LODBIAS" Switch mod patches CRenderModel::GetBiasedLodLevel,
// which the game never calls.)
static float ldf(uint64_t a);
int rt_model_detail(void) {
    static int env = -2;
    if (env == -2) env = getenv("LARECOMP_MODEL_DETAIL") ? atoi(getenv("LARECOMP_MODEL_DETAIL")) : -1;
    int d = env >= 0 ? env : g_settings.model_detail;
    return d < DETAIL_ORIGINAL || d >= DETAIL_COUNT ? DETAIL_ORIGINAL : d;
}

void rt_lod_params(Cpu *c) {
    uint64_t p = c->x[19] + 0x91c;
    int d = rt_model_detail();
    uint32_t n = LD32(p + 0x30);
    float was[4] = {ldf(p + 0x34), ldf(p + 0x38), ldf(p + 0x3c), ldf(p + 0x48)}, f;
    if (d != DETAIL_ORIGINAL) {
        for (uint32_t i = 0; i < n && i < 3; i++) {
            f = d == DETAIL_HIGHEST ? INFINITY : was[i] * 4.0f;
            memcpy((void *)(uintptr_t)(p + 0x34 + 4 * i), &f, 4);
        }
        f = d == DETAIL_HIGHEST ? 0.0f : was[3] * 0.5f;
        memcpy((void *)(uintptr_t)(p + 0x48), &f, 4);
    }
    static _Atomic int last = -1;  // (a main view's, once per setting: its three thresholds)
    if (n == 3 && atomic_exchange(&last, d) != d)
        LOG("[lod] model detail %s: thresholds %.4g %.4g %.4g -> %.4g %.4g %.4g, distance scale %.4g -> %.4g\n",
            d == DETAIL_HIGHEST ? "highest" : d == DETAIL_HIGH ? "high" : "original", was[0], was[1], was[2],
            ldf(p + 0x34), ldf(p + 0x38), ldf(p + 0x3c), was[3], ldf(p + 0x48));
}

// CGameArchitectureSupport::Update: each frame adds the elapsed time it measured (at most one tick) to an
// accumulator and runs a simulation tick per full tick in it. (debug) LARECOMP_TICK_LOG=<from frame>:<frames>: per
// frame, that elapsed time and the passes of its tick loop the frame before ("[tick]").
static int g_tick_passes, g_ticks;
static volatile uint64_t g_present_ns;  // when the latest present's deadline wait ended
static _Atomic uint64_t g_ticks_total, g_sim_ns;  // (the stats line's simulation rate and speed: exec.c renderer_stats)
void rt_tick_body(void) {
    g_ticks++, g_ticks_total++;
    uint32_t b = rt_sim_step_bits(0);
    float step;
    memcpy(&step, &b, 4);
    g_sim_ns += (uint64_t)(step * 1e9f);
}
uint64_t game_ticks_total(void) { return g_ticks_total; }
uint64_t game_sim_ns(void) { return g_sim_ns; }  // the game time the simulation has advanced
unsigned rt_tick_pass(void) {
    g_tick_passes++;
    return rt_sim_step_bits(1);
}

// CGameArchitectureSupport::Update adds the time its frame took, but at most what this returns, then runs one tick
// per whole tick of time it has (0x70003c8234). The game's own limit is one tick: a frame slower than 1/60 s put the
// game in slow motion (25 fps: 42% speed). Now up to 1/20 s of ticks (3 at 60, 6 at 120, 12 at 240: full speed down
// to 20 fps), and the time is snapped to whole ticks when it's within a quarter tick of them: a steady 60 (or 30)
// keeps exactly one (two) ticks a frame through the usual jitter instead of now and then none or two. What snapping
// takes off or adds is carried to the next frame, so a frame rate a little under the one picked (200 at 240) still
// runs at full speed - before, each frame lost its extra time (200 at 240: 83% speed). (s8 is the time measured; set
// to the result too, as the game takes the smaller of the two.) LARECOMP_MAX_TICKS=1: the game's own limit.
static unsigned frame_time(Cpu *c) {
    static int env_max = -1;
    static float carry;  // the time snapping left out (or put in) so far
    if (env_max < 0) {
        const char *e = getenv("LARECOMP_MAX_TICKS");
        env_max = e && atoi(e) >= 1 ? atoi(e) : 0;
    }
    int fps = game_frame_rate(), max_ticks = env_max ? env_max : fps > 60 ? 3 * fps / 60 : 3;
    float tick, el, t;
    memcpy(&el, &c->v[8], 4);
    uint32_t tb = rt_sim_step_bits(0);
    memcpy(&tick, &tb, 4);
    if (!(el >= 0)) el = tick, carry = 0;  // (NaN, a clock going back)
    float x = el + carry, n = roundf(x / tick);
    t = n >= 1 && fabsf(x - n * tick) < 0.25f * tick ? n * tick : x > 0 ? x : 0;
    carry = x - t;
    if (t > max_ticks * tick) t = max_ticks * tick, carry = 0;
    uint32_t b;
    memcpy(&b, &t, 4);
    c->v[8] = (__uint128_t)b;
    return b;
}

// The update thread's work per frame (the FPS overlay: runtime/nvn/vulkan/exec.c vk_pace_frame): its time between
// updates, less its time blocked in waits and sleeps (kernel.c g_blocked_ns)
static _Atomic uint64_t g_update_busy_ns;
uint64_t game_update_busy_ns(void) { return g_update_busy_ns; }

unsigned rt_frame_step(Cpu *c) {
    static __thread bool perf_core;  // (the game's update runs on this thread: on a performance core, platform.h)
    if (!perf_core) perf_core = true, plat_thread_perf_core(PLAT_PERF_GAME);
    {
        extern __thread uint64_t g_blocked_ns;
        static uint64_t last, last_blocked;
        uint64_t now = plat_now_ns(), p = now - last, b = g_blocked_ns - last_blocked;
        if (last && p < 250000000ull) g_update_busy_ns += p > b ? p - b : 0;
        last = now, last_blocked = g_blocked_ns;
    }
    static long from = -2, left;
    if (from == -2) {
        const char *e = getenv("LARECOMP_TICK_LOG");
        if (!e || sscanf(e, "%ld:%ld", &from, &left) != 2) from = -1;
    }
    static int once;
    if (!once++) {
        extern KThread *kernel_current_thread(void);
        KThread *t = kernel_current_thread();
        LOG("[pace] the game's update runs on thread %x\n", t ? t->handle : 0);
    }
    float el;
    memcpy(&el, &c->v[8], 4);
    unsigned r = frame_time(c);
    extern uint64_t renderer_present_count(void);
    if (from >= 0 && left > 0 && (long)renderer_present_count() >= from) {
        left--;
        uint32_t sb = rt_sim_step_bits(0);
        float step;
        memcpy(&step, &sb, 4);
        LOG("[tick] frame %llu elapsed %.3f ms, step %.3f ms, %.3f ms after the present, tick loop passes before %d, "
            "ticks %d\n", (unsigned long long)renderer_present_count(), el * 1000, step * 1000,
            (double)(plat_now_ns() - g_present_ns) / 1e6, g_tick_passes, g_ticks);
    }
    g_tick_passes = g_ticks = 0;
    return r;
}

void rt_movie_dt(Cpu *c) {  // the time step the movies advance by: their clock (runtime/hle/movie.c); LARECOMP_TICK_LOG
    {
        float step;
        memcpy(&step, &c->v[0], 4);
        extern void movie_clock_advance(float dt);
        movie_clock_advance(step);
    }
    static long from = -2, left;
    if (from == -2) {
        const char *e = getenv("LARECOMP_TICK_LOG");
        if (!e || sscanf(e, "%ld:%ld", &from, &left) != 2) from = -1;
    }
    extern uint64_t renderer_present_count(void);
    if (from < 0 || left <= 0 || (long)renderer_present_count() < from) return;
    left--;
    float dt;
    memcpy(&dt, &c->v[0], 4);
    LOG("[tick] frame %llu movie dt %.3f ms\n", (unsigned long long)renderer_present_count(), dt * 1000);
}

// The Switch presents at the display's vsync times the window's present interval (1 here) and blocks until then;
// the host waits for the frame's deadline the same way (runtime/nvn/objects.c nvnQueuePresentTexture). A frame
// later than a few periods starts the schedule over instead of rushing to catch up.
void game_pace_present(int interval) {
    static int once;
    if (!once++) {
        extern KThread *kernel_current_thread(void);
        KThread *t = kernel_current_thread();
        LOG("[pace] frames presented by thread %x\n", t ? t->handle : 0);
    }
    int fps = game_frame_rate();
    static uint64_t next;
    uint64_t period = (uint64_t)(1e9 * (interval > 0 ? interval : 1) / fps), now = plat_now_ns();
    if (!next || now > next + 4 * period) next = now;
    else plat_sleep_until_ns(next);
    g_present_ns = plat_now_ns();
    // (idle, not work: the frame pacing's busy time - runtime/nvn/vulkan/exec.c vk_pace_frame - leaves it out)
    extern __thread uint64_t g_blocked_ns;
    g_blocked_ns += g_present_ns - now;
    next += period;
}

// (debug) LARECOMP_AUTOSAVE_AT=<frame>: from that frame on, the next gameplay frame starts the game's autosave
// (CStateManager::StartAutoSave, as the settings menu's "save game" action does), which writes the current slot -
// for testing saves without playing to a save station. Called from CStateManager::BeginFrame (tools/patches.py),
// state manager in x0; every register is put back afterwards.
static void debug_teleport(Cpu *c);

static int skip_cinematics_env(void) {
    static int skip = -1;
    if (skip < 0) skip = getenv("LARECOMP_SKIP_CINEMATICS") && atoi(getenv("LARECOMP_SKIP_CINEMATICS")) ? 1 : 0;
    return skip;
}
int rt_skip_cinematics(void) {  // (CCameraManager::CheckForCinematicSkip: tools/patches.py - a cutscene is playing)
    extern void save_here_cinematic_frame(void);  // (runtime/hle/saveanywhere.c: no saving in one)
    save_here_cinematic_frame();
    return skip_cinematics_env();
}

// Field of view (Video tab, g_settings.fov): the first-person camera's vertical FOV, 55 degrees in the game (86
// horizontal at 16:9). The game takes its default from one float (CCameraManagerMP1::GetDefaultFirstPersonVerticalFOV,
// unnamed data): the first-person camera when it's made, the morph ball camera on its way back to it, animated cameras
// handing back. The camera already made keeps its own (CGameCameraMP1: +0x25c the FOV now, +0x280 / +0x284 an
// interpolation's start / target, +0x278 its time left, +0x270 bit 0 "changed"): that one is set as well while it's
// the current camera and not interpolating, unless the game aimed it somewhere of its own.
#define FP_FOV_DEFAULT (MAIN_BASE + 0x20e7a70)
static uint64_t g_player_seen;  // the frame the player last updated (rt_player_frame; 0: not yet)

int rt_fov(void) {  // (LARECOMP_FOV: test override)
    static int env = -2;
    if (env == -2) env = getenv("LARECOMP_FOV") ? atoi(getenv("LARECOMP_FOV")) : -1;
    int f = env > 0 ? env : g_settings.fov;
    return f < FOV_MIN ? FOV_MIN : f > FOV_MAX ? FOV_MAX : f;
}

// The game is in play: the player updated just now (rt_player_frame). Not in its pause menu, map, title screen or
// loading (runtime/hle/input.c: keys mean menu keys then, and the mouse is let go).
bool game_in_play(void) {
    extern uint64_t vk_frame_counter(void);
    return g_player_seen && vk_frame_counter() <= g_player_seen + 2;
}
// The player updated within the last `frames` frames (runtime/kernel.c's short-stall report: stalls in play, not
// the loads between rooms or the boot)
bool game_played_recently(uint64_t frames) {
    extern uint64_t vk_frame_counter(void);
    return g_player_seen && vk_frame_counter() <= g_player_seen + frames;
}

#define GUEST_PTR_OK(p) ((p) >= GUEST_LO && (p) < GUEST_HI && !((p) & 7))

// The in-game GUI's screen (NInGameGuiStatesMP1::EInGameGuiState; 0: no game running). CInGameGuiManagerMP1 keeps the
// screen it's on or going to at +0x2e4 and the one before at +0x2e0 (BeginStateTransition; IsGamePaused: either
// above 1, in play). The manager is CGameIOWinMP1's +0x48, noted as CGameIOWinMP1::FrameBegin runs each frame: a
// virtual call, so the runtime steps in at dispatch (hle_override) - no patch, the game code players built stays.
static uint64_t g_gui_mgr, g_gui_seen;
static _Atomic uint64_t g_gui_seen_ns;  // (when, by the clock: the Discord status' thread, runtime/hle/playlog.c)
static GuestFn g_frame_begin, g_camera_behavior;

RT_ON_RESET(gui_reset) { g_gui_mgr = g_gui_seen = g_gui_seen_ns = 0; }

uint64_t game_screens_seen_ns(void) { return g_gui_seen_ns; }  // (0: not since the game booted)

static void rt_frame_begin(Cpu *c) {
    extern uint64_t vk_frame_counter(void);
    uint64_t m = LD64(c->x[0] + 0x48);
    g_gui_mgr = GUEST_PTR_OK(m) ? m : 0;
    g_gui_seen = vk_frame_counter();
    g_gui_seen_ns = plat_now_ns();
    if (g_gui_mgr) {
        static uint32_t was[2] = {~0u, ~0u};
        uint32_t s[2] = {LD32(g_gui_mgr + 0x2e0), LD32(g_gui_mgr + 0x2e4)};
        if (s[0] != was[0] || s[1] != was[1])
            LOG("[gui] frame %llu: screen %u (from %u)\n", (unsigned long long)g_gui_seen, s[1], s[0]);
        was[0] = s[0], was[1] = s[1];
        extern void save_here_paused_frame(void);  // (runtime/hle/saveanywhere.c: a save asked for here waits)
        if (s[0] > 1 || s[1] > 1) save_here_paused_frame();
    }
    g_frame_begin(c);
}

static float *player_transform(uint64_t player);

// (debug) LARECOMP_LOG_FLUID=1: CPlayerMP1::FluidFXThink (a virtual call: hle_override) - Samus entering, in or leaving
// water - with the water's box (CScriptTriggerMP1::GetTriggerBoundsWR: its top is the surface the physics use) and
// her position, as the state changes ("[fluid]")
static GuestFn g_fluid_fx;
static void rt_fluid_fx(Cpu *c) {
    static uint32_t was = ~0u;
    static float *box;
    uint32_t state = (uint32_t)c->x[1];
    uint64_t water = c->x[2];
    if (state != was) {
        was = state;
        if (!box) box = hle_alloc(32);
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        c->x[0] = water;
        c->x[8] = (uint64_t)(uintptr_t)box;
        guest_call(c, guest_sym("_ZNK17CScriptTriggerMP118GetTriggerBoundsWREv"));
        *c = *saved;
        free(saved);
        float *m = player_transform(c->x[0]);
        LOG("[fluid] state %u water %llx box %.2f %.2f %.2f .. %.2f %.2f %.2f, Samus at %.2f %.2f %.2f\n", state,
            (unsigned long long)water, box[0], box[1], box[2], box[3], box[4], box[5], m ? m[3] : 0, m ? m[7] : 0, m ? m[11] : 0);
    }
    g_fluid_fx(c);
}

// (debug) LARECOMP_BALLCAM_LOG=1: CBallCameraMP1::Think (a virtual call: hle_override) - after each tick the ball moves,
// its estimate of the ball's top speed (+0x3f0, rt_ball_top_speed), the ball's speed (+0x3ec), the factor its distance
// follows (+0x40c) and that distance (+0x294), with the tick's dt ("[ballcam]", issue #105; at most 3000 lines)
static GuestFn g_ballcam_think;
static void rt_ballcam_think(Cpu *c) {
    uint64_t cam = c->x[0];
    uint32_t dtb = (uint32_t)c->v[0];  // (Think(float dt, CStateManager &): dt in s0)
    g_ballcam_think(c);
    static int n;
    if (n >= 3000 || !GUEST_PTR_OK(cam)) return;
    const float *f = (const float *)(uintptr_t)cam;
    float dt, top = f[0x3f0 / 4], speed = f[0x3ec / 4], factor = f[0x40c / 4], dist = f[0x294 / 4];
    memcpy(&dt, &dtb, 4);
    if (speed < 0.5f) return;
    n++;
    LOG("[ballcam] dt %.5f top speed %.6f, speed %.3f, factor %.3f, distance %.3f\n", dt, top, speed, factor, dist);
}

// ... and each water in the area once, as it thinks (CScriptWaterMP1::Think: a virtual call), with its box ("[water]"):
// where to put Samus to test leaving water
static GuestFn g_water_think;
static void rt_water_think(Cpu *c) {
    static uint64_t seen[64];
    static int nseen;
    uint64_t w = c->x[0];
    bool known = false;
    for (int i = 0; i < nseen; i++) known |= seen[i] == w;
    if (!known && nseen < 64) {
        seen[nseen++] = w;
        static float *box;
        if (!box) box = hle_alloc(32);
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        c->x[0] = w;
        c->x[8] = (uint64_t)(uintptr_t)box;
        guest_call(c, guest_sym("_ZNK17CScriptTriggerMP118GetTriggerBoundsWREv"));
        *c = *saved;
        free(saved);
        LOG("[water] %llx box %.2f %.2f %.2f .. %.2f %.2f %.2f\n", (unsigned long long)w, box[0], box[1], box[2], box[3],
            box[4], box[5]);
    }
    g_water_think(c);
}

// ... and each steam (CScriptSteamMP1::Think, a trigger too: the box in which it fogs the visor), once ("[steam]")
static GuestFn g_steam_think;
static void rt_steam_think(Cpu *c) {
    static uint64_t seen[64];
    static int nseen;
    uint64_t s = c->x[0];
    bool known = false;
    for (int i = 0; i < nseen; i++) known |= seen[i] == s;
    if (!known && nseen < 64) {
        seen[nseen++] = s;
        static float *box;
        if (!box) box = hle_alloc(32);
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        c->x[0] = s;
        c->x[8] = (uint64_t)(uintptr_t)box;
        guest_call(c, guest_sym("_ZNK17CScriptTriggerMP118GetTriggerBoundsWREv"));
        *c = *saved;
        free(saved);
        LOG("[steam] %llx box %.2f %.2f %.2f .. %.2f %.2f %.2f\n", (unsigned long long)s, box[0], box[1], box[2], box[3],
            box[4], box[5]);
    }
    g_steam_think(c);
}

static GuestFn g_fp_think;
static void rt_fp_think(Cpu *c);
static GuestFn g_inventory_draw;
static void rt_inventory_draw(Cpu *c);
static void rt_camera_behavior(Cpu *c);

// Shots in water at 90 and 120 fps. CGameProjectileMP1::UpdateProjectileMovement(dt) moves a projectile - Samus' beams
// and missiles, enemies' shots - by advancing its weapon (CProjectileWeapon::Update, a virtual call: 0x7001018ad8) by
// dt, or while it's in water (+0x3f8 bit 2) by 37.5 * dt * dt: Metroid Prime's slowdown under water, 0.625 * dt at
// the 1/60 s step it was made for. At 1/120 that's 0.3125 * dt - half the speed again - and at 1/90 0.42 * dt, so
// shots crawled under water (a player's report, 2026-11-07: "beam shots / enemy shots travelled incredibly slowly").
// That call gets 37.5 * dt / 60 instead: 0.625 * dt at every rate. At 60 it's left alone (the game's own).
// (debug) LARECOMP_SHOT_LOG=1: each shot's position and the game time, as it moves ("[shot]"); 2: every shot moves as
// in water (the speed checked at any rate without water); 3: as 2 with the game's own 37.5 * dt * dt.
static float ldf(uint64_t a) { float f; memcpy(&f, (const void *)(uintptr_t)a, 4); return f; }
static GuestFn g_weapon_update;
static void rt_weapon_update(Cpu *c) {
    static int dbg = -1;
    if (dbg < 0) dbg = getenv("LARECOMP_SHOT_LOG") ? atoi(getenv("LARECOMP_SHOT_LOG")) : 0;
    uint64_t proj = c->x[20];
    bool moving = c->x[30] == MAIN_BASE + 0x1018adc && GUEST_PTR_OK(proj);  // (from UpdateProjectileMovement)
    if (moving && ((LD8(proj + 0x3f8) & 4) || dbg >= 2) && (rt_sim_step_bits(0) != 0x3c888889u || dbg >= 2)) {
        float dt;
        uint32_t b = (uint32_t)c->v[8];  // (its dt, kept in s8 across the call)
        memcpy(&dt, &b, 4);
        double use = (double)(dbg == 3 ? 37.5f * dt * dt : 37.5f * dt / 60.0f);
        uint64_t u;
        memcpy(&u, &use, 8);
        c->v[0] = (__uint128_t)u;
    }
    g_weapon_update(c);
    static int nlog;
    if (dbg && moving && nlog < 400) {
        nlog++;
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        c->x[0] = proj;
        guest_call(c, guest_sym("_ZNK9CActorMP112GetTransformEv"));
        uint64_t m = c->x[0];
        LOG("[shot] %llx t %.4f s at %.3f %.3f %.3f water %d\n", (unsigned long long)proj, game_sim_ns() / 1e9,
            ldf(m + 0xc), ldf(m + 0x1c), ldf(m + 0x2c), (LD8(proj + 0x3f8) >> 2) & 1);
        *c = *saved;
        free(saved);
    }
}

// ---- Impulse triggers at 90 and 120 fps (Hall of the Elders: the statue's throw falls short at 90)
// A trigger with an impulse force (+0x24c > 0, +0x250 bit 13: the "kick" boxes that carry the Morph Ball along the
// rooms' ball paths) gives each object inside it force * dt * 60 per tick (CScriptTriggerMP1::UpdateInhabitants) - the
// same push per second at any rate. But the box lets go of the object a tick after it has left: that last push still
// lands, and the object travels the whole next tick under it. At 60 that's 1/60 s of extra push past each box, at 90
// 1/90 s, at 120 1/120 s - so at the higher rates the ball leaves every kick box a little slower. Hall of the Elders'
// throw was made just barely high enough at 60: up its shaft (kicks of 1000 and 820), the ball tops out at 72.51 for a
// ledge at 72.2; at 90 it peaks at 71.92 and falls back down (a player's report, 2026-11-18; 120 happened to make
// 72.6). So as an object leaves an impulse trigger, it gets the rest of that 60 fps push: the trigger's impulse times
// 1 - dt * 60 (a third of one at 90, half at 120) - with UpdateInhabitants' own conditions (an unmorphed Samus
// isn't pushed unless the trigger says so; a push scaled by overlap - bit 15 - has nothing left to scale by). At 60
// nothing changes. CScriptTriggerMP1::InhabitantExited (empty; a virtual call, vtable +0x188) is called as each object
// leaves. LARECOMP_KICK_TOPUP=0: off (the game's own); LARECOMP_KICK_TOPUP_LOG=1 logs each top-up ("[kick]").
static GuestFn g_inhabitant_exited;
static void rt_inhabitant_exited(Cpu *c) {
    static int on = -1, log = -1;
    if (on < 0) {
        const char *e = getenv("LARECOMP_KICK_TOPUP");
        on = !e || atoi(e) != 0;
        log = getenv("LARECOMP_KICK_TOPUP_LOG") != NULL;
    }
    uint64_t t = c->x[0], actor = c->x[1], mgr = c->x[2];
    uint32_t sb = rt_sim_step_bits(0);
    float step;
    memcpy(&step, &sb, 4);
    float k = 1.0f - step * 60.0f;
    if (on && k > 0.01f && (LD8(t + 0x18) & 1) && ldf(t + 0x24c) > 0 && (LD32(t + 0x250) & 0x2000) &&
        !(LD32(t + 0x250) & 0x8000) && !(LD8(t + 0x26c) & 0x80) && GUEST_PTR_OK(actor)) {
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        bool push = true;
        if (!(LD8(t + 0x26c) & 0x40)) {  // (an unmorphed Samus: no push, as UpdateInhabitants does)
            c->x[0] = actor;
            guest_call(c, guest_sym("_Z10TCastToPtrI10CPlayerMP1EPT_P10CEntityMP1"));
            uint64_t p = c->x[0];
            if (p && LD32(p + 0x4d4) == 0 && LD32(p + 0x3f0) == 0) push = false;
        }
        uint64_t pa = 0;
        if (push) {
            c->x[0] = actor;
            guest_call(c, guest_sym("_Z10TCastToPtrI16CPhysicsActorMP1EPT_P10CEntityMP1"));
            pa = c->x[0];
        }
        if (pa) {
            static float *v;
            if (!v) v = hle_alloc(32);
            for (int i = 0; i < 3; i++) v[i] = ldf(t + 0x240 + 4 * i) * k;
            v[4] = v[5] = v[6] = 0;  // (no turn: CAxisAngle zero)
            c->x[0] = pa, c->x[1] = mgr, c->x[2] = (uint64_t)(uintptr_t)v, c->x[3] = (uint64_t)(uintptr_t)(v + 4);
            guest_call(c, guest_sym("_ZN16CPhysicsActorMP114ApplyImpulseWRER13CStateManagerRK9CVector3fRK10CAxisAngle"));
            c->x[0] = pa, c->x[1] = mgr;
            guest_call(c, guest_sym("_ZN16CPhysicsActorMP120UseCollisionImpulsesER13CStateManager"));
            if (log)
                LOG("[kick] tick %llu trigger %llx: %.1f %.1f %.1f more as %llx leaves\n",
                    (unsigned long long)game_ticks_total(), (unsigned long long)t, v[0], v[1], v[2],
                    (unsigned long long)actor);
        }
        *c = *saved;
        free(saved);
    }
    g_inhabitant_exited(c);
}

// (debug) LARECOMP_LOG_TRIGGERS=1: each trigger (CScriptTriggerMP1::Think, CScriptBallTriggerMP1::Think: virtual
// calls) once, as it first thinks: its box, force field (+0x240 the vector, +0x24c its magnitude; +0x250 the flags -
// bit 13: an impulse each tick), +0x26c - and a ball trigger's pull (+0x270 force, +0x274 angle, +0x278 reach,
// +0x27c the direction, +0x288 flags). "[trigger]"
static GuestFn g_trigger_think, g_ball_trigger_think;
static void log_trigger(Cpu *c, bool ball) {
    static int on = -1;
    if (on < 0) on = getenv("LARECOMP_LOG_TRIGGERS") != NULL;
    if (!on) return;
    static uint64_t seen[256];
    static int nseen;
    uint64_t t = c->x[0];
    for (int i = 0; i < nseen; i++)
        if (seen[i] == t) return;
    if (nseen == 256) return;
    seen[nseen++] = t;
    static float *box;
    if (!box) box = hle_alloc(32);
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[8] = (uint64_t)(uintptr_t)box;
    guest_call(c, guest_sym("_ZNK17CScriptTriggerMP118GetTriggerBoundsWREv"));
    *c = *saved;
    free(saved);
    LOG("[trigger] %llx%s active %d box %.2f %.2f %.2f .. %.2f %.2f %.2f force %.2f %.2f %.2f mag %.2f flags %x/%x\n",
        (unsigned long long)t, ball ? " (ball)" : "", LD8(t + 0x18) & 1, box[0], box[1], box[2], box[3], box[4], box[5],
        ldf(t + 0x240), ldf(t + 0x244), ldf(t + 0x248), ldf(t + 0x24c), LD32(t + 0x250), LD8(t + 0x26c));
    if (ball)
        LOG("[trigger] %llx pull %.2f angle %.1f reach %.2f dir %.2f %.2f %.2f flags %x\n", (unsigned long long)t,
            ldf(t + 0x270), ldf(t + 0x274), ldf(t + 0x278), ldf(t + 0x27c), ldf(t + 0x280), ldf(t + 0x284), LD8(t + 0x288));
}
// (debug) LARECOMP_ACTIVATE_TRIGGERS=<frame>:<x0>,<y0>,<z0>,<x1>,<y1>,<z1>: from that frame on, each inactive trigger
// whose box lies inside that box is made active as it thinks (CEntityMP1::SetActive) - a scripted sequence's force
// fields tried without playing the sequence. "[trigger] ... activated"
static void activate_trigger(Cpu *c) {
    static long at = -2;
    static float r[6];
    if (at == -2) {
        const char *e = getenv("LARECOMP_ACTIVATE_TRIGGERS");
        at = e && sscanf(e, "%ld:%f,%f,%f,%f,%f,%f", &at, &r[0], &r[1], &r[2], &r[3], &r[4], &r[5]) == 7 ? at : -1;
    }
    extern uint64_t vk_frame_counter(void);
    uint64_t t = c->x[0];
    if (at < 0 || (long)vk_frame_counter() < at || (LD8(t + 0x18) & 1)) return;
    static float *box;
    if (!box) box = hle_alloc(32);
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[8] = (uint64_t)(uintptr_t)box;
    guest_call(c, guest_sym("_ZNK17CScriptTriggerMP118GetTriggerBoundsWREv"));
    bool in = true;
    for (int i = 0; i < 3; i++) in &= box[i] >= r[i] && box[3 + i] <= r[3 + i];
    if (in) {
        c->x[0] = t, c->x[1] = 1;
        guest_call(c, guest_sym("_ZN10CEntityMP19SetActiveEb"));
        LOG("[trigger] %llx activated (box %.2f %.2f %.2f .. %.2f %.2f %.2f)\n", (unsigned long long)t, box[0], box[1],
            box[2], box[3], box[4], box[5]);
    }
    *c = *saved;
    free(saved);
}
// (debug) LARECOMP_KILL_GHOSTS=<frame>: from that frame on, each active Chozo Ghost dies as it thinks (its virtual
// Death, vtable +0x1b8, as CStateManagerGameLogicMP1::ApplyLocalDamage calls it: state 0x14) - a room's ghost fight
// over without fighting it (Hall of the Elders' sequence in a test run). CChozoGhostMP1::Think is a virtual call.
static GuestFn g_ghost_think;
static void rt_ghost_think(Cpu *c) {
    static long at = -2;
    static uint64_t vt;
    if (at == -2) {
        at = getenv("LARECOMP_KILL_GHOSTS") ? atol(getenv("LARECOMP_KILL_GHOSTS")) : -1;
        vt = guest_sym("_ZTV14CChozoGhostMP1") + 0x10;
    }
    extern uint64_t vk_frame_counter(void);
    uint64_t a = c->x[0];
    static uint64_t dead[32];
    static int ndead;
    bool done = false;
    for (int i = 0; i < ndead; i++) done |= dead[i] == a;
    if (at >= 0 && (long)vk_frame_counter() >= at && !done && ndead < 32 && LD64(a) == vt && (LD8(a + 0x18) & 1)) {
        dead[ndead++] = a;
        static float *dir;
        if (!dir) dir = hle_alloc(16);
        dir[0] = 0, dir[1] = 1, dir[2] = 0;
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        // (Think's mgr is already in x1: Death takes it there too)
        c->x[2] = (uint64_t)(uintptr_t)dir;
        c->x[3] = 0x14;
        guest_call(c, LD64(LD64(a) + 0x1b8));
        *c = *saved;
        free(saved);
        LOG("[ghost] %llx killed (frame %llu)\n", (unsigned long long)a, (unsigned long long)vk_frame_counter());
        return;
    }
    g_ghost_think(c);
}

static uint64_t g_player, g_player_mgr;  // (below: the latest player and its state manager)
// (debug) LARECOMP_HIT_DT=<frame>:<weapon type>:<x>,<y>,<z>: at that frame the damageable trigger nearest that point
// (CScriptDamageableTriggerMP1 - Hall of the Elders' beam slots) takes 1000 damage of that weapon type (0 Power,
// 1 Ice, 2 Wave, 3 Plasma) from the player, through CStateManagerGameLogicMP1::ApplyDamage as a shot's hit does - a
// slot "shot" without aiming. Each one is logged once as it thinks ("[dt]").
static GuestFn g_dt_think;
static void rt_dt_think(Cpu *c) {
    static long at = -2;
    static int weapon;
    static float want[3];
    if (at == -2) {
        const char *e = getenv("LARECOMP_HIT_DT");
        at = e && sscanf(e, "%ld:%d:%f,%f,%f", &at, &weapon, &want[0], &want[1], &want[2]) == 5 ? at : -1;
    }
    enum { MAXDT = 64 };
    static uint64_t seen[MAXDT];
    static float pos[MAXDT][3];
    static int nseen;
    uint64_t t = c->x[0];
    int k = -1;
    for (int i = 0; i < nseen; i++)
        if (seen[i] == t) k = i;
    if (k < 0 && nseen < MAXDT) {
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        guest_call(c, guest_sym("_ZNK9CActorMP112GetTransformEv"));
        uint64_t m = c->x[0];
        *c = *saved;
        free(saved);
        k = nseen++;
        seen[k] = t, pos[k][0] = ldf(m + 0xc), pos[k][1] = ldf(m + 0x1c), pos[k][2] = ldf(m + 0x2c);
        LOG("[dt] %llx at %.2f %.2f %.2f active %d\n", (unsigned long long)t, pos[k][0], pos[k][1], pos[k][2],
            LD8(t + 0x18) & 1);
    }
    extern uint64_t vk_frame_counter(void);
    if (at >= 0 && (long)vk_frame_counter() >= at && g_player && g_player_mgr) {
        int best = -1;
        float bd = 1e30f;
        for (int i = 0; i < nseen; i++) {
            float dx = pos[i][0] - want[0], dy = pos[i][1] - want[1], dz = pos[i][2] - want[2], d = dx * dx + dy * dy + dz * dz;
            if (d < bd) bd = d, best = i;
        }
        if (best == k && !(LD8(t + 0x18) & 1)) {  // (an inactive one is made active first, hit 4 frames later)
            Cpu *saved = malloc(sizeof *saved);
            *saved = *c;
            c->x[1] = 1;
            guest_call(c, guest_sym("_ZN10CEntityMP19SetActiveEb"));
            *c = *saved;
            free(saved);
            LOG("[dt] %llx activated\n", (unsigned long long)t);
            at = (long)vk_frame_counter() + 4;
        } else if (best == k) {  // (hit as that one thinks: the state manager is in x1)
            at = -1;
            static uint8_t *mem;
            if (!mem) mem = hle_alloc(0x80);
            uint8_t *info = mem, *opt = mem + 0x40;
            memset(mem, 0, 0x80);
            info[0] = (uint8_t)weapon, info[1] = 4;  // CWeaponModeMP1: the type, then flags (as a trigger's damage)
            float dmg = 1000, one = 1;
            memcpy(info + 4, &dmg, 4), memcpy(info + 8, &dmg, 4);
            uint64_t inv = 0;
            Cpu *saved = malloc(sizeof *saved);
            *saved = *c;
            guest_call(c, guest_sym("_ZN9CObjectId7InvalidEv"));
            inv = c->x[0];
            memcpy(info + 0x14, (void *)(uintptr_t)inv, 16);
            memcpy(info + 0x24, &one, 4);
            guest_call(c, guest_sym("_ZN14CDataEnumValue7InvalidEv"));
            ST32(info + 0x28, LD32(c->x[0]));
            guest_call(c, guest_sym("_ZN26NStateManagerLogicDefaults21default_damage_filterEv"));
            uint64_t filter = c->x[0];
            guest_call(c, guest_sym("_ZN26NStateManagerLogicDefaults21default_knockback_dirEv"));
            uint64_t knock = c->x[0];
            uint64_t mgr = saved->x[1], logic = LD64(mgr + 0x4e0150);
            uint32_t me = LD32(g_player + 0x10), it = LD32(t + 0x10);
            c->x[0] = logic, c->x[1] = mgr, c->x[2] = me, c->x[3] = it, c->x[4] = me;
            c->x[5] = (uint64_t)(uintptr_t)info, c->x[6] = filter, c->x[7] = knock;
            c->sp -= 0x20;  // (two stack arguments: the optional position, then the bool)
            ST64(c->sp, (uint64_t)(uintptr_t)opt);
            ST8(c->sp + 8, 1);
            guest_call(c, guest_sym("_ZN25CStateManagerGameLogicMP111ApplyDamageER13CStateManager15CValueVersionIdIjjtLj16ELj16EES3_S3_RK14CDamageInfoMP1RK18CMaterialFilterMP1RK9CVector3fRKN4rstl15optional_objectISA_Lb0EEEb"));
            *c = *saved;
            free(saved);
            LOG("[dt] %llx at %.2f %.2f %.2f hit with weapon %d\n", (unsigned long long)t, pos[k][0], pos[k][1], pos[k][2],
                weapon);
        }
    }
    g_dt_think(c);
}

// (debug) LARECOMP_TRACE_PLAYER=<from>:<to> (frames): every simulation tick in between, the player's position and
// velocity ("[trace]"), and each force trigger the player is in or within a unit of, with its force ("[kick]") -
// traced from the triggers' Think, which runs every tick, cutscenes included.
static float *player_transform(uint64_t player);
static void trace_player(Cpu *c) {
    static long from = -2, to;
    if (from == -2) {
        const char *e = getenv("LARECOMP_TRACE_PLAYER");
        if (!e || sscanf(e, "%ld:%ld", &from, &to) != 2) from = -1;
    }
    extern uint64_t vk_frame_counter(void);
    long f = (long)vk_frame_counter();
    if (from < 0 || f < from || f > to || !g_player || !g_player_mgr) return;
    float *m = player_transform(g_player);
    if (!m) return;
    static uint64_t last_tick = ~0ull;
    uint64_t tick = game_ticks_total();
    if (tick != last_tick) {
        last_tick = tick;
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        c->x[0] = g_player, c->x[1] = g_player_mgr;
        guest_call(c, guest_sym("_ZNK16CPhysicsActorMP113GetVelocityWRERK13CStateManager"));
        uint64_t v = c->x[0];
        *c = *saved;
        free(saved);
        LOG("[trace] frame %ld tick %llu pos %.3f %.3f %.3f vel %.3f %.3f %.3f\n", f, (unsigned long long)tick, m[3],
            m[7], m[11], ldf(v), ldf(v + 4), ldf(v + 8));
    }
    uint64_t t = c->x[0];
    if (!(ldf(t + 0x24c) > 0) || !(LD8(t + 0x18) & 1)) return;
    static float *box;
    if (!box) box = hle_alloc(32);
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[8] = (uint64_t)(uintptr_t)box;
    guest_call(c, guest_sym("_ZNK17CScriptTriggerMP118GetTriggerBoundsWREv"));
    *c = *saved;
    free(saved);
    bool near = true;
    for (int i = 0; i < 3; i++) near &= m[3 + 4 * i] >= box[i] - 1.5f && m[3 + 4 * i] <= box[3 + i] + 1.5f;
    if (near)
        LOG("[kick] tick %llu trigger %llx force %.0f %.0f %.0f flags %x/%x inhabitants %d\n", (unsigned long long)tick,
            (unsigned long long)t, ldf(t + 0x240), ldf(t + 0x244), ldf(t + 0x248), LD32(t + 0x250), LD8(t + 0x26c),
            (int)LD32(t + 0x208));
}

static void rt_trigger_think(Cpu *c) {
    log_trigger(c, false);
    activate_trigger(c);
    trace_player(c);
    g_trigger_think(c);
}
static void rt_ball_trigger_think(Cpu *c) { log_trigger(c, true); activate_trigger(c); g_ball_trigger_think(c); }

// ---- Particle effects at 90 and 120 fps (issue #17: the arm cannon's muzzle flash)
// A particle system (CElementGen) runs in whole 1/60 s frames. CElementGen::Update (a virtual call: the jobs that
// update effects make it) adds the time it's given to the system's time, kept in frames (+0x30, a double: dt * 60 to
// 1/256 of a frame), and runs a frame - where the system emits - each time that passes a whole number (InternalUpdate;
// the frame count is +0x2c). At 60 a new system's first update adds a whole frame, so its frame 0 runs at once. At
// 120 the first adds half a frame and frame 0 waits for the second update; at 90 likewise. So every new effect came a
// tick late - the Power Beam's flash two frames after its shot, not with it - and one the game stopped within that
// tick never emitted at all: the muzzle flash (CGunWeaponMP1 +0x588, a CEffectModule started for each shot by
// CGunWeaponMP1::Fire) is stopped by CGunWeaponMP1::Reset when the fire button comes up, and letting go as the last
// shot of a rapid-fire burst leaves stops its flash the next tick (CEffectModule::Stop: emission off) - at 120, before
// its frame 0. A player's report: "Third muzzle flash on power beam doesn't show on 120 fps mode".
// A new system (+0xa0 bit 12, its first update still to come, at frame 0 and time 0) now starts that update's time
// short of a whole frame, so frame 0 runs in its first update as at 60; its later frames keep their spacing in time.
// At 60 nothing changes. (A system with its own time scale, PSTS, steps by more or less than dt * 60: one slower than
// that starts as before, one faster still runs frame 0 at once.)
// (debug) LARECOMP_LOG_MUZZLE=1: each shot (CPowerBeamMP1::Fire), its flash starting and stopping (CEffectModule::Start
// / Stop) and each update of the flash's systems, with their frame, time, flags (+0xa0) and the weapon's muzzle effect
// index (+0x5f0: 0 the shot's flash is drawn, 1 the charge's) - "[muzzle]".
static GuestFn g_gen_update, g_muzzle_start, g_muzzle_stop, g_beam_fire;
static int g_log_muzzle = -1;
static uint64_t g_muzzle_mod, g_muzzle_weapon;
static double ldd(uint64_t a) { double d; memcpy(&d, (const void *)(uintptr_t)a, 8); return d; }

static int gen_desc(char *b, size_t n, uint64_t g) {
    if (!GUEST_PTR_OK(g)) return snprintf(b, n, " -");
    return snprintf(b, n, " %llx[f%d t%.3f fl%04x]", (unsigned long long)g & 0xffffff, (int)LD32(g + 0x2c),
                    ldd(g + 0x30), LD16(g + 0xa0));
}

static void muzzle_log(const char *what) {
    uint64_t m = g_muzzle_mod, w = g_muzzle_weapon;
    if (!GUEST_PTR_OK(m)) return;
    char b[512];
    int k = snprintf(b, sizeof b, "[muzzle] tick %llu %s: idx %d active", (unsigned long long)game_ticks_total(), what,
                     GUEST_PTR_OK(w) ? (int)LD32(w + 0x5f0) : -1);
    k += gen_desc(b + k, sizeof b - k, LD64(m + 0x10));
    int nf = (int)LD32(m + 0x20);
    uint64_t arr = LD64(m + 0x28);
    k += snprintf(b + k, sizeof b - k, " fading %d:", nf);
    for (int i = 0; i < nf && i < 4 && GUEST_PTR_OK(arr); i++) k += gen_desc(b + k, sizeof b - k, LD64(arr + 16 * i));
    LOG("%s\n", b);
}

static bool muzzle_gen(uint64_t g) {  // one of the flash module's systems (active or fading)
    uint64_t m = g_muzzle_mod;
    if (!GUEST_PTR_OK(m)) return false;
    bool r = LD64(m + 0x10) == g;
    int nf = (int)LD32(m + 0x20);
    uint64_t arr = LD64(m + 0x28);
    for (int i = 0; i < nf && i < 4 && GUEST_PTR_OK(arr); i++) r |= LD64(arr + 16 * i) == g;
    return r;
}

// ---- Effects that follow something, above 60 fps (issue #198: the charge ball trailing the arm cannon)
// A particle system places itself and its particles in its frames, a whole 1/60 s each (above). What it's attached to
// moves it every tick through CParticleGen::SetExternalTranslation and SetExternalRotation - the gun its charge ball
// and glows (CGunWeaponMP1::UpdateGunFx), enemies and objects theirs - but the system reads that only in a frame: at
// 144 every 2-3 ticks, and in between it was drawn where its last one had left it, trailing the cannon in a turn. Above
// 60 fps an update without a frame now places a system that was moved: the game's own CElementGen::
// HACK_ForceUpdateSysAndEmitter (its place, from what it's attached to) and HACK_ForceUpdateRenderState (what's drawn),
// child systems too. Time, emission and the particles' own motion still go by its frames. LARECOMP_FOLLOW_FX=0: off.
static GuestFn g_set_ext_pos, g_set_ext_rot;
static uint64_t g_force_sys, g_force_render, g_elementgen_vt;
static struct { _Atomic uint64_t gen; float pos[3], rot[4]; bool moved; } g_fx_at[1024];

static bool follow_fx_on(void) {
    static int on = -1;
    if (on < 0) on = !getenv("LARECOMP_FOLLOW_FX") || atoi(getenv("LARECOMP_FOLLOW_FX"));
    return on && g_force_sys && g_force_render && rt_sim_step_bits(0) != 0x3c888889u && game_frame_rate() > 60;
}

static int fx_slot(uint64_t g, bool take) {
    uint32_t h = (uint32_t)((g * 0x9E3779B97F4A7C15ull) >> 54);  // (10 bits)
    for (int i = 0; i < 8; i++) {
        uint32_t s = (h + i) & 1023;
        uint64_t was = g_fx_at[s].gen;
        if (was == g) return (int)s;
        if (!was && take && atomic_compare_exchange_strong(&g_fx_at[s].gen, &was, g)) return (int)s;
    }
    if (!take) return -1;
    g_fx_at[h].gen = g;  // (a full run: the first slot is taken over)
    return (int)h;
}

static void fx_moved(uint64_t g, uint64_t v, bool rot) {
    if (!follow_fx_on() || !GUEST_PTR_OK(g) || v < GUEST_LO || v >= GUEST_HI || LD64(g) != g_elementgen_vt) return;
    int s = fx_slot(g, true);
    float *last = rot ? g_fx_at[s].rot : g_fx_at[s].pos;
    size_t n = rot ? 16 : 12;
    if (!memcmp(last, (const void *)(uintptr_t)v, n)) return;
    memcpy(last, (const void *)(uintptr_t)v, n);
    g_fx_at[s].moved = true;
}

static void rt_set_ext_pos(Cpu *c) {
    uint64_t g = c->x[0], v = c->x[1];
    g_set_ext_pos(c);
    fx_moved(g, v, false);
}

static void rt_set_ext_rot(Cpu *c) {
    uint64_t g = c->x[0], v = c->x[1];
    g_set_ext_rot(c);
    fx_moved(g, v, true);
}

static void fx_follow(Cpu *c, uint64_t g, uint32_t frame_was) {  // (after its update)
    if (!follow_fx_on()) return;
    int s = fx_slot(g, false);
    if (s < 0 || !g_fx_at[s].moved) return;
    g_fx_at[s].moved = false;
    if (LD32(g + 0x2c) != frame_was) return;  // (a frame ran: it's placed)
    Cpu saved = *c;
    c->x[0] = g, c->x[1] = 1;  // (CParticleGen::ERecursive)
    guest_call(c, g_force_sys);
    c->x[0] = g, c->x[1] = 1;
    guest_call(c, g_force_render);
    *c = saved;
}

static void rt_gen_update(Cpu *c) {
    uint64_t g = c->x[0];
    double dt;
    uint64_t db = (uint64_t)c->v[0];
    memcpy(&dt, &db, 8);
    static int own = -1;  // (debug) LARECOMP_PARTICLE_OWN_START=1: the game's own first frame, as before
    if (own < 0) own = getenv("LARECOMP_PARTICLE_OWN_START") && atoi(getenv("LARECOMP_PARTICLE_OWN_START"));
    if (!own && rt_sim_step_bits(0) != 0x3c888889u && (LD16(g + 0xa0) & 0x1000) && LD32(g + 0x2c) == 0 &&
        ldd(g + 0x30) == 0) {
        double frames = floor(dt * 60 * 256 + 0.5) / 256;  // (CParticleGen::CalculateUpdateTicksRequired's rounding)
        if (frames > 0 && frames < 1) {
            double t = 1 - frames;
            memcpy((void *)(uintptr_t)(g + 0x30), &t, 8);
        }
    }
    if (g_log_muzzle <= 0 || !muzzle_gen(g)) {
        uint32_t frame = LD32(g + 0x2c);
        g_gen_update(c);
        fx_follow(c, g, frame);
        return;
    }
    char b0[96], b1[96];
    gen_desc(b0, sizeof b0, g);
    g_gen_update(c);
    gen_desc(b1, sizeof b1, g);
    LOG("[muzzle] tick %llu update dt %.5f:%s ->%s\n", (unsigned long long)game_ticks_total(), dt, b0, b1);
}

static void rt_muzzle_start(Cpu *c) {
    bool ours = c->x[30] == MAIN_BASE + 0xca2ff4;  // (from CGunWeaponMP1::Fire, a normal shot: the weapon in x20)
    if (ours) g_muzzle_mod = c->x[0], g_muzzle_weapon = c->x[20];
    g_muzzle_start(c);
    if (ours) muzzle_log("flash started");
}

static void rt_muzzle_stop(Cpu *c) {
    bool ours = c->x[0] == g_muzzle_mod;
    if (ours)
        LOG("[muzzle] tick %llu flash stopped (behavior %d, from %llx)\n", (unsigned long long)game_ticks_total(),
            (int)c->x[1], (unsigned long long)c->x[30]);
    g_muzzle_stop(c);
    if (ours) muzzle_log("after the stop");
}

static void rt_beam_fire(Cpu *c) {
    extern uint64_t renderer_present_count(void);
    LOG("[muzzle] tick %llu shot, charge stage %d (frame %llu)\n", (unsigned long long)game_ticks_total(), (int)c->x[2],
        (unsigned long long)renderer_present_count());
    g_beam_fire(c);
}

// ---- Menu, map and HUD animations at 30, 90, 120, 144 and 240 fps
// NRenderUtilMPT::TickRenderTimings (from CGameIOWinMP1::UpdateRenderState, once a frame) counts frames - a whole
// 1/60 s each, wrapping at 54000 (the counter at 0x700459cc10) - and keeps their time in seconds next to it (+4,
// GetSecondsMod900): the clock of the pause screen, the map (its Samus icon, refreshing it), the inventory's Samus,
// the Chozo artifact and message screens, the missile display on the HUD and the options console. So at 120 those
// animations ran twice as fast (four times at 240, half at 30). CGameIOWinMP1::UpdateRenderState (a virtual call:
// hle_override) now has that clock advance by the game time the frame ran: the counter is set so the game's tick
// lands on the whole 1/60 s at or below it, and the seconds are put exactly afterwards (what reads them later in the
// frame, the draws on the render thread too, gets the smooth value). At 60 nothing changes. (Fl4sh's "FPS Dynamic"
// Switch mods do the same.) LARECOMP_RENDER_CLOCK=0: the game's own; (debug) LARECOMP_RENDER_CLOCK_LOG=1: that clock
// and the time since the first frame, every 2 s ("[clock]").
#define RENDER_TIMINGS (MAIN_BASE + 0x459cc10)
static GuestFn g_update_render_state;
static void render_clock_log(void) {
    static int log = -1;
    static uint64_t t0, next;
    if (log < 0) log = getenv("LARECOMP_RENDER_CLOCK_LOG") != NULL;
    if (!log) return;
    uint64_t now = plat_now_ns();
    if (!t0) t0 = next = now;
    if (now < next) return;
    next += 2000000000ull;
    LOG("[clock] render clock %.3f s, %.3f s since the first frame, game time %.3f s, %d fps\n",
        ldf(RENDER_TIMINGS + 4), (now - t0) / 1e9, game_sim_ns() / 1e9, game_frame_rate());
}
static void rt_update_render_state(Cpu *c) {
    static int on = -1;
    if (on < 0) on = !getenv("LARECOMP_RENDER_CLOCK") || atoi(getenv("LARECOMP_RENDER_CLOCK")) != 0;
    int fps = game_frame_rate();
    if (!on || fps == 60) {
        g_update_render_state(c);
        render_clock_log();
        return;
    }
    static double clk;
    static float put;
    static bool have;
    static uint64_t sim_was;
    float now = ldf(RENDER_TIMINGS + 4);
    uint64_t sim = game_sim_ns();
    double d = (double)(sim - sim_was) / 1e9;  // (the game time this frame ran: a frame below the rate picked runs more)
    if (!have || now != put) clk = now, d = 1.0 / fps;  // (the game's own: the first frame, or back from 60 fps)
    if (!(d >= 0 && d < 0.25)) d = 1.0 / fps;
    sim_was = sim;
    clk += d;
    if (clk >= 900) clk -= 900;
    uint32_t k = (uint32_t)(clk * 60);
    if (k >= 54000) k = 53999;
    ST32(RENDER_TIMINGS, k ? k - 1 : 53999);  // (the game's tick adds one)
    g_update_render_state(c);
    put = (float)clk;
    memcpy((void *)(uintptr_t)(RENDER_TIMINGS + 4), &put, 4);
    have = true;
    render_clock_log();
}

// (debug) LARECOMP_LOD_LOG=1: the levels of detail the models were drawn at (rt_lod_params), every 2 s ("[lod]").
// CModelSceneNodeMP1::PreRenderForContextConcurrent (a virtual call: hle_override) keeps the level it picked for its
// model at +0x2eb.
static GuestFn g_model_prerender;
static _Atomic uint64_t g_lod_seen[4];
static void rt_model_prerender(Cpu *c) {
    uint64_t node = c->x[0];
    g_model_prerender(c);
    uint8_t l = LD8(node + 0x2eb);
    g_lod_seen[l < 4 ? l : 3]++;
    static _Atomic uint64_t next;
    uint64_t now = plat_now_ns(), n = next;
    if (now >= n && atomic_compare_exchange_strong(&next, &n, now + 2000000000ull) && n) {
        uint64_t s[4];
        for (int i = 0; i < 4; i++) s[i] = atomic_exchange(&g_lod_seen[i], 0);
        uint64_t t = s[0] + s[1] + s[2] + s[3];
        LOG("[lod] models drawn at level 0: %.1f%%, 1: %.1f%%, 2: %.1f%%, 3: %.1f%% (%llu)\n", t ? 100.0 * s[0] / t : 0,
            t ? 100.0 * s[1] / t : 0, t ? 100.0 * s[2] / t : 0, t ? 100.0 * s[3] / t : 0, (unsigned long long)t);
    }
}

// ---- The crosshair (Display tab: Crosshair; issue #63)
// The targeting manager (CTargetingManagerMP1::Draw) draws each of the visor's reticles through its virtual Draw, so
// the runtime steps in there (hle_override): with the crosshair off, the aiming ones aren't drawn - the Combat Visor's
// (CReticleCombatAiming: the three dashes and the dot in the middle), the crosshair (CReticleCrosshair) and the Pointer
// scheme's (CReticlePointerCenter). Lock-on, scan, grapple and off-screen markers stay: they show what can be targeted.
#define CROSSHAIRS(X) \
    X(0, "_ZNK20CReticleCombatAiming4DrawERK9CMatrix3fRK13CStateManagerRKN15NGuiReticlesMP111SUpdateDataE") \
    X(1, "_ZNK17CReticleCrosshair4DrawERK9CMatrix3fRK13CStateManagerRKN15NGuiReticlesMP111SUpdateDataE") \
    X(2, "_ZNK21CReticlePointerCenter4DrawERK9CMatrix3fRK13CStateManagerRKN15NGuiReticlesMP111SUpdateDataE")
static GuestFn g_crosshair_draw[3];
#define CROSSHAIR_FN(i, s) \
    static void rt_crosshair_draw##i(Cpu *c) { if (g_settings.crosshair && g_settings.show_hud) g_crosshair_draw[i](c); }
CROSSHAIRS(CROSSHAIR_FN)

void game_hooks_init(void) {  // (each boot, after dispatch_init)
    {
        static bool chooked;
#define CROSSHAIR_HOOK(i, s) { \
            uint64_t a = guest_sym(s); \
            g_crosshair_draw[i] = dispatch_lookup(a); \
            if (g_crosshair_draw[i] && !chooked) hle_override(a, rt_crosshair_draw##i, s); \
        }
        CROSSHAIRS(CROSSHAIR_HOOK)
        chooked = true;
    }
    {
        uint64_t w = guest_sym("_ZN17CProjectileWeapon6UpdateEd");
        static bool whooked;
        g_weapon_update = dispatch_lookup(w);
        if (g_weapon_update && !whooked) hle_override(w, rt_weapon_update, "CProjectileWeapon::Update"), whooked = true;
    }
    uint64_t a = guest_sym("_ZN13CGameIOWinMP110FrameBeginER18CArchitectureQueue");
    static bool hooked;
    g_frame_begin = dispatch_lookup(a);
    if (g_frame_begin && !hooked) hle_override(a, rt_frame_begin, "CGameIOWinMP1::FrameBegin"), hooked = true;
    if (getenv("LARECOMP_LOD_LOG")) {
        uint64_t m = guest_sym("_ZN18CModelSceneNodeMP129PreRenderForContextConcurrentERK6CSceneR22CGraphicsDeviceContextRK19CSceneRenderContextR16CSceneRenderBins");
        static bool mhooked;
        g_model_prerender = dispatch_lookup(m);
        if (g_model_prerender && !mhooked)
            hle_override(m, rt_model_prerender, "CModelSceneNodeMP1::PreRenderForContextConcurrent"), mhooked = true;
    }
    {   // the menus' and HUD's clock at rates other than 60
        uint64_t r = guest_sym("_ZN13CGameIOWinMP117UpdateRenderStateEfR18CArchitectureQueue");
        static bool rhooked;
        g_update_render_state = dispatch_lookup(r);
        if (g_update_render_state && !rhooked)
            hle_override(r, rt_update_render_state, "CGameIOWinMP1::UpdateRenderState"), rhooked = true;
    }
    {   // the camera in a window taller than 16:9 (rt_camera_behavior)
        uint64_t b = guest_sym("_ZN18CMP1CameraBehavior6UpdateER13CStateManagerfRK11CGameCameraR12SCameraState");
        static bool chooked;
        g_camera_behavior = dispatch_lookup(b);
        if (g_camera_behavior && !chooked) hle_override(b, rt_camera_behavior, "CMP1CameraBehavior::Update"), chooked = true;
    }
    {   // the inventory screen's Samus in a wider or taller window (issue #129)
        uint64_t d = guest_sym("_ZNK19CInventoryScreenMP14DrawER22CGuiRenderCommandStateR23CGameRenderCommandStatefff");
        static bool ihooked;
        g_inventory_draw = dispatch_lookup(d);
        if (g_inventory_draw && !ihooked) hle_override(d, rt_inventory_draw, "CInventoryScreenMP1::Draw"), ihooked = true;
    }
    uint64_t t = guest_sym("_ZN21CFirstPersonCameraMP15ThinkEfR13CStateManager");
    static bool thooked;
    g_fp_think = dispatch_lookup(t);
    if (g_fp_think && !thooked) hle_override(t, rt_fp_think, "CFirstPersonCameraMP1::Think"), thooked = true;
    {   // particle systems' first frame at 90 and 120 fps (and LARECOMP_LOG_MUZZLE)
        uint64_t u = guest_sym("_ZN11CElementGen6UpdateEdN4rstl14enum_bit_fieldIN9NParticle11EUpdateFlagEhLS3_8EEE");
        static bool uhooked;
        g_gen_update = dispatch_lookup(u);
        if (g_gen_update && !uhooked) hle_override(u, rt_gen_update, "CElementGen::Update"), uhooked = true;
    }
    {   // effects that follow something, above 60 fps (fx_follow)
        uint64_t p = guest_sym("_ZN12CParticleGen22SetExternalTranslationERK9CVector3f");
        uint64_t q = guest_sym("_ZN12CParticleGen19SetExternalRotationERK11CQuaternion");
        static bool xhooked;
        g_set_ext_pos = dispatch_lookup(p), g_set_ext_rot = dispatch_lookup(q);
        g_force_sys = guest_sym("_ZN11CElementGen29HACK_ForceUpdateSysAndEmitterEN12CParticleGen10ERecursiveE");
        g_force_render = guest_sym("_ZN11CElementGen27HACK_ForceUpdateRenderStateEN12CParticleGen10ERecursiveE");
        g_elementgen_vt = guest_sym("_ZTV11CElementGen") + 0x10;
        if (g_set_ext_pos && g_set_ext_rot && !xhooked)
            hle_override(p, rt_set_ext_pos, "CParticleGen::SetExternalTranslation"),
            hle_override(q, rt_set_ext_rot, "CParticleGen::SetExternalRotation"), xhooked = true;
    }
    if (g_log_muzzle < 0) g_log_muzzle = getenv("LARECOMP_LOG_MUZZLE") && atoi(getenv("LARECOMP_LOG_MUZZLE"));
    if (g_log_muzzle) {
        uint64_t s = guest_sym("_ZN13CEffectModule5StartERK10CEntityGOCR13CStateManagerN13NScriptEffect14EStartBehaviorERKN4rstl13intrusive_ptrI21CParticleExternalDataS9_EEi");
        uint64_t st = guest_sym("_ZN13CEffectModule4StopEN13NScriptEffect13EStopBehaviorE");
        uint64_t f = guest_sym("_ZN13CPowerBeamMP14FireEfbffN15CPlayerStateMP112EChargeStageERK12CTransform4fR13CStateManagerR10CEntityMP115CValueVersionIdIjjtLj16ELj16EEf");
        static bool mhooked;
        g_muzzle_start = dispatch_lookup(s), g_muzzle_stop = dispatch_lookup(st), g_beam_fire = dispatch_lookup(f);
        if (g_muzzle_start && g_muzzle_stop && g_beam_fire && !mhooked) {
            hle_override(s, rt_muzzle_start, "CEffectModule::Start");
            hle_override(st, rt_muzzle_stop, "CEffectModule::Stop");
            hle_override(f, rt_beam_fire, "CPowerBeamMP1::Fire");
            mhooked = true;
        }
    }
    {   // impulse triggers' last push at 90 and 120 fps
        uint64_t x = guest_sym("_ZN17CScriptTriggerMP116InhabitantExitedER9CActorMP1R13CStateManager");
        static bool xhooked;
        g_inhabitant_exited = dispatch_lookup(x);
        if (g_inhabitant_exited && !xhooked)
            hle_override(x, rt_inhabitant_exited, "CScriptTriggerMP1::InhabitantExited"), xhooked = true;
    }
    if (getenv("LARECOMP_HIT_DT")) {
        uint64_t p = guest_sym("_ZN27CScriptDamageableTriggerMP15ThinkEfR13CStateManager");
        static bool dhooked;
        g_dt_think = dispatch_lookup(p);
        if (g_dt_think && !dhooked) hle_override(p, rt_dt_think, "CScriptDamageableTriggerMP1::Think"), dhooked = true;
    }
    if (getenv("LARECOMP_KILL_GHOSTS")) {
        uint64_t p = guest_sym("_ZN14CChozoGhostMP15ThinkEfR13CStateManager");
        static bool phooked;
        g_ghost_think = dispatch_lookup(p);
        if (g_ghost_think && !phooked) hle_override(p, rt_ghost_think, "CChozoGhostMP1::Think"), phooked = true;
    }
    if (getenv("LARECOMP_LOG_TRIGGERS") || getenv("LARECOMP_ACTIVATE_TRIGGERS") || getenv("LARECOMP_TRACE_PLAYER")) {
        uint64_t t = guest_sym("_ZN17CScriptTriggerMP15ThinkEfR13CStateManager");
        uint64_t b = guest_sym("_ZN21CScriptBallTriggerMP15ThinkEfR13CStateManager");
        static bool thooked2;
        g_trigger_think = dispatch_lookup(t), g_ball_trigger_think = dispatch_lookup(b);
        if (g_trigger_think && g_ball_trigger_think && !thooked2) {
            hle_override(t, rt_trigger_think, "CScriptTriggerMP1::Think");
            hle_override(b, rt_ball_trigger_think, "CScriptBallTriggerMP1::Think");
            thooked2 = true;
        }
    }
    if (getenv("LARECOMP_BALLCAM_LOG")) {
        uint64_t b = guest_sym("_ZN14CBallCameraMP15ThinkEfR13CStateManager");
        static bool bhooked;
        g_ballcam_think = dispatch_lookup(b);
        if (g_ballcam_think && !bhooked) hle_override(b, rt_ballcam_think, "CBallCameraMP1::Think"), bhooked = true;
    }
    if (getenv("LARECOMP_LOG_FLUID")) {
        uint64_t f = guest_sym("_ZN10CPlayerMP112FluidFXThinkEN9CActorMP111EFluidStateER15CScriptWaterMP1R13CStateManager");
        static bool fhooked;
        g_fluid_fx = dispatch_lookup(f);
        if (g_fluid_fx && !fhooked) hle_override(f, rt_fluid_fx, "CPlayerMP1::FluidFXThink"), fhooked = true;
        uint64_t t = guest_sym("_ZN15CScriptWaterMP15ThinkEfR13CStateManager");
        static bool whooked;
        g_water_think = dispatch_lookup(t);
        if (g_water_think && !whooked) hle_override(t, rt_water_think, "CScriptWaterMP1::Think"), whooked = true;
        uint64_t st = guest_sym("_ZN15CScriptSteamMP15ThinkEfR13CStateManager");
        static bool shooked;
        g_steam_think = dispatch_lookup(st);
        if (g_steam_think && !shooked) hle_override(st, rt_steam_think, "CScriptSteamMP1::Think"), shooked = true;
    }
    extern void cheats_hooks_init(void);  // runtime/hle/cheats.c
    cheats_hooks_init();
    extern void achievements_hooks_init(void);  // runtime/hle/achievements.c: the boss fights' challenges
    achievements_hooks_init();
    extern void motion_hooks_init(void);  // runtime/hle/motion.c (the Wii Remote's pointer)
    motion_hooks_init();
    extern void menumouse_hooks_init(void);  // runtime/hle/menumouse.c (the mouse in the game's menus)
    menumouse_hooks_init();
}

// The screen now and the one before (0 0: no game)
void game_gui_screen(int *now, int *before) {
    extern uint64_t vk_frame_counter(void);
    *now = *before = 0;
    if (!g_gui_mgr || vk_frame_counter() > g_gui_seen + 2) return;
    *now = (int)LD32(g_gui_mgr + 0x2e4), *before = (int)LD32(g_gui_mgr + 0x2e0);
}

// The game's paused message is up, or going back to play from it: an item's "acquired" text or a paused hint
// (CScriptHUDMemoMP1 -> CStateManagerGameLogicMP1::EnterMessageScreen -> CInGameGuiManagerMP1::ShowPauseGameHudMessage,
// screen 6). The game isn't in play then, but its text tells how to play - "Press [Y] to activate Morph Ball mode" -
// so its button icons are play's, not the menus' (runtime/hle/glyphs.c, input.c; issue #52)
bool game_message_screen(void) {
    int now, before;
    game_gui_screen(&now, &before);
    return now == 6 || (now == 1 && before == 6);
}

// The map screen is up (screen 2: CInGameGuiManagerMP1's MapScreen; runtime/hle/input.c's Swap map sticks, issue #91)
bool game_map_screen(void) {
    int now, before;
    game_gui_screen(&now, &before);
    return now == 2;
}

// The first-person camera when it's the current camera (not a cutscene's, the morph ball's...), else 0. Only in play
// (at boot the state manager has no cameras yet, and looking one up crashed), found as the game does: the camera
// manager, its current camera's id (the top of its two override stacks, else its own),
// CCameraManagerMP1::GetCurrentCamera. The camera manager hangs off the state manager's game logic (+0x4e0150) - when
// that is MP1's: between worlds it can be CStateManagerGameLogicDefault, whose +0x30 isn't a pointer (a crash as
// gameplay began after a skipped cutscene). Every register is put back.
static uint64_t first_person_camera(Cpu *c, uint64_t sm) {
    if (!game_in_play()) return 0;
    uint64_t logic = GUEST_PTR_OK(sm) ? LD64(sm + 0x4e0150) : 0;
    if (!GUEST_PTR_OK(logic) || LD64(logic) != guest_sym("_ZTV25CStateManagerGameLogicMP1") + 0x10) return 0;
    uint64_t mgr = LD64(logic + 0x30);
    if (!GUEST_PTR_OK(mgr)) return 0;
    uint32_t n2 = LD32(mgr + 0x18), n1 = LD32(mgr + 0x8);
    uint64_t stack = n2 ? LD64(mgr + 0x20) : n1 ? LD64(mgr + 0x10) : 0;
    if (n2 > 64 || n1 > 64 || ((n2 || n1) && !GUEST_PTR_OK(stack & ~7ull))) return 0;
    uint32_t id = n2 ? LD32(stack + 4ull * (n2 - 1)) : n1 ? LD32(stack + 4ull * (n1 - 1)) : LD32(mgr);
    if (id == 0xffffffffu) return 0;
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[0] = mgr;
    c->x[1] = sm;
    guest_call(c, guest_sym("_ZNK17CCameraManagerMP116GetCurrentCameraERK13CStateManager"));
    uint64_t cam = c->x[0];
    *c = *saved;
    free(saved);
    return GUEST_PTR_OK(cam) && LD64(cam) == guest_sym("_ZTV21CFirstPersonCameraMP1") + 0x10 ? cam : 0;
}

// The arm cannon's field of view (Gameplay tab, g_settings.weapon_fov; issue #7). The game draws the gun with the
// view's projection, so a wider view shrinks it towards the middle of the screen. Another field of view is the same
// picture scaled about the middle (the projection's x and y by tan(view/2) / tan(weapon/2), depth as it was), so the
// renderer scales the viewport of each draw the gun's group makes (runtime/nvn/vulkan/exec.c: the depth range they all
// get, CPlayerGunMP1::Render setting model flag 0x100 for its models and its effects alike - muzzle flash, charge,
// beam). 1 once the first-person camera hasn't been the current one for a few frames (no gun drawn): the scale is
// stamped with the frame it was worked out in (fov_frame runs twice a frame, once without a first-person camera to
// find). (LARECOMP_WEAPON_FOV: test override)
static _Atomic float g_gun_view_scale = 1;
static _Atomic uint64_t g_gun_scale_frame;
float rt_gun_view_scale(void) {
    extern uint64_t vk_frame_counter(void);
    return g_gun_scale_frame && vk_frame_counter() <= g_gun_scale_frame + 3 ? g_gun_view_scale : 1;
}
static int rt_weapon_fov(void) {
    static int env = -2;
    if (env == -2) env = getenv("LARECOMP_WEAPON_FOV") ? atoi(getenv("LARECOMP_WEAPON_FOV")) : -1;
    int f = env > 0 ? env : g_settings.weapon_fov;
    return f < FOV_MIN ? FOV_MIN : f > FOV_MAX ? FOV_MAX : f;
}

static void fov_frame(Cpu *c) {
    static int ok = -1;
    float *def = (float *)(uintptr_t)FP_FOV_DEFAULT;
    if (ok < 0 && !(ok = *def == 55.0f)) LOG("[fov] the default FOV isn't 55 (%g): another game build? FOV left alone\n", *def);
    if (!ok) return;
    float want = (float)rt_fov();
    static float applied = 55.0f;
    *def = want;
    uint64_t cam = first_person_camera(c, c->x[0]);
    if (!cam) return;
    {
        const float rad = 3.14159265f / 360;  // (half the angle, in radians)
        float view = *(float *)(uintptr_t)(cam + 0x25c), gun = (float)rt_weapon_fov();
        float s = view > 1 && view < 179 ? tanf(view * rad) / tanf(gun * rad) : 1;
        if (fabsf(s - 1) < 1e-4f) s = 1;
        static float logged = 1;
        if (fabsf(s - logged) > 0.01f) LOG("[fov] weapon drawn at %g degrees, the view at %g: scale %.3f\n", gun, view, s), logged = s;
        extern uint64_t vk_frame_counter(void);
        g_gun_view_scale = s;
        g_gun_scale_frame = vk_frame_counter();
    }
    float *now = (float *)(uintptr_t)(cam + 0x25c), *from = (float *)(uintptr_t)(cam + 0x280);
    float *target = (float *)(uintptr_t)(cam + 0x284), *left = (float *)(uintptr_t)(cam + 0x278);
    if (*left <= 0 && *target != want && (*target == 55.0f || *target == applied)) {
        LOG("[fov] first-person camera %llx: %g -> %g\n", (unsigned long long)cam, *target, want);
        *now = *from = *target = want;
        *(uint8_t *)(uintptr_t)(cam + 0x270) |= 1;
    }
    applied = want;
}

static void wide_frame(Cpu *c);

// (debug) LARECOMP_MESSAGE_AT=<frame>[:<string table id, hex>]: from that frame on, the next gameplay frame opens the
// game's paused message screen (an item's "acquired" text: in-game GUI screen 6) as a HUD memo of that kind does -
// CStateManagerGameLogicMP1::EnterMessageScreen(id, 3 s, true, CObjectId::Invalid()); by default the aiming cursor's
// message (CAimingCursorMP1::Update's id). For testing what's drawn there (runtime/hle/glyphs.c) without playing to it.
// (Its text shows only if the id's string table is loaded - an item's message is the room's: "[9E6F9F49]", the Morph
// Ball's, stays blank elsewhere; the frame and its button prompt show either way.)
static void debug_message_screen(Cpu *c) {
    static long at = -2;
    static uint32_t id = 0x5a9d0217;
    if (at == -2) {
        const char *e = getenv("LARECOMP_MESSAGE_AT");
        at = e ? atol(e) : -1;
        if (e && strchr(e, ':')) id = (uint32_t)strtoul(strchr(e, ':') + 1, NULL, 16);
    }
    extern uint64_t vk_frame_counter(void);
    if (at < 0 || (long)vk_frame_counter() < at || !game_in_play()) return;
    at = -1;
    uint64_t logic = LD64(c->x[0] + 0x4e0150);
    if (!GUEST_PTR_OK(logic) || LD64(logic) != guest_sym("_ZTV25CStateManagerGameLogicMP1") + 0x10) return;
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    guest_call(c, guest_sym("_ZN9CObjectId7InvalidEv"));
    uint64_t invalid = c->x[0];
    float t = 3;
    uint32_t bits;
    memcpy(&bits, &t, 4);
    c->x[0] = logic, c->x[1] = id, c->x[2] = 1, c->x[3] = invalid, c->v[0] = bits;
    guest_call(c, guest_sym("_ZN25CStateManagerGameLogicMP118EnterMessageScreenEjfbRK9CObjectId"));
    LOG("[gui] LARECOMP_MESSAGE_AT: message screen %08x requested\n", id);
    *c = *saved;
    free(saved);
}

// (test) LARECOMP_TEST_STALL=<frame>:<ms>[,...]: the game thread stops that long at that frame - what a stall does to
// the sound (a player's report, 2026-11-13: the sound cut out and came back with a pop as the game stopped for half a
// second each time Samus was frozen)
static void debug_stall(void) {
    static struct { long at, ms; } st[8];
    static int n = -1, cur;
    if (n < 0) {
        n = 0;
        for (const char *e = getenv("LARECOMP_TEST_STALL"); e && *e && n < 8;) {
            if (sscanf(e, "%ld:%ld", &st[n].at, &st[n].ms) == 2) n++;
            e = strchr(e, ',');
            e = e ? e + 1 : NULL;
        }
    }
    extern uint64_t vk_frame_counter(void);
    if (cur >= n || (long)vk_frame_counter() < st[cur].at) return;
    LOG("[test] LARECOMP_TEST_STALL: the game thread stops for %ld ms at frame %llu\n", st[cur].ms,
        (unsigned long long)vk_frame_counter());
    plat_sleep_until_ns(plat_now_ns() + (uint64_t)st[cur].ms * 1000000ull);
    cur++;
}

// ---- The GameCube layout (Controls tab; runtime/hle/bindings.c, input.c): the game's own Classic control scheme while
// it's on - the GameCube's controls, which its bindings put on a GameCube controller's buttons - and the scheme from
// before when it's off. The scheme is the game's option (CGameOptionsMP1, the game state's +0x40, kept in the save file:
// +0x11c, runtime/hle/playlog.c), set as its options screen does (SetCurrentControllerScheme). Once each time the
// layout turns on: a scheme picked in the game's options after that stays. The one it replaced is kept in
// primerecomp.ini (gamecube_prev_scheme), and goes back when the layout turns off - unless the scheme isn't Classic by
// then. EControlScheme: 0 Dual Stick, 3 Classic (LARECOMP_GC_SCHEME: another, for tests).
static int gc_classic(void) {
    static int v = -2;
    if (v == -2) v = getenv("LARECOMP_GC_SCHEME") ? atoi(getenv("LARECOMP_GC_SCHEME")) : 3;
    return v;
}
static void gamecube_frame(Cpu *c) {
    extern bool bind_gamecube_active(void);  // runtime/hle/bindings.c
    static int was = -1;  // (the layout, as last seen here)
    bool on = bind_gamecube_active();
    uint64_t gs = LD64(guest_sym("gpGameState"));
    if (!GUEST_PTR_OK(gs) || (int)on == was) return;
    int32_t cur = (int32_t)LD32(gs + 0x40 + 0x11c), want = -1;
    if (cur < 0 || cur > 15) return;  // (not the options yet)
    was = on;
    int classic = gc_classic();
    if (on && cur != classic) {
        g_settings.gc_prev_scheme = cur;
        want = classic;
    } else if (!on && g_settings.gc_prev_scheme >= 0) {
        if (cur == classic) want = g_settings.gc_prev_scheme;
        g_settings.gc_prev_scheme = -1;
        if (want < 0) settings_save();  // (the player changed it meanwhile: nothing to put back)
    }
    if (want < 0) return;
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[0] = gs + 0x40;
    c->x[1] = (uint64_t)want;
    guest_call(c, guest_sym("_ZN15CGameOptionsMP126SetCurrentControllerSchemeENS_14EControlSchemeE"));
    *c = *saved;
    free(saved);
    LOG("[gamecube] the game's control scheme %d -> %d (%s)\n", cur, (int)LD32(gs + 0x40 + 0x11c),
        on ? "Classic, for the GameCube layout" : "back from Classic: the GameCube layout is off");
    settings_save();
}

void rt_debug_autosave(Cpu *c) {
    debug_stall();
    gamecube_frame(c);
    debug_teleport(c);
    debug_message_screen(c);
    fov_frame(c);
    wide_frame(c);
    extern void cheats_frame(Cpu *c);  // runtime/hle/cheats.c
    cheats_frame(c);
    extern void save_here_frame(Cpu *c);  // runtime/hle/saveanywhere.c (F1 -> Quit -> Save here, F5)
    save_here_frame(c);
    // Every cutscene skippable, as on a second playthrough (CGameState::mCinematicForceSkippableOverride, which
    // IsCinematicSkippable checks first): the Gameplay tab's "Skip any cutscene", or (debug) LARECOMP_SKIP_CINEMATICS=1,
    // which also skips them (rt_skip_cinematics) - the intro replay reaches the landing site at frame ~5000 instead of
    // ~12000. Written each frame while on; turning it off puts the game's 0 back once.
    {
        static int was;
        int on = skip_cinematics_env() || g_settings.skippable_cutscenes;
        if (on || was) *(uint8_t *)(uintptr_t)guest_sym("_ZN10CGameState32mCinematicForceSkippableOverrideE") = (uint8_t)on;
        was = on;
    }
    static long at = -2;
    if (at == -2) at = getenv("LARECOMP_AUTOSAVE_AT") ? atol(getenv("LARECOMP_AUTOSAVE_AT")) : -1;
    extern uint64_t vk_frame_counter(void);
    if (at < 0 || (long)vk_frame_counter() < at) return;
    at = -1;
    LOG("[save] debug autosave (state manager %llx)\n", (unsigned long long)c->x[0]);
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    // LARECOMP_SAVE_AREA=<area id, 32 hex digits> or "current": the save's desired area, where loading it starts (the
    // world state's +0x40, CWorldStateMP1::SetDesiredAreaAssetId; +0x10 is the current area) - by default the
    // frigate's landing site
    const char *area = getenv("LARECOMP_SAVE_AREA");
    extern uint64_t g_world_state;
    if (area && g_world_state) {
        uint8_t *ws = (uint8_t *)(uintptr_t)g_world_state;
        if (!strcmp(area, "current")) memcpy(ws + 0x40, ws + 0x10, 16);
        else if (strlen(area) == 32)
            for (int i = 0; i < 16; i++) { unsigned v = 0; sscanf(area + 2 * i, "%2x", &v); ws[0x40 + i] = (uint8_t)v; }
        char h[33];
        for (int i = 0; i < 16; i++) snprintf(h + 2 * i, 3, "%02x", ws[0x40 + i]);
        LOG("[save] desired area %s (world state %llx)\n", h, (unsigned long long)g_world_state);
    }
    guest_call(c, guest_sym("_ZN13CStateManager13StartAutoSaveEv"));
    *c = *saved;
    free(saved);
}

uint64_t g_world_state;  // (the running world's CWorldStateMP1)
// (each gameplay frame: the world state in x0, the current area's id in x1 / x2 - the play log's room,
// runtime/hle/playlog.c)
void rt_world_state(Cpu *c) {
    g_world_state = c->x[0];
    extern void playlog_area(uint64_t lo, uint64_t hi);
    playlog_area(c->x[1], c->x[2]);
}

// ---- (debug) areas
// An area (a room) is a 16-byte CObjectId (GUID); each one the game loads is logged ("[area] load ..."). Called from
// CGameAreaManager::BeginAreaLoad (tools/patches.py), the ID at [x1], the load type in w2.
static uint64_t g_area_mgr;  // (the CGameAreaManager of the latest load: the running game's)

void rt_area_load(Cpu *c) {
    g_area_mgr = c->x[0];
    const uint8_t *id = (const uint8_t *)(uintptr_t)c->x[1];
    char h[33];
    for (int i = 0; i < 16; i++) snprintf(h + 2 * i, 3, "%02x", id[i]);
    extern uint64_t vk_frame_counter(void);
    LOG("[area] load %s type %u (frame %llu)\n", h, (unsigned)c->x[2], (unsigned long long)vk_frame_counter());
}

// ---- (debug) the player: position notes, position log, teleport
// CPlayerMP1::UpdateCameraBob (each gameplay frame, the player in x0 and the state manager in x1; tools/patches.py)
// keeps both for these:
// F8: the player's position and facing, appended to positions.txt (and the log) as a LARECOMP_TELEPORT value - the
// user walks somewhere, presses F8, and a test run starts there.
// LARECOMP_POS_LOG=<n>: the player's position every n frames ("[pos] frame F x y z").
// LARECOMP_TELEPORT=<frame>:<x>,<y>,<z>[,<9 rotation values, by rows> | @<yaw degrees>]: from that frame on (0: the
// first gameplay frame), the next gameplay frame teleports the player there (CPlayerMP1::Teleport; without a
// rotation, facing kept). Several, separated by ';', run in turn (viewpoints in one run: walk into a room through its
// door - it is then lit as in play - and look around it). Rooms away from the landing site need LARECOMP_LOAD_AREAS
// (below) and a later frame.
// With LARECOMP_SKIP_CINEMATICS, a new game's first gameplay frame is ~5600.
static uint64_t g_player, g_player_mgr;
uint64_t game_player(void) { return g_player; }  // (the latest CPlayerMP1: runtime/hle/cheats.c's debug hits)

// The actor's world transform: 3x4 rows, the translation in column 3 (CActorMP1::SetTranslation's layout)
static float *player_transform(uint64_t player) {
    uint64_t e = LD64(player + 8), t = e ? LD64(e + 0x20) : 0, m = t ? LD64(t + 0x40) : 0;
    return m ? (float *)(uintptr_t)m : NULL;
}

static void mouse_look(Cpu *c, float dt);
static void flick_frame(Cpu *c, uint64_t player, uint64_t sm, float dt);
static bool can_aim_directly(Cpu *c, uint64_t player, uint64_t sm);
static void legacy_frame(Cpu *c, uint64_t player, uint64_t sm);
static bool g_aimed_before_camera;  // (this frame's mouse and flick stick went in before the camera's update)

void rt_player_frame(Cpu *c) {
    g_player = c->x[0];
    g_player_mgr = c->x[1];
    static long every = -2;
    if (every == -2) every = getenv("LARECOMP_POS_LOG") ? atol(getenv("LARECOMP_POS_LOG")) : 0;
    extern uint64_t vk_frame_counter(void);
    uint64_t frame = vk_frame_counter();
    g_player_seen = frame;
    static uint64_t logged = ~0ull;
    float *m = player_transform(g_player);
    if (m) {  // (the play log: runtime/hle/playlog.c)
        extern void playlog_frame(const float pos[3], uint64_t sm);
        playlog_frame((const float[3]){m[3], m[7], m[11]}, g_player_mgr);
        // (debug) LARECOMP_ACH_SCANCHECK=<n>: every n frames, the scans done / counted as the game works them out
        // (CPlayerStateMP1::CalculateScanPair), to hold runtime/hle/achievements.c's own count against
        static long scan_check = -2;
        if (scan_check == -2) scan_check = ENV("LARECOMP_ACH_SCANCHECK") ? atol(ENV("LARECOMP_ACH_SCANCHECK")) : 0;
        uint64_t gs = LD64(guest_sym("gpGameState")), ps = gs ? LD64(gs + 0x20) : 0;
        if (scan_check > 0 && frame % scan_check == 0 && ps) {
            Cpu *saved = malloc(sizeof *saved);
            *saved = *c;
            c->x[0] = ps;
            guest_call(c, guest_sym("_ZNK15CPlayerStateMP117CalculateScanPairEv"));
            LOG("[achievements] the game's scan count: %u of %u\n", (unsigned)c->x[0], (unsigned)(c->x[0] >> 32));
            *c = *saved;
            free(saved);
        }
    }
    if (every > 0 && m && frame % every == 0 && frame != logged) {
        logged = frame;
        LOG("[pos] frame %llu %.2f %.2f %.2f facing %.1f\n", (unsigned long long)frame, m[3], m[7], m[11],
            atan2f(m[2], m[0]) * 57.29578f);
    }
    extern volatile int g_pos_save_request;
    if (g_pos_save_request && m) {
        g_pos_save_request = 0;
        char line[512];
        snprintf(line, sizeof line, "LARECOMP_TELEPORT=0:%.3f,%.3f,%.3f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f",
                 m[3], m[7], m[11], m[0], m[1], m[2], m[4], m[5], m[6], m[8], m[9], m[10]);
        FILE *f = fopen("positions.txt", "a");
        if (f) { fprintf(f, "%s   (frame %llu)\n", line, (unsigned long long)frame); fclose(f); }
        LOG("[pos] F8: %s (positions.txt%s)\n", line, f ? "" : ": not writable");
    }
    // (when they went in before the camera's update: what came since waits for the next one, which shows it as soon
    // as turning here would)
    if (!g_aimed_before_camera) {
        uint32_t dbits = (uint32_t)c->v[0];  // (UpdateCameraBob's frame time)
        float dt;
        memcpy(&dt, &dbits, 4);
        mouse_look(c, dt);
        flick_frame(c, c->x[0], c->x[1], dt);
    }
    g_aimed_before_camera = false;
    legacy_frame(c, c->x[0], c->x[1]);
}

// The first-person camera's update (CFirstPersonCameraMP1::Think, virtual): the mouse's turn and tilt and the flick
// stick's turn go in just before it, so the camera takes them up the same frame (issue #5). From the player's camera
// bob - DoPostCameraStuff, after the cameras' updates - the camera only followed a frame later, a frame behind a stick's
// turn, which the player's own update applies before the cameras. Its player found as Think finds it: the object with
// the camera's watched id (+0x1e8), cast to CPlayerMP1. Elsewhere (the morph ball, lock-on) rt_player_frame as before.
static void rt_fp_think(Cpu *c) {
    static int after = -1;  // (debug) LARECOMP_MOUSE_AFTER_CAMERA=1: after the cameras, as before
    if (after < 0) after = getenv("LARECOMP_MOUSE_AFTER_CAMERA") != NULL;
    uint64_t cam = c->x[0], sm = c->x[1];
    uint64_t logic = GUEST_PTR_OK(sm) ? LD64(sm + 0x4e0150) : 0;
    if ((g_settings.mouse_aim || g_settings.flick_stick) && !after && GUEST_PTR_OK(logic) &&
        LD64(logic) == guest_sym("_ZTV25CStateManagerGameLogicMP1") + 0x10) {
        uint32_t dbits = (uint32_t)c->v[0];  // (Think's frame time)
        float dt;
        memcpy(&dt, &dbits, 4);
        Cpu *saved = malloc(sizeof *saved);
        *saved = *c;
        c->x[0] = logic;
        c->x[1] = LD32(cam + 0x1e8);
        guest_call(c, guest_sym("_ZN25CStateManagerGameLogicMP110ObjectByIdE15CValueVersionIdIjjtLj16ELj16EE"));
        guest_call(c, guest_sym("_Z10TCastToPtrI10CPlayerMP1EPT_P10CEntityMP1"));
        uint64_t player = c->x[0];
        if (GUEST_PTR_OK(player) && can_aim_directly(c, player, sm)) {
            c->x[0] = player;
            c->x[1] = sm;
            mouse_look(c, dt);
            flick_frame(c, player, sm, dt);
            g_aimed_before_camera = true;
        }
        *c = *saved;
        free(saved);
    }
    g_fp_think(c);
}

// Samus can be turned and her view tilted directly (mouse aim, flick stick): on foot (+0x4d4, the morph ball state, 0 =
// unmorphed: CPlayerMP1::GetMorphBallTransitionState), not locked on (+0x4e0, the orbit state: CPlayerMP1::SetOrbitState),
// while the game takes turn input at all (+0x1610 bit 0 clear: CPlayerMP1::TurnInput) and with the first-person camera
// current (not in cutscenes).
static bool can_aim_directly(Cpu *c, uint64_t player, uint64_t sm) {
    return LD32(player + 0x4d4) == 0 && LD32(player + 0x4e0) == 0 && !(*(uint8_t *)(uintptr_t)(player + 0x1610) & 1) &&
           first_person_camera(c, sm);
}

// Stereoscopic 3D (runtime/nvn/vulkan/exec.c stereo_block): how far away what Samus is aiming at is, for the reticles'
// depth - drawn at the screen's they'd be seen double over it. The target locked on to or being scanned (+0x4ec), or the
// one they're on before that (+0x518), else 10 m; a change takes a few frames. Each frame, from cheats.c cheats_frame.
static _Atomic uint32_t stereo_aim_bits;
float stereo_aim_distance(void) {
    uint32_t b = stereo_aim_bits;
    float d;
    memcpy(&d, &b, 4);
    return d > 0 ? d : 10;
}
static bool stereo_target(Cpu *c, uint64_t logic, uint32_t id, float out[3]) {  // (where it is: CActorMP1::GetOrbitPosition)
    if (!id || id == 0xFFFFFFFFu) return false;
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[0] = logic, c->x[1] = id;
    guest_call(c, guest_sym("_ZN25CStateManagerGameLogicMP110ObjectByIdE15CValueVersionIdIjjtLj16ELj16EE"));
    uint64_t o = c->x[0];
    *c = *saved;
    free(saved);
    const float *t = GUEST_PTR_OK(o) ? player_transform(o) : NULL;
    if (!t) return false;
    out[0] = t[3], out[1] = t[7], out[2] = t[11];
    return true;
}
void stereo_aim_frame(Cpu *c, uint64_t logic, uint64_t player) {
    static float inv = 0.1f;
    float want = 0.1f, t[3];
    const float *m = player_transform(player);
    if (m && (stereo_target(c, logic, LD32(player + 0x4ec), t) || stereo_target(c, logic, LD32(player + 0x518), t))) {
        float x = t[0] - m[3], y = t[1] - (m[7] + 2.4f), z = t[2] - m[11], d = sqrtf(x * x + y * y + z * z);  // (from her eyes)
        if (d > 0.5f && d < 200) want = 1 / d;
    }
    inv += (want - inv) * 0.2f;
    float d = 1 / inv;
    uint32_t b;
    memcpy(&b, &d, 4);
    stereo_aim_bits = b;
}

// Samus turned `right` radians to her right about the world's up axis (y) through CActorMP1::SetTransform, which also
// tells whoever follows her. Every register is put back.
static void turn_player(Cpu *c, uint64_t player, float right) {
    float *m = player_transform(player);
    if (!right || !m) return;
    float co = cosf(-right), s = sinf(-right);
    static float *xf;
    if (!xf) xf = hle_alloc(64);
    memcpy(xf, m, 48);
    for (int k = 0; k < 3; k++) {  // turned about the world's y: rows 0 and 2 of the rotation
        float r0 = m[k], r2 = m[8 + k];
        xf[k] = co * r0 + s * r2;
        xf[8 + k] = -s * r0 + co * r2;
    }
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[0] = player;
    c->x[1] = (uint64_t)(uintptr_t)xf;
    guest_call(c, guest_sym("_ZN9CActorMP112SetTransformERK12CTransform4f"));
    *c = *saved;
    free(saved);
}

// ---- Legacy sticks (Controls tab "Legacy sticks"; issue #68), as many shooters' Legacy layout: the left stick walks
// and turns, the right one looks up and down and strafes - the controller's sticks' left-right trade places
// (runtime/hle/input.c fill_state). Only where the right stick turns Samus: on foot, not locked on, with the
// first-person camera (can_aim_directly), and in the game's Dual Stick controls (EControlScheme 0, the game state's
// +0x40 +0x11c). Not the others: in 1 and 2 the game's right stick didn't turn her in test runs (the left stick would
// do nothing), and Classic (3) turns with the left stick already. In the Morph Ball the left stick rolls her and
// locked on it circles the target, as before. Not with Flick stick, which has the right stick. Set for
// the controller's next read, from CPlayerMP1::UpdateCameraBob (rt_player_frame).
static void legacy_frame(Cpu *c, uint64_t player, uint64_t sm) {
    extern void input_legacy_sticks(bool on);
    bool on = false;
    if (g_settings.legacy_sticks && !g_settings.flick_stick && GUEST_PTR_OK(player)) {
        static uint64_t gsp;
        if (!gsp) gsp = guest_sym("gpGameState");
        uint64_t gs = gsp ? LD64(gsp) : 0;
        on = GUEST_PTR_OK(gs) && LD32(gs + 0x40 + 0x11c) == 0 && can_aim_directly(c, player, sm);
    }
    static int was = -1;
    if (on != was && getenv("LARECOMP_LOG_STICKS")) LOG("[input] legacy sticks %s\n", on ? "on" : "off");
    was = on;
    input_legacy_sticks(on);
}

// ---- Flick stick (Controls tab "Flick stick"; issue #10), as JoyShockMapper's: pushed out past FLICK_ON of full tilt,
// the controller's right stick turns Samus to face where it points - up: ahead, right: 90 degrees right, down: behind -
// over FLICK_TIME; while it stays out, turning it round turns her as much (1:1); let back in (under FLICK_OFF), nothing.
// The game doesn't get that stick meanwhile (input_flick_take): looking up and down is the gyro's (the game's motion
// aiming) or the mouse's. Only where she can be turned directly (can_aim_directly); elsewhere - the morph ball, lock-on
// - the stick is the game's as before. Just before the first-person camera's update (rt_fp_think), else from
// CPlayerMP1::UpdateCameraBob (rt_player_frame); dt: their frame time.
#define FLICK_ON 0.9f
#define FLICK_OFF 0.8f
#define FLICK_TIME 0.1f
static void flick_frame(Cpu *c, uint64_t player, uint64_t sm, float dt) {
    extern void input_flick_take(bool on);
    extern bool input_flick_stick(float *x, float *y);
    static struct { bool held; float last, left, rate; } f;
    float x, y;
    if (!g_settings.flick_stick || !player || !input_flick_stick(&x, &y) || !can_aim_directly(c, player, sm)) {
        input_flick_take(false);
        f.held = false, f.left = 0;
        return;
    }
    input_flick_take(true);
    if (!(dt > 0 && dt < 0.5f)) dt = 1 / 60.0f;
    float m = sqrtf(x * x + y * y), turn = 0;
    if (!f.held && m >= FLICK_ON) {
        float a = atan2f(x, y);  // (0: up, positive: to the right)
        f.held = true, f.last = a, f.left = a, f.rate = fabsf(a) / FLICK_TIME;
        static int n;
        if (n++ < 20) LOG("[flick] %.1f degrees\n", a * 180 / (float)M_PI);
    } else if (f.held && m < FLICK_OFF) {
        f.held = false;
    } else if (f.held) {
        float a = atan2f(x, y), d = a - f.last;
        if (d > (float)M_PI) d -= 2 * (float)M_PI;
        else if (d < -(float)M_PI) d += 2 * (float)M_PI;
        f.last = a;
        turn += d;
    }
    if (f.left != 0) {
        float step = fminf(f.rate * dt, fabsf(f.left)), s = copysignf(step, f.left);
        turn += s;
        f.left -= s;
        if (fabsf(f.left) < 1e-6f) f.left = 0;
    }
    turn_player(c, player, turn);
}

// ---- Mouse aim (Controls tab "Mouse aim"; runtime/hle/input.c sums the mouse's motion while it's captured)
// As in a PC shooter the mouse turns Samus and tilts the view itself, instead of steering the right stick (whose
// turning eases in and tops out: a flick would lag behind the hand). Yaw turns the player's transform about the
// world's up axis (y) through CActorMP1::SetTransform, which also tells whoever follows it; pitch is the first-person
// look angle, the player's current (+0x5cc) and desired (+0x5d0) pitch in radians (up positive), both set
// (CPlayerMP1::UpdateFreeLook eases the first toward the second) along with the filter the game smooths the desired
// pitch through ([+0x1628], a CFIRFilter or CIIRFilter: NSharedPlayerControls::UpdateFreeLookDesiredUp; without its
// ResetTo the filter averaged a mouse move down to a fourteenth). Only on foot (+0x4d4, the morph ball state, 0 = unmorphed:
// CPlayerMP1::GetMorphBallTransitionState), not locked on (+0x4e0, the orbit state: CPlayerMP1::SetOrbitState), while
// the game takes turn input at all (+0x1610 bit 0 clear: CPlayerMP1::TurnInput) and with the first-person camera
// current (not in cutscenes). Otherwise - the morph ball's camera, lock-on - the motion steers the right stick.
// Called just before the first-person camera's update (rt_fp_think) when it can turn and tilt directly, else from
// CPlayerMP1::UpdateCameraBob (rt_player_frame): the player in x0, the state manager in x1.
// LARECOMP_LOOK_LOG=<n>: the look state every n frames.
#define MOUSE_DEG_PER_COUNT 0.044f  // (at sensitivity 1)
#define PITCH_LIMIT 1.2217f         // 70 degrees up or down: the game's own free-look range (the stick stops there)

// ---- Mouse flick: Spring Ball jump (Controls tab, Mouse: "Flick up: Spring Ball jump"; issue #89), as the game's
// motion controls played on an emulator with the mouse standing in for the motion sensor (the game's Spring Ball is
// a flick of the controller there - its "Spring Ball Sensitivity" option - "or, in Morph Ball mode, press <game
// command 0x32>"): in the Morph Ball (+0x4d4, the morph ball state, 1 = morphed:
// CPlayerMP1::GetMorphBallTransitionState) the mouse pushed up quickly - FLICK_UP_COUNTS at sensitivity 1 (fewer as
// it's raised: a high-DPI mouse is played at a low one), within FLICK_UP_NS of the push's start - presses that
// command's button for a moment: the control scheme's (the game state's +0x40 +0x11c; k_spring_button, found by
// pressing each in the Morph Ball in test runs - B jumps on foot only, A lays a bomb; Dual Stick's is X, and in 1 and
// 3, Pointer and Classic, none of A B X L R ZL ZR, the stick clicks or the d-pad jumped: the controller's flick only,
// as the GameCube had no Spring Ball). Once a push: the next one counts
// after the mouse stopped going up (FLICK_GAP_NS without upward motion) or came down. A slow push up only moves the
// camera stick, as before. dy: this frame's motion, mouse counts, down positive (not inverted).
static const int k_spring_button[4] = {2, -1, -1, -1};  // (nn::hid button bits, by EControlScheme: X = 2; -1 none)
#define FLICK_UP_COUNTS 150.0f
#define FLICK_UP_NS 120000000ull
#define FLICK_GAP_NS 40000000ull
static void mouse_flick(uint64_t player, float dy) {
    extern void input_press_button(int btn);
    static float up;               // counts pushed up in this push
    static uint64_t start, last;   // when it began, when it last went up
    static bool fired;
    uint64_t now = plat_now_ns();
    if (!g_settings.mouse_flick_jump || LD32(player + 0x4d4) != 1) {
        up = 0, fired = false;
        return;
    }
    if (dy < 0) {
        if (up == 0) start = now, fired = false;
        up -= dy, last = now;
    } else if (up > 0 && (dy > 0 || now - last > FLICK_GAP_NS)) {
        up = 0;  // (the push is over)
        return;
    }
    float need = FLICK_UP_COUNTS / fmaxf(g_settings.mouse_sens, 0.1f);
    if (!fired && up >= need && now - start <= FLICK_UP_NS) {
        fired = true;
        static uint64_t gsp;
        if (!gsp) gsp = guest_sym("gpGameState");
        uint64_t gs = gsp ? LD64(gsp) : 0;
        uint32_t scheme = GUEST_PTR_OK(gs) ? LD32(gs + 0x40 + 0x11c) : ~0u;
        int btn = scheme < 4 ? k_spring_button[scheme] : -1;
        if (btn >= 0) input_press_button(btn);
        static int n;
        if (n++ < 20)
            LOG("[input] mouse flicked up (%.0f counts in %.0f ms): %s\n", up, (now - start) / 1e6,
                btn >= 0 ? "Spring Ball jump" : "no Spring Ball button in this control scheme");
    }
}

static void mouse_look(Cpu *c, float dt) {  // (dt: the tick's time)
    extern bool input_mouse_take(float *dx, float *dy, float dt);
    extern void input_mouse_stick(int32_t rx, int32_t ry);
    uint64_t player = c->x[0], sm = c->x[1];
    float *pitch = (float *)(uintptr_t)(player + 0x5cc), *pitch_to = (float *)(uintptr_t)(player + 0x5d0);
    uint32_t morph = LD32(player + 0x4d4), orbit = LD32(player + 0x4e0);
    uint8_t no_turn = *(uint8_t *)(uintptr_t)(player + 0x1610) & 1;
    static long log_every = -2;
    if (log_every == -2) log_every = getenv("LARECOMP_LOOK_LOG") ? atol(getenv("LARECOMP_LOOK_LOG")) : 0;
    extern uint64_t vk_frame_counter(void);
    if (log_every > 0 && vk_frame_counter() % log_every == 0) {
        float *m = player_transform(player);
        LOG("[look] frame %llu pitch %.4f -> %.4f morph %u orbit %u no_turn %u row0 %.3f %.3f %.3f row2 %.3f %.3f %.3f\n",
            (unsigned long long)vk_frame_counter(), *pitch, *pitch_to, morph, orbit, no_turn, m ? m[0] : 0, m ? m[1] : 0,
            m ? m[2] : 0, m ? m[8] : 0, m ? m[9] : 0, m ? m[10] : 0);
    }
    float dx, dy;
    bool moved = input_mouse_take(&dx, &dy, dt);
    mouse_flick(player, moved ? dy : 0);  // (the Morph Ball's Spring Ball jump, issue #89)
    if (!moved || !g_settings.mouse_aim) { input_mouse_stick(0, 0); return; }
    float deg = MOUSE_DEG_PER_COUNT * g_settings.mouse_sens;
    if (g_settings.mouse_invert) dy = -dy;
    if (!can_aim_directly(c, player, sm)) {
        // the right stick instead, in proportion to the motion this frame (~25 counts a frame: full tilt)
        float k = 32767.0f / 25 * g_settings.mouse_sens;
        float rx = dx * k, ry = -dy * k;
        input_mouse_stick((int32_t)fmaxf(-32767, fminf(32767, rx)), (int32_t)fmaxf(-32767, fminf(32767, ry)));
        return;
    }
    input_mouse_stick(0, 0);
    if (dy) {
        float p = *pitch - dy * deg * (float)M_PI / 180;
        p = p > PITCH_LIMIT ? PITCH_LIMIT : p < -PITCH_LIMIT ? -PITCH_LIMIT : p;
        *pitch = *pitch_to = p;
        uint64_t filt = LD64(player + 0x1628), vt = GUEST_PTR_OK(filt) ? LD64(filt) : 0;
        const char *reset = vt == guest_sym("_ZTV10CFIRFilter") + 0x10 ? "_ZN10CFIRFilter7ResetToEf" :
                            vt == guest_sym("_ZTV10CIIRFilter") + 0x10 ? "_ZN10CIIRFilter7ResetToEf" : NULL;
        static int logged;
        if (!logged++) LOG("[look] the desired pitch's filter: %s\n", reset ? reset : "unknown (pitch may lag)");
        if (reset) {
            Cpu *saved = malloc(sizeof *saved);
            *saved = *c;
            uint32_t bits;
            memcpy(&bits, &p, 4);
            c->x[0] = filt;
            c->v[0] = bits;
            guest_call(c, guest_sym(reset));
            *c = *saved;
            free(saved);
        }
    }
    turn_player(c, player, dx * deg * (float)M_PI / 180);
}

// LARECOMP_LOAD_AREAS=<id>,<id>,... (32 hex digits each, as "[area] load" logs them): at the first gameplay frame,
// CGameAreaManager::BeginAreaLoad for each (as the room controllers do when a door opens); the teleport (a later
// LARECOMP_TELEPORT frame) then makes the last one the current area (SetCurrentArea, as walking through its door
// does). A room away from the landing site is neither drawn nor solid otherwise.
static uint32_t g_load_vid;  // (the last requested area's runtime id, BeginAreaLoad's result)

static void debug_load_areas(Cpu *c) {
    static int done;
    const char *e = getenv("LARECOMP_LOAD_AREAS");
    if (done || !e || !g_area_mgr || !g_player) return;
    done = 1;
    static uint8_t *ids;
    if (!ids) ids = hle_alloc(16 * 32);
    int n = 0;
    for (const char *p = e; n < 32 && strlen(p) >= 32; n++) {
        for (int i = 0; i < 16; i++) { unsigned v = 0; sscanf(p + 2 * i, "%2x", &v); ids[16 * n + i] = (uint8_t)v; }
        p += 32;
        if (*p == ',') p++;
    }
    Cpu *saved = malloc(sizeof *saved);
    for (int k = 0; k < n; k++) {
        *saved = *c;
        c->x[0] = g_area_mgr;
        c->x[1] = (uint64_t)(uintptr_t)(ids + 16 * k);
        c->x[2] = 1;  // (the load type the doors use)
        guest_call(c, guest_sym("_ZN16CGameAreaManager13BeginAreaLoadERK9CObjectId13EAreaLoadType"));
        LOG("[area] LARECOMP_LOAD_AREAS: area %d of %d requested (result %llx)\n", k + 1, n, (unsigned long long)c->x[0]);
        g_load_vid = (uint32_t)c->x[0];
        *c = *saved;
    }
    free(saved);
}

// LARECOMP_WARP=<frame>:<world id>:<room id> (32 hex digits each: the ROOM asset ids in the paks' tables of contents -
// a world's in Worlds/MP1/<world>/<world>.pak, a room's in its own pak, as the [state] line's room): from that frame
// on, the next gameplay frame does what an elevator does (CScriptWorldTeleporterMP1::AcceptScriptMsg, its transition
// effect left out): the world and its desired area set, the game instance quit to continue there. The game loads that
// room and starts at its spawn point - a test run reaches any room. (State manager in x0.)
// Several, separated by ';', run in turn.
static void debug_warp(Cpu *c) {
    enum { MAXW = 16 };
    static long ats[MAXW];
    static uint64_t ids[MAXW][4];  // world lo, hi; room lo, hi
    static int nw = -1, cur;
    if (nw < 0) {
        nw = 0;
        for (const char *e = getenv("LARECOMP_WARP"); e && *e && nw < MAXW;) {
            char w[40], r[40];
            long f;
            if (sscanf(e, "%ld:%32[0-9a-fA-F]:%32[0-9a-fA-F]", &f, w, r) != 3 || strlen(w) != 32 || strlen(r) != 32) break;
            uint8_t b[32];
            for (int i = 0; i < 16; i++) {
                unsigned v = 0, u = 0;
                sscanf(w + 2 * i, "%2x", &v), sscanf(r + 2 * i, "%2x", &u);
                b[i] = (uint8_t)v, b[16 + i] = (uint8_t)u;
            }
            memcpy(ids[nw], b, 32);
            ats[nw++] = f;
            e = strchr(e, ';');
            if (e) e++;
        }
    }
    extern uint64_t vk_frame_counter(void);
    if (cur >= nw || (long)vk_frame_counter() < ats[cur]) return;
    const uint64_t *id = ids[cur++];
    uint64_t mgr = c->x[0], gs = LD64(guest_sym("gpGameState"));
    if (!GUEST_PTR_OK(gs)) return;
    {   // (in byte order, as the "[area] load" lines and the paks give them)
        char h[3][33];
        const uint8_t *src[3] = {(const uint8_t *)id, (const uint8_t *)(uintptr_t)gs, (const uint8_t *)(id + 2)};
        for (int k = 0; k < 3; k++)
            for (int i = 0; i < 16; i++) snprintf(h[k] + 2 * i, 3, "%02x", src[k][i]);
        LOG("[area] LARECOMP_WARP: world %s (was %s), room %s\n", h[0], h[1], h[2]);
    }
    static uint8_t *st;  // CGameState::SInitialState: the room, then -1
    if (!st) st = hle_alloc(32);
    memcpy(st, &id[2], 16);
    ST32(st + 16, 0xffffffffu);
    Cpu *saved = malloc(sizeof *saved);
    *saved = *c;
    c->x[0] = gs, c->x[1] = id[0], c->x[2] = id[1];
    guest_call(c, guest_sym("_ZN13CGameStateMP117SetCurrentWorldIdE9CObjectId"));
    c->x[0] = gs;
    guest_call(c, guest_sym("_ZN13CGameStateMP117CurrentWorldStateEv"));
    c->x[1] = id[2], c->x[2] = id[3];
    guest_call(c, guest_sym("_ZN14CWorldStateMP121SetDesiredAreaAssetIdE9CObjectId"));
    c->x[0] = mgr;
    guest_call(c, guest_sym("_ZN13CStateManager9GameStateEv"));
    c->x[1] = (uint64_t)(uintptr_t)st;
    guest_call(c, guest_sym("_ZN10CGameState27ContinueWithNewInitialStateERS_RKNS_13SInitialStateE"));
    uint64_t logic = LD64(mgr + 0x4e0150);
    if (GUEST_PTR_OK(logic)) ST8(logic + 0xc10, LD8(logic + 0xc10) | 2);
    c->x[0] = mgr;
    guest_call(c, guest_sym("_ZN13CStateManager17GameInstanceStateEv"));
    c->x[1] = 7;
    guest_call(c, guest_sym("_ZN18CGameInstanceState8QuitGameEN18NGameInstanceState11EQuitReasonE"));
    *c = *saved;
    free(saved);
}

// From CStateManager::BeginFrame (rt_debug_autosave): the teleport runs between frames, not inside the player's update
static void debug_teleport(Cpu *c) {
    debug_warp(c);
    debug_load_areas(c);
    enum { MAXTP = 32 };
    static struct { long at; float to[3], rot[9]; int nrot; } tp[MAXTP];
    static int ntp = -1, cur;
    if (ntp < 0) {
        ntp = 0;
        for (const char *e = getenv("LARECOMP_TELEPORT"); e && *e && ntp < MAXTP;) {
            float *t = tp[ntp].to, *r = tp[ntp].rot, yaw;
            int n = sscanf(e, "%ld:%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f", &tp[ntp].at, &t[0], &t[1], &t[2], &r[0], &r[1],
                           &r[2], &r[3], &r[4], &r[5], &r[6], &r[7], &r[8]);
            const char *at_sign = strchr(e, '@'), *semi = strchr(e, ';');
            if (n == 4 && at_sign && (!semi || at_sign < semi) && sscanf(at_sign + 1, "%f", &yaw) == 1) {
                float s = sinf(yaw * (float)M_PI / 180), co = cosf(yaw * (float)M_PI / 180);
                float m[9] = {co, 0, s, 0, 1, 0, -s, 0, co};  // (rows, as F8 writes them)
                memcpy(r, m, sizeof m);
                n = 13;
            }
            if (n == 4 || n == 13) tp[ntp].nrot = n == 13 ? 9 : 0, ntp++;
            e = semi ? semi + 1 : NULL;
        }
    }
    extern uint64_t vk_frame_counter(void);
    if (cur >= ntp || (long)vk_frame_counter() < tp[cur].at || !g_player) return;
    long *at_p = &tp[cur].at;
    const float *to = tp[cur].to, *rot = tp[cur].rot;
    int nrot = tp[cur].nrot;
    float *m = player_transform(g_player);
    if (!m) return;
    Cpu *saved = malloc(sizeof *saved);
    static int made_current;
    if (g_load_vid && g_area_mgr && !made_current) {
        // first the room becomes current (its neighbours load, its collision comes up), the teleport 2 s later: in
        // the same frame the player fell through the floor
        made_current = 1;
        static uint32_t *vid;
        if (!vid) vid = hle_alloc(16);
        *vid = g_load_vid;
        *saved = *c;
        c->x[0] = g_area_mgr;
        c->x[1] = g_player_mgr;
        c->x[2] = (uint64_t)(uintptr_t)vid;
        guest_call(c, guest_sym("_ZN16CGameAreaManager14SetCurrentAreaER13CStateManagerRK15CValueVersionIdIjttLj16ELj16EE"));
        *c = *saved;
        free(saved);
        LOG("[area] current area set to %x, teleport in 120 frames\n", g_load_vid);
        *at_p = (long)vk_frame_counter() + 120;
        return;
    }
    cur++;
    static float *xf;
    if (!xf) xf = hle_alloc(64);
    memcpy(xf, m, 48);
    LOG("[pos] teleport from %.2f %.2f %.2f to %.2f %.2f %.2f\n", m[3], m[7], m[11], to[0], to[1], to[2]);
    xf[3] = to[0], xf[7] = to[1], xf[11] = to[2];
    for (int r = 0; r < 3 && nrot; r++) for (int k = 0; k < 3; k++) xf[4 * r + k] = rot[3 * r + k];
    *saved = *c;
    c->x[0] = g_player;
    c->x[1] = (uint64_t)(uintptr_t)xf;
    c->x[2] = g_player_mgr;
    c->x[3] = 0;
    guest_call(c, guest_sym("_ZN10CPlayerMP18TeleportERK12CTransform4fR13CStateManagerb"));
    *c = *saved;
    free(saved);
}

// Other shapes than 16:9 (Display tab "Aspect ratio": Unlocked): a window wider than 16:9 widens the render targets (the
// renderers' output_scale reshape: 16:9 targets drawn wider) and the game's projection. CDisplayManager::UpdateCameraNodes
// builds the camera's projection every frame from an aspect ratio at [[display manager + 0x10] + 0x98] (16:9), which
// GetAspectRatioForVisibility (the culling frustum) and CTweakPlayerMP1::GetAspectRatioScalarForAimAndOrbit read too:
// wide_frame sets it to the window's each gameplay frame. LARECOMP_NO_WIDE=1: always 16:9.
// In a window taller than 16:9 - 16:10 (the Steam Deck), 3:2, 4:3 - that aspect ratio alone would cut the picture's
// sides off, so the vertical field of view grows with it, the horizontal one staying as at 16:9: more of the world above
// and below. Whatever camera is the current one - Samus' eyes, the Morph Ball's, a cutscene's, or the way between two -
// its position and field of view go to the renderer (the projection, the culling frustum, the areas seen through doors)
// through CMP1CameraBehavior::Update, a virtual call (hle_override): the camera state it fills in (x3: +0x68, radians)
// leaves with the taller one. The game's own cameras keep theirs, so nothing the game works out from them changes.
bool widescreen_allowed(void) {
    static int off = -1;
    if (off < 0) off = getenv("LARECOMP_NO_WIDE") != NULL;
    return g_settings.aspect == ASPECT_UNLOCKED && !off;
}

// The pause menu's Inventory screen turns a model of Samus (CSamusDollMP1) in its middle. She is drawn into the 3D
// scene's image, which a wider window widens like the world, but through a camera of her own: the doll's projection
// (+0xd4, an SProjectionState: 0 perspective, the field of view 0.96, the aspect 16:9, the near plane's half width
// +-0.185 and half height -+0.104, near 0.2, far 4096 - CGuiRenderCommandState::SetPauseScreenModelTransformData's)
// and its matrix (+0xf8: [0] f / aspect, [5] f - CModelDataMP1::SetupCamera's). With the Pause screen in the 16:9
// middle (Video tab) she came out as much wider as the window is (issue #129, 1.34 times at 21:9), with the menu boxed
// around her. Each Draw of the screen (CInventoryScreenMP1::Draw, a virtual call; the doll is its +0x310, there while
// +0x30c bit 0), her camera is widened by the window's shape, as wide_frame widens the world's: the aspect and the half
// width times it, the matrix's [0] over it - the same Samus as on a 16:9 screen, in the box's middle. In a window taller
// than 16:9 (a shape below 1) it's her camera's height: the half height over it, the matrix's [5] times it. With the
// Pause screen filling the window she is left as the game has her, stretched with the rest of the screen.
static bool pause_in_middle(void) {
    static int env = -2;  // (test) LARECOMP_PAUSE=fill|middle: instead of the setting (as exec.c pause_fill)
    if (env == -2) env = !getenv("LARECOMP_PAUSE") ? -1 : !strcmp(getenv("LARECOMP_PAUSE"), "middle") ? PAUSE_MIDDLE : PAUSE_FILL;
    return (env >= 0 ? env : g_settings.pause) == PAUSE_MIDDLE;
}

// A vertical field of view (radians) as tall as a window of this shape shows at the 16:9 picture's width (1 and up: as is)
static float taller_fov(float fov, float shape) {
    return shape < 1 && fov > 0.01f && fov < 3.0f ? 2 * atanf(tanf(fov * 0.5f) / shape) : fov;
}

static void rt_inventory_draw(Cpu *c) {
    extern double output_scale_shape(void);
    uint64_t screen = c->x[0], doll = GUEST_PTR_OK(screen) && (LD8(screen + 0x30c) & 1) ? LD64(screen + 0x310) : 0;
    if (GUEST_PTR_OK(doll)) {
        float *ps = (float *)(uintptr_t)(doll + 0xd4), *m = (float *)(uintptr_t)(doll + 0xf8);
        // (aspect, half widths: times the shape; the matrix's [0]: over it. Taller: the half heights over the shape, the
        // matrix's [5] times it, and the field of view the half height's)
        float *f[8] = {&ps[2], &ps[3], &ps[4], &m[0], &ps[5], &ps[6], &m[5], &ps[1]};
        static uint64_t was;  // (the doll whose camera `orig` is the game's, `set` as left here)
        static float orig[8], set[8];
        bool game_set = doll != was;
        for (int i = 0; i < 8; i++) game_set |= *f[i] != set[i];
        if (game_set) {  // (a new doll, or the game set its camera again)
            was = doll;
            for (int i = 0; i < 8; i++) orig[i] = *f[i];
            static int logged;
            if (logged++ < 2)
                LOG("[wide] inventory Samus: field of view %g, aspect %g, near plane %g..%g x %g..%g\n", ps[1], ps[2], ps[4],
                    ps[3], ps[5], ps[6]);
        }
        float k = (float)(widescreen_allowed() && pause_in_middle() ? output_scale_shape() : 1.0);
        float w = fmaxf(k, 1), h = fminf(k, 1);
        for (int i = 0; i < 8; i++)
            *f[i] = set[i] = i == 0 ? orig[i] * k : i < 3 ? orig[i] * w : i == 3 ? orig[i] / w : i < 6 ? orig[i] / h :
                             i == 6 ? orig[i] * h : taller_fov(orig[i], h);
    }
    g_inventory_draw(c);
}

static _Atomic float g_view_shape = 1;  // (the window's shape as the projection has it this frame: wide_frame)
static void rt_camera_behavior(Cpu *c) {
    uint64_t state = c->x[3];
    g_camera_behavior(c);
    float shape = g_view_shape;
    if (shape >= 1 || state < GUEST_LO || (state & 3)) return;
    float *fov = (float *)(uintptr_t)(state + 0x68), was = *fov;
    *fov = taller_fov(was, shape);
    static float logged;
    if (fabsf(was - logged) > 0.002f && *fov != was) {
        static int n;
        if (n++ < 40) LOG("[wide] the camera's field of view %.2f -> %.2f degrees up and down, %.2f across\n", was * 57.29578f,
                          *fov * 57.29578f, 2 * atanf(tanf(was * 0.5f) * 16 / 9) * 57.29578f);
        logged = was;
    }
}

static void wide_frame(Cpu *c) {
    extern double output_scale_shape(void);  // runtime/nvn/output_scale.c: the window's shape / 16:9 (1: not reshaped)
    uint64_t sm = c->x[0], dm = GUEST_PTR_OK(sm) ? LD64(sm + 0x4e0168) : 0;
    if (!GUEST_PTR_OK(dm) || LD64(dm) != guest_sym("_ZTV15CDisplayManager") + 0x10) return;
    uint64_t ps = LD64(dm + 0x10);
    if (!GUEST_PTR_OK(ps)) return;
    float *aspect = (float *)(uintptr_t)(ps + 0x98);
    static float base;  // (the game's own: 16:9)
    if (!base) {
        if (*aspect < 1.0f || *aspect > 3.0f) return;
        base = *aspect;
        LOG("[wide] the game's aspect ratio: %g\n", base);
    }
    float shape = (float)(widescreen_allowed() ? output_scale_shape() : 1.0), want = base * shape;
    g_view_shape = shape;
    if (*aspect != want) {
        static float logged;
        if (want != logged) LOG("[wide] projection aspect %g -> %g\n", *aspect, want), logged = want;
        *aspect = want;
    }
}
