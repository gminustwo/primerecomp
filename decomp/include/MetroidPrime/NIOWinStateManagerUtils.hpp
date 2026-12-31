#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CArchMsgParmExtraProcessingTick;
class CArchMsgParmTimerTick;
class CGameDrawState;
class CSceneProxy;
class CStateManager;

// What the windows with a state manager have in common.
namespace NIOWinStateManagerUtils {

void UpdateStateManager(CStateManager& mgr, const CArchMsgParmTimerTick& tick);
// Takes the time that is left of the message's, but at least the given one.
void UpdateStateManagerAreaLoading(CStateManager& mgr, const CArchMsgParmExtraProcessingTick& tick, float minimum);
void PushMainRenderPass(CStateManager& mgr, const CGameDrawState& state, rstl::ncrc_ptr< CSceneProxy >& scene);

} // namespace NIOWinStateManagerUtils
