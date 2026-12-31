#include "MetroidPrime/CPauseMenuIOWin.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "rstl/string.hpp"

CPauseMenuIOWin::CPauseMenuIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                 const rstl::strong_ptr< CStateManager >& mgr)
: CInterfaceIOWin(rstl::string_l("Pause Menu"), gameState, mgr, kMR_Normal), mLoading(false) {}

CPauseMenuIOWin::~CPauseMenuIOWin() {}

bool CPauseMenuIOWin::RequiresDraw(const CGameDrawState&) const {
  const CStateManager& mgr = *mStateManager;
  return mgr.GetGameInstanceState()->GetPauseState().GetShouldDraw();
}

bool CPauseMenuIOWin::DoesDrawCoverScreen(const CGameDrawState& state) const { return RequiresDraw(state); }

CIOWin::EMessageResult CPauseMenuIOWin::TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) {
  const EMessageResult result = GetDefaultMessageResult();
  if (CStateManager* const mgr = mStateManager.get()) {
    if (mgr->GameInstanceState()->PauseState().GetIsPaused()) {
      CStateManagerIOWin::TimerTick(tick, queue);
      queue.Push(NArchMsg::CreateMsg_ReplaceMessage(NArchMsg::CreateMsg_PausedTimerTick(
          tick.mDeltaTime, CArchMsgParmTimerTick::ETimerTickSource(1), tick.mLastCycle)));
      return kMR_Normal;
    }
    if (mLoading) {
      return CStateManagerIOWin::TimerTick(tick, queue);
    }
  }
  return result;
}

CIOWin::EMessageResult CPauseMenuIOWin::GameFlowMessage(NGameFlow::EGameFlowMessages message,
                                                        CArchitectureQueue& queue) {
  const EMessageResult result = CStateManagerIOWin::GameFlowMessage(message, queue);
  if (message == NGameFlow::kGFM_Unknown18) {
    mLoading = false;
  }
  return result;
}

CIOWin::EMessageResult CPauseMenuIOWin::GameFlowEvent(NGameFlow::EGameFlowEvents event, CArchitectureQueue& queue) {
  const EMessageResult result = CStateManagerIOWin::GameFlowEvent(event, queue);
  switch (event) {
  case NGameFlow::kGFE_EnterPauseMenu:
  case NGameFlow::kGFE_EnterScanComplete:
  case NGameFlow::kGFE_EnterSavePointMenu:
    if (CStateManager* const mgr = mStateManager.get()) {
      if (mgr->GameInstanceState()->PauseState().GetIsPaused()) {
        break;
      }
      CAudioManager::SetGameState(NAudioManager::kGS_Paused, NAudioManager::kEL_No);
      mgr->GameInstanceState()->PauseState().SetIsPaused(true);
    }
    break;
  case NGameFlow::kGFE_ExitPauseMenu:
  case NGameFlow::kGFE_ExitScanComplete:
  case NGameFlow::kGFE_ExitSavePointMenu:
    if (CStateManager* const mgr = mStateManager.get()) {
      if (mgr->GameInstanceState()->PauseState().GetIsPaused()) {
        CAudioManager::SetGameState(NAudioManager::kGS_Playing, NAudioManager::kEL_No);
        mgr->GameInstanceState()->PauseState().SetIsPaused(false);
      }
    }
    break;
  case NGameFlow::kGFE_EnterEndGame:
    if (CStateManager* const mgr = mStateManager.get()) {
      CAudioManager::SetGameState(NAudioManager::kGS_Playing, NAudioManager::kEL_Yes);
      mgr->GameInstanceState()->PauseState().SetIsPaused(false);
    }
    break;
  case NGameFlow::kGFE_LoadPauseMenu:
    mLoading = true;
    break;
  default:
    break;
  }
  return result;
}
