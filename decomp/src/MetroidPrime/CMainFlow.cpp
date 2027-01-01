#include "MetroidPrime/CMainFlow.hpp"

#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CGameLoaderIOWin.hpp"
#include "MetroidPrime/CGamePreloadIOWin.hpp"
#include "MetroidPrime/CLoadingScreenIOWin.hpp"
#include "MetroidPrime/CGameStateManager.hpp"
#include "MetroidPrime/RProductionFlags.hpp"

CMainFlow::CMainFlow(const rstl::ncrc_ptr< CGameStateManager >& gameState, COsContext& context)
: CIOWin(rstl::string_l("MainFlow")), mGameState(gameState), mContext(context) {}

CMainFlow::~CMainFlow() {}

CIOWin::EMessageResult CMainFlow::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                            CIOWinUtils& utils) {
  switch (message.GetType()) {
  case kAM_QuitGameplay:
    mQuitGameplay = NArchMsg::GetParm_QuitGameplay(message);
    break;
  case kAM_TimerTick: {
    const CArchMsgParmTimerTick tick = NArchMsg::GetParm_TimerTick(message);
    Update(tick.mDeltaTime, queue);
    break;
  }
  default:
    break;
  }
  return CIOWin::OnMessage(message, queue, utils);
}

void CMainFlow::Update(float, CArchitectureQueue& queue) {
  if (CGamePreloadIOWin::ArePreloadsLoaded()) {
    BeginGame(queue);
  }
}

void CMainFlow::BeginGame(CArchitectureQueue& queue) {
  // The names of the values are guesses.
  enum EMode { kM_Load, kM_LoadSave, kM_FrontEnd };
  CGameState::SInitialState initialState = mGameState->GameState().GetInitialState();
  CGameLoaderIOWin::TLoaderOptions options;
  EMode mode = kM_FrontEnd;
  if (mQuitGameplay.valid()) {
    switch (int(mQuitGameplay->GetQuitGameplayType())) {
    case 0:
      initialState = CGameState::SInitialState(mGameState->GameState().GetSavePointId());
      options = CGameLoaderIOWin::TLoaderOptions(1 << CGameLoaderIOWin::kLO_NewGame);
      mode = kM_Load;
      break;
    case 1:
      mode = kM_Load;
      break;
    case 2:
      initialState = mQuitGameplay->GetInitialState();
      // The places for saves are 0 to 2.
      mode = uint(initialState.mSaveId) > 2 ? kM_FrontEnd : kM_LoadSave;
      break;
    case 3: {
      CGameState& state = mGameState->GameState();
      rstl::auto_ptr< CGameState > reset =
          CGameState::ResetGameState(state, state.GetInitialState(), CGameState::kFPD_No);
      mGameState->AssignNewGameState(reset);
      break;
    }
    default:
      break;
    }
    mQuitGameplay.clear();
  }
  if (mode == kM_FrontEnd) {
    mGameState->GameState().UniverseState().ResetUniverseState();
    initialState = SetupFrontEndMode();
  }
  queue.Push(NArchMsg::CreateMsg_CreateIOWin(
      IOWinPriorities::EIOWinMsgPriority(15), IOWinPriorities::EIOWinDrawPriority(3),
      rstl::make_ncrc_ptr< CGameLoaderIOWin >(mGameState, options, initialState)));
}

CGameState::SInitialState CMainFlow::SetupFrontEndMode() {
  if (CLoadingScreenIOWin* const screen = CLoadingScreenIOWin::Instance()) {
    screen->FadeIn(CLoadingScreenIOWin::kSB_Yes);
  }
  CObjectId id = RProductionFlags::gProductionFrontEndId;
  if (id == CObjectId::Invalid()) {
    id = CGameGlobalObjects::FrontEndId();
  }
  return CGameState::SInitialState(id);
}
