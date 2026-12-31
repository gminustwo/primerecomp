#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraHint.hpp"
#include "types.h"

// Says which camera the game is to use while the hint holds, and makes that camera.
class CCameraHintGOC : public IGameHintGOC {
public:
  enum EComparisonObject {
    kCO_Position, // names are guesses
    kCO_Orientation,
  };
  typedef TSignalR< void, CStateManager&, NCameraData::ENotifyCameraState, const TUniqueId >
      TCameraStateSignal;

  COMPONENT_CASTS(CCameraHintGOC);

  CCameraHintGOC(SGOComponentInfo& info);
  ~CCameraHintGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  const SLdrGameHintData& GetHintData() const override;

  void OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryCameraState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleMirroredAnimation(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayResetSound(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetCamera(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptAction GetOnRequestAction();
  static NScriptMsg::EScriptAction GetOffRequestAction();
  static NScriptMsg::EScriptAction GetResetRequestAction();
  static NScriptMsg::EScriptAction GetPlayResetSoundAction();
  static NScriptMsg::EScriptLink GetPreventTargetTriggerLink();
  static NScriptMsg::EScriptLink GetAdditiveFOVLink();
  static NScriptMsg::EScriptLink GetProxyLink();

  void VerifyScriptData(const CStateManager& mgr);
  void CreateAsDefaultCamera(CStateManager& mgr);
  TUniqueId CreateCameraFromHint(CStateManager& mgr);
  void DeleteGameCamera(CStateManager& mgr);
  void RemoveCameraHint(CStateManager& mgr, TUniqueId originator);
  TUniqueId GetAudioListenerId(const CStateManager& mgr);
  void NotifyCameraState(CStateManager& mgr, NCameraData::ENotifyCameraState state);
  rstl::single_ptr< ISlot > ConnectToCameraStateNotifications(
      const TFunctorR< void, CStateManager&, NCameraData::ENotifyCameraState, const TUniqueId >& callback);
  void GetCustomInterpolations(const CStateManager& mgr, rstl::vector< TUniqueId >& ids) const;
  bool IsLinkedPrimaryTarget(const CStateManager& mgr, TUniqueId id) const;
  bool IsLinkedSecondaryTarget(const CStateManager& mgr, TUniqueId id) const;
  TUniqueId GetComparisonObject(const CStateManager& mgr, EComparisonObject object) const;
  void SetPreviouslyViewed(CStateManager& mgr);

  // The game inlines these; the names are guesses.
  inline TUniqueId GetCameraId() const { return mCameraId; }
  inline TUniqueId GetTargetId() const { return mTargetId; }

  // The game inlines this; the name is a guess.
  inline const SLdrCameraHint& GetData() const { return Properties< SLdrCameraHint >(); }

private:
  TUniqueId mCameraId;
  TUniqueId mTargetId; // the camera's target, if the hint is linked to one
  TCameraStateSignal mCameraStateSignal;
  bool mTargetsCreated;
  bool mMirroredAnimation; // guess
};
CHECK_SIZEOF(CCameraHintGOC, 0x80);
