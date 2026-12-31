#include "MetroidPrime/CGameInstanceState.hpp"

CGameInstanceState::CGameInstanceState(const rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState >& player)
: mGameFlowState(NGameFlow::EGameFlowState(-1))
, mPlayerState(player)
, mQuitReason(NGameInstanceState::kQR_None) {}

CGameInstanceState::~CGameInstanceState() {}

CGameInstanceState::SGameCameraState& CGameInstanceState::GameCameraState(const CStateManager&) { return mGameCamera; }

NGameFlow::EGameFlowState& CGameInstanceState::GameFlowState(const CStateManager&) { return mGameFlowState; }

NGameInstanceState::CHUDState& CGameInstanceState::HUDState(const CStateManager&) { return mHUD; }

NGameInstanceState::IPlayerInstanceState* CGameInstanceState::PlayerInstanceStateInterface(const CStateManager&) {
  return mPlayerState.get();
}

NGameInstanceState::CGraphicalTransitionState&
CGameInstanceState::GraphicalTransitionState(const CStateManager&) {
  return mTransitions;
}

CAITaskManager& CGameInstanceState::AITaskMgr(const CStateManager&) { return mAITaskManager; }

void CGameInstanceState::QuitGame(NGameInstanceState::EQuitReason reason) { mQuitReason = reason; }

bool CGameInstanceState::GetWantsToQuit() const { return mQuitReason != NGameInstanceState::kQR_None; }

NGameInstanceState::EQuitReason CGameInstanceState::GetQuitReason() const { return mQuitReason; }

void CGameInstanceState::CheckStateManagerTypeForWriteAccess(const CStateManager&) const {}
