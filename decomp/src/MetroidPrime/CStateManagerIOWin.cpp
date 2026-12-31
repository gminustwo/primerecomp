#include "MetroidPrime/CStateManagerIOWin.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IGameRenderer.hpp"
#include "MetroidPrime/IStateManagerGameLogic.hpp"
#include "MetroidPrime/NIOWinStateManagerUtils.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"

CStateManagerIOWin::CStateManagerIOWin(const rstl::string& name,
                                       const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                       const rstl::strong_ptr< CStateManager >& mgr, EMessageResult defaultResult)
: CIOWin(name)
, mGameState(gameState)
, mStateManager(mgr)
, mDefaultResult(defaultResult)
, mProcessFrame(false)
, mProcessSimulationTick(false)
, mClearScreen(true) {}

CStateManagerIOWin::~CStateManagerIOWin() {}

CIOWin::EMessageResult CStateManagerIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                                     CIOWinUtils&) {
  EMessageResult result = GetDefaultMessageResult();
  switch (message.GetType()) {
  case kAM_FrameBegin:
    mProcessFrame = ShouldProcessFrame();
    mProcessSimulationTick = false;
    if (mProcessFrame) {
      result = FrameBegin(queue);
    }
    break;
  case kAM_BeginSimulationTick:
    if (mProcessFrame) {
      mProcessSimulationTick = ShouldProcessSimulationTick();
      if (mProcessSimulationTick) {
        result = BeginSimulationTick(NArchMsg::GetParm_BeginSimulationTick(message), queue);
      }
    }
    break;
  case kAM_UserInput:
    if (mProcessFrame && mProcessSimulationTick) {
      result = UserInput(NArchMsg::GetParm_UserInput(message), queue);
    }
    break;
  case kAM_TimerTick:
    if (mProcessFrame && mProcessSimulationTick) {
      result = TimerTick(NArchMsg::GetParm_TimerTick(message), queue);
    }
    break;
  case kAM_PausedTimerTick:
    if (mProcessFrame && mProcessSimulationTick) {
      result = PausedTimerTick(NArchMsg::GetParm_PausedTimerTick(message), queue);
    }
    break;
  case kAM_FrontEndTimerTick:
    if (mProcessFrame && mProcessSimulationTick) {
      result = FrontEndTimerTick(NArchMsg::GetParm_FrontEndTimerTick(message), queue);
    }
    break;
  case kAM_EndSimulationTick:
    if (mProcessFrame && mProcessSimulationTick) {
      result = EndSimulationTick(queue);
      mProcessSimulationTick = false;
    }
    break;
  case kAM_UpdateRenderState:
    if (mProcessFrame) {
      result = UpdateRenderState(NArchMsg::GetParm_UpdateRenderState(message).mReal, queue);
    }
    break;
  case kAM_UpdateAreaLoadState:
    result = UpdateAreaLoadState(NArchMsg::GetParm_UpdateAreaLoadState(message), queue);
    break;
  case kAM_ExtraProcessingTick:
    result = ExtraProcessingTick(NArchMsg::GetParm_ExtraProcessingTick(message), queue);
    break;
  case kAM_FrameEnd:
    if (mProcessFrame) {
      result = FrameEnd(queue);
    }
    mProcessFrame = false;
    break;
  case kAM_QuitGameplay:
    result = QuitGameplay(NArchMsg::GetParm_QuitGameplay(message).GetQuitGameplayType(), queue);
    break;
  case kAM_GameFlowMessage:
    result = GameFlowMessage(NGameFlow::EGameFlowMessages(NArchMsg::GetParm_GameFlowMessage(message).mInt), queue);
    break;
  case kAM_GameFlowEvent:
    result = GameFlowEvent(NGameFlow::EGameFlowEvents(NArchMsg::GetParm_GameFlowEvent(message).mInt), queue);
    break;
  case kAM_PrepareForShutdown:
    result = PrepareForShutdown(queue);
    break;
  case kAM_GameLoadEnd:
    result = kMR_Normal;
    break;
  default:
    break;
  }
  return result;
}

void CStateManagerIOWin::SetupClearFlags() const {
  const bool clear = ShouldClearScreen();
  if (mClearScreen != clear) {
    mClearScreen = clear;
    mStateManager->GameLogic()->GameRenderer()->SetClearScreenColor(mClearScreen);
  }
}

bool CStateManagerIOWin::ShouldProcessFrame() const { return true; }

