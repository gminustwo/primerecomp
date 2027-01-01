// Written by tools/instances.py: the game has these wherever they were first used.
#include "rstl/ncrc_ptr.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"

// Only their names matter here.
class CTerrainChannelBuffer;

template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<rstl::owned_memory_arena_allocator>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<rstl::reserved_vector<rstl::ncrc_ptr<CTerrainChannelBuffer>, 5> >;
