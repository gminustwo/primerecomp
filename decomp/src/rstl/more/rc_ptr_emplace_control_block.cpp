// The game has these wherever they were first used.
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "MetroidPrime/CAreaGameLogicDefault.hpp"
#include "MetroidPrime/CGameRenderJob.hpp"
#include "rstl/rc_ptr.hpp"

template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CAreaGameLogicDefault>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CGameRenderJob>;
template class rstl::rc_ptr_private::rc_ptr_emplace_control_block<CTemplatedRenderJobBuilder<CGameRenderJob> >;
