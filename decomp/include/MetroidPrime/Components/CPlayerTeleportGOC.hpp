#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CPlayerTeleportGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlayerTeleportGOC);

  CPlayerTeleportGOC(SGOComponentInfo& info);
  ~CPlayerTeleportGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_NotifyTeleportIntent(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyRespawnAudioSettingsRemoved(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyRespawnAudioSettingsApplied(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void SetSpawnSequence(CStateManager& mgr, bool in);

  void PlayerFreeze(CStateManager& mgr);

  void PlayerUnfreeze(CStateManager& mgr);

  void CameraFreeze(CStateManager& mgr);

  void CameraUnfreeze(CStateManager& mgr);

private:
  // The names are guesses.
  enum ETeleportState { kTS_Idle, kTS_WaitForAudio, kTS_FadeOut, kTS_Spawn, kTS_FadeIn, kTS_Wait };

  // The game inlines these.
  inline void AudioFreeze();
  inline void AudioUnfreeze();
  inline void PauseFreeze(CStateManager& mgr);
  inline void PauseUnfreeze(CStateManager& mgr);

  TFrameSignal::slot mThinkSlot;
  ETeleportState mState;
  float mTimeInState;
  float mFadeTime;
  TUniqueId mSpawnPoint;
  bool mPlayerFrozen;
  bool mCameraFrozen;
  bool mAudioFrozen;
  bool mPauseHeld;
  bool mTeleportRequested;
  bool mAudioSettingsApplied;
  bool mAudioSettingsRemoved;
  bool mInSpawnSequence;
};
CHECK_SIZEOF(CPlayerTeleportGOC, 0xc0);
