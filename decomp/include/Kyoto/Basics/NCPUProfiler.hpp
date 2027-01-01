#pragma once

// Nothing is left of it in the game.
namespace NCPUProfiler {
enum EHeartBeat { kHB_MainLoop }; // the name is a guess

void record_heatbeat(EHeartBeat beat); // [sic]
void nx_reserve_mem_block();
void nx_setup();
void nx_shutdown();
} // namespace NCPUProfiler
