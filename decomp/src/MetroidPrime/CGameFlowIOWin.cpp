#include "MetroidPrime/CGameFlowIOWin.hpp"

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CFadeAndResetIOWin.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameFlowRequests.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CLoadingScreenIOWin.hpp"
#include "MetroidPrime/CSaveGameManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/RProductionFlags.hpp"
#include "rstl/string.hpp"

CGameFlowIOWin::CGameFlowIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState,
                               const rstl::strong_ptr< CStateManager >& mgr)
: CStateManagerIOWin(rstl::string_l("GameFlowIOWin"), gameState, mgr, kMR_Normal), mQuitting(false) {}

CGameFlowIOWin::~CGameFlowIOWin() {}

CIOWin::EMessageResult CGameFlowIOWin::QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType type,
                                                    CArchitectureQueue& queue) {
  CGameInstanceState& instance = *GameState().GameInstanceState();
  if (instance.GetQuitReason() == NGameInstanceState::kQR_None) {
    instance.QuitGame(NGameInstanceState::kQR_Unknown0);
  }
  return CStateManagerIOWin::QuitGameplay(type, queue);
}

CIOWin::EMessageResult CGameFlowIOWin::PrepareForShutdown(CArchitectureQueue& queue) {
  CGameInstanceState& instance = *GameState().GameInstanceState();
  if (instance.GetQuitReason() == NGameInstanceState::kQR_None) {
    instance.QuitGame(NGameInstanceState::kQR_Unknown0);
  }
  return CStateManagerIOWin::PrepareForShutdown(queue);
}

CIOWin::EMessageResult CGameFlowIOWin::FrameEnd(CArchitectureQueue& queue) {
  ProcessGameFlowMessageAndEvents(queue);
  CheckForQuit(queue);
  return CStateManagerIOWin::FrameEnd(queue);
}

void CGameFlowIOWin::ProcessGameFlowMessageAndEvents(CArchitectureQueue& queue) {
  CStateManager* const mgr = mStateManager.get();
  if (mgr == nullptr) {
    return;
  }
  const NGameFlow::EGameFlowMessages message =
      mgr->GameInstanceState()->GameFlowRequests().PopGameFlowMessage(*mStateManager);
  if (message != NGameFlow::kGFM_None) {
    queue.Push(NArchMsg::CreateMsg_GameFlowMessage(message));
  }
  while (true) {
    const NGameFlow::EGameFlowEvents event =
        mgr->GameInstanceState()->GameFlowRequests().PopGameFlowEvent(*mStateManager);
    if (event == NGameFlow::kGFE_None) {
      break;
    }
    queue.Push(NArchMsg::CreateMsg_GameFlowEvent(event));
  }
}

static inline void PushFade(CArchitectureQueue& queue, CArchMsgParmQuitGameplay::EQuitGameplayType type,
                            CFadeAndResetIOWin::EFadeAudio fadeAudio) {
  rstl::ncrc_ptr< CIOWin > win(rstl::make_ncrc_ptr< CFadeAndResetIOWin >(type, fadeAudio));
  queue.Push(NArchMsg::CreateMsg_CreateIOWin(IOWinPriorities::EIOWinMsgPriority(9),
                                             IOWinPriorities::EIOWinDrawPriority(13), win));
}

void CGameFlowIOWin::CheckForQuit(CArchitectureQueue& queue) {
  const CGameState& state = GetGameState();
  const CGameInstanceState& instance = *state.GameInstanceState();
  if (!instance.GetWantsToQuit()) {
    return;
  }
  switch (instance.GetQuitReason()) {
  case NGameInstanceState::kQR_Unknown0:
    break;
  case NGameInstanceState::kQR_LoadLastSave: {
    const SSaveInfo save = {state.GetSystemState().GetCurrentSaveGameSlot()};
    const CGameState::SInitialState initialState(state.GetSavePointId(), save);
    queue.Push(NArchMsg::CreateMsg_QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType(2), initialState));
    if (CLoadingScreenIOWin* const loading = CLoadingScreenIOWin::Instance()) {
      loading->FadeIn(CLoadingScreenIOWin::kSB_Yes);
    }
    break;
  }
  case NGameInstanceState::kQR_Unknown2:
  case NGameInstanceState::kQR_Unknown3:
  case NGameInstanceState::kQR_Unknown4:
  case NGameInstanceState::kQR_Unknown5:
    if (!mQuitting) {
      PushFade(queue, CArchMsgParmQuitGameplay::EQuitGameplayType(RProductionFlags::gResetGameOnQuit ? 0 : 3),
               CFadeAndResetIOWin::kFA_Yes);
      mQuitting = true;
    }
    break;
  case NGameInstanceState::kQR_FadeOut:
    PushFade(queue, CArchMsgParmQuitGameplay::EQuitGameplayType(1), CFadeAndResetIOWin::kFA_Yes);
    mQuitting = true;
    break;
  case NGameInstanceState::kQR_FadeOutPicture:
    PushFade(queue, CArchMsgParmQuitGameplay::EQuitGameplayType(1), CFadeAndResetIOWin::kFA_No);
    mQuitting = true;
    break;
  default:
    queue.Push(NArchMsg::CreateMsg_QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType(1)));
    break;
  }
}

bool CGameFlowIOWin::ShouldProcessFrame() const { return CStateManagerIOWin::ShouldProcessFrame() && !mQuitting; }

bool CGameFlowIOWin::ShouldProcessSimulationTick() const {
  if (!CStateManagerIOWin::ShouldProcessSimulationTick()) {
    return false;
  }
  const CStateManager& mgr = *mStateManager;
  return mgr.AreaManager()->GetCurrentAreaAssetId() != NGameArea::GetGlobalAreaAssetId(mgr.GetType());
}
