// What the decompiled game asks of the port: the functions of decomp/include/Reprimed.hpp. The game calls them like the
// console's own library; the work is where it always was (runtime/hle/game.c, cheats.c, movie.c).
#include <stdint.h>
#include <string.h>

#include "hle.h"
#include "settings.h"

uint32_t rt_sim_step_bits(int negative);

static float f32(__uint128_t v) {
    uint32_t b = (uint32_t)v;
    float f;
    memcpy(&f, &b, 4);
    return f;
}
static __uint128_t bits(float f) {
    uint32_t b;
    memcpy(&b, &f, 4);
    return (__uint128_t)b;
}

HLE_FUNC("reprimed_time_step", port_time_step) { c->v[0] = (__uint128_t)rt_sim_step_bits(0); }

HLE_FUNC("reprimed_frame_time", port_frame_time) {
    extern float rt_frame_step(float elapsed, float left);
    c->v[0] = bits(rt_frame_step(f32(c->v[0]), f32(c->v[1])));
}

HLE_FUNC("reprimed_begin_tick", port_begin_tick) {
    extern void rt_tick_body(void);
    rt_tick_body();
    c->v[0] = (__uint128_t)rt_sim_step_bits(0);
}

// Samus' speed in the air after a jump: 3.5 * |v| / mass off it each step, where the game's other friction goes by
// dt * 60 - at 120 she slowed twice as fast as at 60 and running jumps fell short, 9.8 units instead of 12.2 (issue #12).
HLE_FUNC("reprimed_per_tick", port_per_tick) {
    if (rt_sim_step_bits(0) == 0x3c888889u) return;  // (1/60 s: the game's own, to the bit)
    c->v[0] = bits(f32(c->v[0]) * (f32(rt_sim_step_bits(0)) * 60.0f));
}

HLE_FUNC("reprimed_sixtieths", port_sixtieths) {
    extern int rt_sixtieths(void);
    c->x[0] = (uint64_t)rt_sixtieths();
}

HLE_FUNC("reprimed_begin_frame", port_begin_frame) {
    extern void rt_debug_autosave(Cpu *c);
    rt_debug_autosave(c);
}

HLE_FUNC("reprimed_player_frame", port_player_frame) {
    extern void rt_player_frame(Cpu *c);
    rt_player_frame(c);
}

HLE_FUNC("reprimed_current_area", port_current_area) {
    extern void rt_world_state(uint64_t state, uint64_t lo, uint64_t hi);
    rt_world_state(c->x[0], LD64(c->x[1]), LD64(c->x[1] + 8));
}

HLE_FUNC("reprimed_area_load", port_area_load) {
    extern void rt_area_load(Cpu *c);
    rt_area_load(c);
}

HLE_FUNC("reprimed_skip_cinematics", port_skip_cinematics) {
    extern int rt_skip_cinematics(void);
    c->x[0] = rt_skip_cinematics() != 0;
}

HLE_FUNC("reprimed_charge_at_once", port_charge_at_once) { c->x[0] = g_settings.charge_at_once; }

HLE_FUNC("reprimed_movie_time", port_movie_time) {
    extern void rt_movie_dt(Cpu *c);
    rt_movie_dt(c);
}

HLE_FUNC("reprimed_movie_player", port_movie_player) {
    extern void movie_feeding(uint64_t player);
    movie_feeding(c->x[0]);
}

HLE_FUNC("reprimed_lod_params", port_lod_params) {
    extern void rt_lod_params(uint64_t params);
    rt_lod_params(c->x[0]);
}

HLE_FUNC("reprimed_player_hit", port_player_hit) {
    extern uint64_t cheats_player_hit(uint64_t health);
    c->x[0] = cheats_player_hit(c->x[0]);
}

// The game's static destructors never run: the process ends after nnMain.
HLE_FUNC("__cxa_atexit", port_cxa_atexit) { c->x[0] = 0; }

// A table that the source names for the port (PORT_TABLE in Reprimed.hpp).
uint64_t guest_table(const char *name) {
    uint64_t a = guest_sym(name);
    return a ? LD64(a) : 0;
}
