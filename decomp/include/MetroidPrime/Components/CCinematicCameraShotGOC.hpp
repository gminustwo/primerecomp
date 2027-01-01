#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A shot of a cinematic: the camera hint it is linked to makes its camera.
class CCinematicCameraShotGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCinematicCameraShotGOC);

  CCinematicCameraShotGOC(SGOComponentInfo& info);
  ~CCinematicCameraShotGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayShot(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceComplete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RestartShot(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptAction GetPlayShotAction();
  static NScriptMsg::EScriptAction GetRestartShotAction();
  static NScriptMsg::EScriptAction GetForceCompleteAction();

  void Think(CStateManager& mgr, float dt);
  bool TryGetRemainingCinematicTime(const CStateManager& mgr, float& time) const;

private:
  void CameraStateCallback(CStateManager& mgr, NCameraData::ENotifyCameraState state, const TUniqueId cameraId);
  void PlayShot(CStateManager& mgr, NScriptMsg::SOriginator originator, NScriptMsg::EScriptAction action);
  void NotifyCameraCreated(CStateManager& mgr, TUniqueId cameraId);
  void GetCinematicActorIds(const CStateManager& mgr, rstl::vector< TUniqueId >& ids) const;
  void NotifyCameraActive(CStateManager& mgr, TUniqueId cameraId);
  void NotifyCameraInactive(CStateManager& mgr);
  void ShotOver(CStateManager& mgr);
  void NotifyCinematicCompleted(CStateManager& mgr);
  void ClearOutroTimer();
  void NotifyCinematicSkipped(CStateManager& mgr);

  // The names of these are guesses.
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< ISlot > mCameraStateSlot;
  TUniqueId mCinematicId;
  TUniqueId mCameraHintId; // while it plays
  float mOutroTimer;       // until the transition at the end has to start
};
CHECK_SIZEOF(CCinematicCameraShotGOC, 0xc0);
