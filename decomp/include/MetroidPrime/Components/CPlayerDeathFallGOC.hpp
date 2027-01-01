#pragma once

#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CPlayerDeathFallGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlayerDeathFallGOC);

  CPlayerDeathFallGOC(SGOComponentInfo& info);
  ~CPlayerDeathFallGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_NotifyOfPlayerDeathFall(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyRespawnAudioSettingsRemoved(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyRespawnAudioSettingsApplied(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  // Called for as long as the result lives.
  rstl::single_ptr< ISlot > ConnectPlayerDeathFallRespawn(TFunctorR< void, CStateManager&, const CVector3f& > callback);
  void PlayerFreeze(CStateManager& mgr);

  void PlayerUnfreeze(CStateManager& mgr);

  void CameraFreeze(CStateManager& mgr);

  void CameraUnfreeze(CStateManager& mgr);

private:
  // The names are guesses.
  enum EState { kS_None, kS_Falling, kS_Covering, kS_Spawning, kS_Uncovering, kS_Uncovered };

  inline void SetState(EState state) {
    mState = state;
    mTime = 0.f;
  }

  TFrameSignal::slot mThinkSlot;
  TSignalR< void, CStateManager&, const CVector3f& > mRespawn;
  EState mState;
  float mTime;
  float mTimeLeft;
  CGuid mSpawnPoint;
  bool mPlayerFrozen;
  bool mCameraFrozen;
  bool mListenerFrozen;
  bool mPauseHeld;
  bool mWantsStart;
  bool mAudioSettingsApplied;
  bool mAudioSettingsRemoved;
};
CHECK_SIZEOF(CPlayerDeathFallGOC, 0x100);
