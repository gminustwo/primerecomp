#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/CBuddyState.hpp"
#include "MetroidPrime/CGameFlowRequests.hpp"
#include "MetroidPrime/CGraphicalTransitionState.hpp"
#include "MetroidPrime/CHUDState.hpp"
#include "MetroidPrime/CPlayerInstanceStateMPT.hpp"
#include "MetroidPrime/CUIProxyRequests.hpp"
#include "MetroidPrime/NBlackboard.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CPlayerState;
class CStateManager;

namespace NGameInstanceState {
// The names are guesses.
enum EQuitReason : int {
  kQR_None = -1,
  kQR_Unknown0,
  kQR_LoadLastSave,
  kQR_Unknown2,
  kQR_Unknown3,
  kQR_Unknown4,
  kQR_Unknown5,
  kQR_FadeOut,
  kQR_FadeOutPicture, // the sound stays
};
class IPlayerInstanceState;
}

// What the game keeps for the ones that draw. Only what the cameras use; the names of the fields
// are guesses.
class CGameInstanceState {
public:
  struct SGameCameraState {
    CTransform4f mTransform;
    float mVerticalFov; // in degrees, as the other one
    bool mInCinematic;

    inline SGameCameraState() : mTransform(CTransform4f::skIdentity), mVerticalFov(0.f), mInCinematic(false) {}
  };

  typedef NGameInstanceState::SHUDCameraState SHUDCameraState;

  explicit CGameInstanceState(const rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState >& player);
  ~CGameInstanceState();

  SGameCameraState& GameCameraState(const CStateManager& mgr);
  NGameFlow::EGameFlowState& GameFlowState(const CStateManager& mgr);
  NGameInstanceState::CHUDState& HUDState(const CStateManager& mgr);
  NGameInstanceState::CGraphicalTransitionState& GraphicalTransitionState(const CStateManager& mgr);
  NGameInstanceState::IPlayerInstanceState* PlayerInstanceStateInterface(const CStateManager& mgr);
  void QuitGame(NGameInstanceState::EQuitReason reason);
  bool GetWantsToQuit() const;
  NGameInstanceState::EQuitReason GetQuitReason() const;
  void CheckStateManagerTypeForWriteAccess(const CStateManager& mgr) const; // does nothing

  inline const SGameCameraState& GetGameCameraState() const { return mGameCamera; }
  inline const SHUDCameraState& GetHUDCameraState() const { return mHUD.GetCamera(); }
  inline const NGameInstanceState::CHUDState& GetHUDState() const { return mHUD; }
  inline NGameInstanceState::CPauseState& PauseState() { return mPauseState; }
  inline const NGameInstanceState::CPauseState& GetPauseState() const { return mPauseState; }
  inline const NGameInstanceState::CGraphicalTransitionState& GetTransitionState() const { return mTransitions; }
  inline NGameFlow::EGameFlowState GetGameFlowState() const { return mGameFlowState; }
  // The name is a guess.
  inline const CPlayerInstanceStateMPT* GetPlayerState() const {
    return static_cast< const CPlayerInstanceStateMPT* >(mPlayerState.get());
  }
  inline NGameInstanceState::CGraphicalTransitionRequests& TransitionRequests() { return mTransitionRequests; }
  inline NGameInstanceState::CGameFlowRequests& GameFlowRequests() { return mGameFlowRequests; }
  inline NGameInstanceState::CUIProxyRequests& UIProxyRequests() { return mUIProxyRequests; }
  CAITaskManager& AITaskMgr(const CStateManager& mgr);
  inline NBlackboard::SBlackboardContainer& Blackboards() { return mBlackboards; } // the name is a guess
  inline const NBlackboard::SBlackboardContainer& GetBlackboards() const { return mBlackboards; } // as well

private:
  SGameCameraState mGameCamera;
  NGameFlow::EGameFlowState mGameFlowState;
  NGameInstanceState::CHUDState mHUD;
  NGameInstanceState::CPauseState mPauseState;
  NGameInstanceState::CBuddyState mBuddies;
  rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState > mPlayerState; // null when there is none
  NGameInstanceState::CGraphicalTransitionState mTransitions;
  NGameInstanceState::CGraphicalTransitionRequests mTransitionRequests;
  NGameInstanceState::CGameFlowRequests mGameFlowRequests;
  NGameInstanceState::CUIProxyRequests mUIProxyRequests;
  CAITaskManager mAITaskManager;
  NBlackboard::SBlackboardContainer mBlackboards;
  NGameInstanceState::EQuitReason mQuitReason;

  friend struct SGameInstanceStateLayout;
};

struct SGameInstanceStateLayout {
  CHECK_OFFSETOF(CGameInstanceState, mHUD, 0x40);
  CHECK_OFFSETOF(CGameInstanceState, mPauseState, 0x120);
  CHECK_OFFSETOF(CGameInstanceState, mTransitions, 0x160);
  CHECK_OFFSETOF(CGameInstanceState, mTransitionRequests, 0x198);
  CHECK_OFFSETOF(CGameInstanceState, mGameFlowRequests, 0x1d0);
  CHECK_OFFSETOF(CGameInstanceState, mUIProxyRequests, 0x210);
  CHECK_OFFSETOF(CGameInstanceState, mPlayerState, 0x150);
  CHECK_OFFSETOF(CGameInstanceState, mAITaskManager, 0x270);
  CHECK_OFFSETOF(CGameInstanceState, mBlackboards, 0x310);
  CHECK_OFFSETOF(CGameInstanceState, mQuitReason, 0x3d0);
  CHECK_SIZEOF(CGameInstanceState, 0x3d8);
};
