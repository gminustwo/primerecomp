#include "MetroidPrime/CGameIOWin.hpp"

#include "Kyoto/Graphics/CGraphicsClient.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NIOWinStateManagerUtils.hpp"

CGameIOWin::CGameIOWin(const rstl::string& name, const rstl::strong_ptr< CStateManager >& mgr,
                       const rstl::ncrc_ptr< CGameStateManager >& gameState, EMessageResult defaultResult)
: CStateManagerIOWin(name, gameState, mgr, defaultResult) {
  CGraphicsClient::FlushUnusedMaterialPermutations();
  SetupClearFlags();
}

CGameIOWin::~CGameIOWin() {}

void CGameIOWin::HandleDebugRendering(const rstl::ncrc_ptr< CSceneProxy >&) const {}

bool CGameIOWin::ShouldClearScreen() const { return false; }

CIOWin::EMessageResult CGameIOWin::TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) {
  return CStateManagerIOWin::TimerTick(tick, queue);
}

CIOWin::EMessageResult CGameIOWin::PausedTimerTick(const CArchMsgParmTimerTick&, CArchitectureQueue&) {
  return GetDefaultMessageResult();
}

CIOWin::EMessageResult CGameIOWin::QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType type,
                                                CArchitectureQueue& queue) {
  return CStateManagerIOWin::QuitGameplay(type, queue);
}

bool CGameIOWin::RequiresDraw(const CGameDrawState&) const { return true; }

void CGameIOWin::Draw(const CGameDrawState& state, const CIOWinUtils&) const {
  CStateManager& mgr = *mStateManager;
  rstl::ncrc_ptr< CSceneProxy >& scene = mgr.SceneManager()->MasterScene();
  SetupClearFlags();
  NIOWinStateManagerUtils::PushMainRenderPass(mgr, state, scene);
}