bool CStateManagerIOWin::ShouldProcessSimulationTick() const { return true; }

bool CStateManagerIOWin::ShouldClearScreen() const { return false; }

CIOWin::EMessageResult CStateManagerIOWin::GetDefaultMessageResult() const { return mDefaultResult; }

CIOWin::EMessageResult CStateManagerIOWin::FrameBegin(CArchitectureQueue&) {
  if (CStateManager* mgr = mStateManager.get()) {
    while (!mgr->GameInstanceState()->UIProxyRequests().QueueIsEmpty(*mgr)) {
      const NUIRelayGOC::SUIProxyEventData event = mgr->GameInstanceState()->UIProxyRequests().PopUIProxyEvent(*mgr);
      mgr->Signals().mUIProxyEvent.Send(*mgr, event);
    }
  }
  return GetDefaultMessageResult();
}

CIOWin::EMessageResult CStateManagerIOWin::BeginSimulationTick(const CArchMsgParmBeginSimulationTick&,
                                                               CArchitectureQueue&) {
  return GetDefaultMessageResult();
}

CIOWin::EMessageResult CStateManagerIOWin::UserInput(const CArchMsgParmUserInput& input, CArchitectureQueue&) {
  mStateManager->ProcessInput(input.mInput);
  return GetDefaultMessageResult();
}

CIOWin::EMessageResult CStateManagerIOWin::TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue&) {
  NIOWinStateManagerUtils::UpdateStateManager(*mStateManager, tick);
  return GetDefaultMessageResult();
}

CIOWin::EMessageResult CStateManagerIOWin::PausedTimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue&) {
  NIOWinStateManagerUtils::UpdateStateManager(*mStateManager, tick);
  return GetDefaultMessageResult();
}

CIOWin::EMessageResult CStateManagerIOWin::FrontEndTimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue&) {
  NIOWinStateManagerUtils::UpdateStateManager(*mStateManager, tick);
  return GetDefaultMessageResult();
}

CIOWin::EMessageResult CStateManagerIOWin::EndSimulationTick(CArchitectureQueue&) { return GetDefaultMessageResult(); }

CIOWin::EMessageResult CStateManagerIOWin::UpdateRenderState(float, CArchitectureQueue&) {
  mStateManager->GameLogic()->CreateRenderCommandStates();
  mStateManager->UpdateRenderState();
  mStateManager->GameLogic()->PushRenderCommandStates();
  return GetDefaultMessageResult();
}

CIOWin::EMessageResult CStateManagerIOWin::UpdateAreaLoadState(const CArchMsgParmExtraProcessingTick& tick,
                                                               CArchitectureQueue&) {
  NIOWinStateManagerUtils::UpdateStateManagerAreaLoading(*mStateManager, tick, 0.0005f);
  return kMR_Normal;
}

CIOWin::EMessageResult CStateManagerIOWin::ExtraProcessingTick(const CArchMsgParmExtraProcessingTick& tick,
                                                               CArchitectureQueue&) {
  NIOWinStateManagerUtils::UpdateStateManagerAreaLoading(*mStateManager, tick, 0.f);
  return kMR_Normal;
}

CIOWin::EMessageResult CStateManagerIOWin::FrameEnd(CArchitectureQueue&) { return GetDefaultMessageResult(); }

CIOWin::EMessageResult CStateManagerIOWin::QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType,
                                                        CArchitectureQueue&) {
  return kMR_RemoveIOWin;
}

CIOWin::EMessageResult CStateManagerIOWin::PrepareForShutdown(CArchitectureQueue&) { return kMR_RemoveIOWin; }

CIOWin::EMessageResult CStateManagerIOWin::GameFlowMessage(NGameFlow::EGameFlowMessages message, CArchitectureQueue&) {
  mStateManager->Signals().mGameFlowMessage.Send(*mStateManager, message);
  return kMR_Normal;
}

CIOWin::EMessageResult CStateManagerIOWin::GameFlowEvent(NGameFlow::EGameFlowEvents event, CArchitectureQueue&) {
  mStateManager->Signals().mGameFlowEvent.Send(*mStateManager, event);
  return kMR_Normal;
}

bool CStateManagerIOWin::HasGameState() const { return mGameState && mGameState->HasGameState(); }

const CGameState& CStateManagerIOWin::GetGameState() const { return mGameState->GameState(); }

CGameState& CStateManagerIOWin::GameState() { return mGameState->GameState(); }
