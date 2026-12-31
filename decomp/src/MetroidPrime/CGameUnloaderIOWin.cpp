#include "MetroidPrime/CGameUnloaderIOWin.hpp"

#include "Kyoto/Graphics/CColorAccessibilityManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/Player/CGameState.hpp"

CGameUnloaderIOWin::CGameUnloaderIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                       const TStateManagers& mgrs)
: CIOWin(rstl::string_l("GameUnloadIOWin")), mPhase(kP_Start), mGameState(gameState), mUnloader(mgrs) {}

CGameUnloaderIOWin::~CGameUnloaderIOWin() {
  while (!mUnloader.IsDone()) {
    mUnloader.TickShutdown(0.1f);
  }
}

CIOWin::EMessageResult CGameUnloaderIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                                     CIOWinUtils& utils) {
  const EMessageResult result = CIOWin::OnMessage(message, queue, utils);
  switch (message.GetType()) {
  case kAM_TimerTick: {
    const float dt = NArchMsg::GetParm_TimerTick(message).mDeltaTime;
    switch (mPhase) {
    case kP_Start:
      mPhase = kP_Unload;
      // The first part comes at once.
    case kP_Unload:
      mUnloader.TickShutdown(dt);
      if (mUnloader.IsDone()) {
        mPhase = EPhase(mPhase + 1);
        queue.Push(NArchMsg::CreateMsg_GameSpecialEvent(NArchMsg::EGameSpecialEvent(3)));
      }
      return kMR_Exit;
    case kP_Done:
      CColorAccessibilityManager::RequestColorBlindMode(
          mGameState->GameState().GameInstanceState()->GetQuitReason() != NGameInstanceState::EQuitReason(7));
      break;
    }
    return kMR_RemoveIOWinAndExit;
  }
  case kAM_PrepareForShutdown:
    return kMR_Normal;
  default:
    return result;
  }
}
