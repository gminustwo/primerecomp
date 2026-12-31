#include "MetroidPrime/NIOWinStateManagerUtils.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IGameRenderer.hpp"
#include "MetroidPrime/IStateManagerGameLogic.hpp"
#include "MetroidPrime/NArchMsg.hpp"

namespace NIOWinStateManagerUtils {

void UpdateStateManager(CStateManager& mgr, const CArchMsgParmTimerTick& tick) {
  mgr.Update(tick.mDeltaTime, CStateManager::TUpdateFlags(uchar(tick.mLastCycle == CArchMsgParmTimerTick::kLTC_Yes)));
}

void UpdateStateManagerAreaLoading(CStateManager& mgr, const CArchMsgParmExtraProcessingTick& tick, float minimum) {
  const long start = CStopwatch::Now();
  const float seconds = CMath::FastMax(minimum, tick.GetSecondsLeft());
  if (seconds <= 0.f || mgr.GameLogic()->IsPaused()) {
    return;
  }
  if (seconds > 0.f) {
    mgr.AreaManager()->UpdateAreaUnloading(mgr, seconds);
  }
  const float left = CMath::FastMax(0.f, seconds - CStopwatch::ToSeconds(CStopwatch::Now() - start));
  if (left > 0.f) {
    mgr.AreaManager()->UpdateAreaLoading(mgr, left);
  }
}

void PushMainRenderPass(CStateManager& mgr, const CGameDrawState& state, rstl::ncrc_ptr< CSceneProxy >& scene) {
  mgr.PushRenderState(scene, CStateManager::kRET_Yes);
  mgr.GameLogic()->GameRenderer()->RenderScene(mgr, state, scene);
}

} // namespace NIOWinStateManagerUtils
