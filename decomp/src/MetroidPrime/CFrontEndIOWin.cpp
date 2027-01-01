#include "MetroidPrime/CFrontEndIOWin.hpp"

#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CCinematicSkipIOWin.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/NIOWinStateManagerUtils.hpp"
#include "rstl/string.hpp"

CFrontEndIOWin::CFrontEndIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState,
                               const rstl::strong_ptr< CStateManager >& mgr)
: CInterfaceIOWin(rstl::string_l("Front End"), gameState, mgr, kMR_Exit), mState(kS_InGame) {}

CFrontEndIOWin::~CFrontEndIOWin() {}

void CFrontEndIOWin::Draw(const CGameDrawState& state, const CIOWinUtils&) const {
  CStateManager& mgr = *mStateManager;
  CUISceneManager& scenes = static_cast< CUISceneManager& >(*mgr.SceneManager());
  if (mState == kS_Tutorial) {
    SetupClearFlags();
    NIOWinStateManagerUtils::PushMainRenderPass(mgr, state, scenes.PerspectiveScene());
  }
  mgr.PushRenderState(scenes.OrthographicScene(), CStateManager::kRET_Yes);
  mRenderJob->Execute(scenes.GetOrthographicScene());
}

CIOWin::EMessageResult CFrontEndIOWin::FrameBegin(CArchitectureQueue& queue) {
  CStateManager& mgr = *mStateManager;
  NGameInstanceState::CGraphicalTransitionRequests& transitions = mgr.GameInstanceState()->TransitionRequests();
  if (CCinematicSkipIOWin* const skip = CCinematicSkipIOWin::Instance()) {
    if (transitions.ConsumeDestroyCinematicSkip(mgr)) {
      skip->Leave();
    }
  } else if (transitions.ConsumeCreateCinematicSkip(mgr)) {
    rstl::ncrc_ptr< CIOWin > win(rstl::make_ncrc_ptr< CCinematicSkipIOWin >(false));
    queue.Push(NArchMsg::CreateMsg_CreateIOWin(IOWinPriorities::EIOWinMsgPriority(10),
                                               IOWinPriorities::EIOWinDrawPriority(14), win));
  } else {
    transitions.ConsumeDestroyCinematicSkip(mgr);
  }
  return CStateManagerIOWin::FrameBegin(queue);
}

CIOWin::EMessageResult CFrontEndIOWin::TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) {
  GetDefaultMessageResult();
  if (mState == kS_Closed) {
    return kMR_RemoveIOWin;
  }
  const EMessageResult result = CStateManagerIOWin::TimerTick(tick, queue);
  if (mState == kS_Open || mState == kS_Tutorial) {
    queue.Push(NArchMsg::CreateMsg_ReplaceMessage(NArchMsg::CreateMsg_FrontEndTimerTick(
        tick.mDeltaTime, CArchMsgParmTimerTick::ETimerTickSource(2), tick.mLastCycle)));
    return kMR_Normal;
  }
  if (mState == kS_Paused) {
    queue.Push(NArchMsg::CreateMsg_ReplaceMessage(NArchMsg::CreateMsg_PausedTimerTick(
        tick.mDeltaTime, CArchMsgParmTimerTick::ETimerTickSource(2), tick.mLastCycle)));
    return kMR_Normal;
  }
  return result;
}

CIOWin::EMessageResult CFrontEndIOWin::GameFlowEvent(NGameFlow::EGameFlowEvents event, CArchitectureQueue& queue) {
  const EMessageResult result = CStateManagerIOWin::GameFlowEvent(event, queue);
  switch (event) {
  case NGameFlow::kGFE_EnterGameplay:
    mState = kS_Closed;
    break;
  case NGameFlow::kGFE_EnterPauseMenu:
    if (mState == kS_Open) {
      mState = kS_Paused;
    }
    break;
  case NGameFlow::kGFE_ExitPauseMenu:
    if (mState == kS_Paused) {
      mState = kS_Open;
    }
    break;
  case NGameFlow::kGFE_EnterTutorial:
    mState = kS_Tutorial;
    break;
  case NGameFlow::kGFE_ExitTutorial:
  case NGameFlow::kGFE_EnterFrontEnd:
  case NGameFlow::kGFE_EnterNewGameFE:
    mState = kS_Open;
    break;
  case NGameFlow::kGFE_ExitFrontEnd:
  case NGameFlow::kGFE_ExitNewGameFE:
    mState = kS_InGame;
    break;
  default:
    break;
  }
  return result;
}
