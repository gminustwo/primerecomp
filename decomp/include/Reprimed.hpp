#ifndef _REPRIMED_HPP
#define _REPRIMED_HPP

// What the PC port changes in the game. With REPRIMED defined (tools/decomp_units.py) the game calls the functions below,
// which the port answers (runtime/hle/decomp.c); without it the source is the console's game and tools/check.py can
// compare it.

#ifdef REPRIMED

class CHealthInfoMP1;
class CMoviePlayer;
class CStateManager;
class CObjectId;

extern "C" {
// One step of the simulation in seconds: 1/60, less from 90 frames a second on.
float reprimed_time_step();
// The time a frame adds to the simulation, from the time that was measured: up to a few steps, so that a slow frame
// doesn't slow the game down, and steady ones snapped to whole steps.
float reprimed_frame_time(float elapsed);
// A step begins; returns its length.
float reprimed_begin_tick();
// What the game takes per step where it means per 1/60 s, for the step in use.
float reprimed_per_tick(float amount);
// Each frame of play: before the game's own work, with the player, with the current area.
void reprimed_begin_frame(CStateManager* mgr);
void reprimed_player_frame(void* player, CStateManager* mgr);
void reprimed_current_area(void* worldState, const CObjectId* area);
void reprimed_area_load(void* areaManager, const CObjectId* area, int type);
// Is every cutscene to be skipped at once?
bool reprimed_skip_cinematics();
// The "Charge at once" setting: with the Charge Beam, fire held down charges without the burst of shots before it.
bool reprimed_charge_at_once();
// The movies' clock advances; the player whose decoder is fed next.
void reprimed_movie_time(float dt);
void reprimed_movie_player(CMoviePlayer* player);
// The "Model detail" setting, on a render pass's NModelLod::CPickParams.
void reprimed_lod_params(void* params);
// Samus is hit: the health the damage is taken from (another one with the infinite energy cheat).
CHealthInfoMP1* reprimed_player_hit(CHealthInfoMP1* health);
}

#define PORT_TIME_STEP reprimed_time_step()
// A table of the game that the port reads: its address under a name the port can look up.
#define PORT_TABLE(name, table)                                                                    \
  extern "C" {                                                                                     \
  extern const void* const reprimed_##name;                                                        \
  const void* const reprimed_##name = &(table);                                                    \
  }

#else

#define PORT_TIME_STEP (1.f / 60.f)
#define PORT_TABLE(name, table)

#endif

#endif // _REPRIMED_HPP
