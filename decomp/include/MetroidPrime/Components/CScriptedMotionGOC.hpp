#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CMotionTrack.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NScriptedMotion.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
struct SLdrScriptedMotionDirectionActionPayload;
struct SLdrScriptedMotionDirectionActionPayloadWithTag;
struct SLdrScriptedMotionTimestampActionPayload;
struct SLdrScriptedMotionTimestampActionPayloadWithTag;

class CDataEnumValue;
struct SLdrIScriptedMotionTimestamp;

class CScriptedMotionGOC : public CGameObjectComponent {
public:
  enum ERegisterOption { kERO_Fresh, kERO_KeepOld }; // names of the values are guesses

  COMPONENT_CASTS(CScriptedMotionGOC);

  CScriptedMotionGOC(SGOComponentInfo& info);
  ~CScriptedMotionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Track_SetDirection(CStateManager& mgr, const CScriptMsg& msg, const SLdrScriptedMotionDirectionActionPayloadWithTag& payload);
  void OnAction_Overall_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Overall_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrScriptedMotionTimestampActionPayload& payload);
  void OnAction_Control_Stop(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Overall_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Track_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrScriptedMotionTimestampActionPayloadWithTag& payload);
  void OnAction_Control_Reset(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Overall_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Control_Start(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Track_Stop(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Control_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Track_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Overall_SetDirection(CStateManager& mgr, const CScriptMsg& msg, const SLdrScriptedMotionDirectionActionPayload& payload);
  void OnAction_Control_SetDirection(CStateManager& mgr, const CScriptMsg& msg, const SLdrScriptedMotionDirectionActionPayloadWithTag& payload);
  void OnAction_Track_Reset(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Control_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrScriptedMotionTimestampActionPayloadWithTag& payload);
  void OnAction_Overall_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Track_Start(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);

  void Think(CStateManager& mgr, float dt);

  void ManageThinkHandle();
  bool OverallStart(CStateManager& mgr, NScriptedMotion::EDriveType driveType);
  rstl::optional_object< NScriptedMotion::EDirection > GetDirection() const;
  bool IsMoving() const;
  bool OverallStop(CStateManager& mgr, NScriptedMotion::EDriveType driveType);
  bool OverallReset(CStateManager& mgr);
  NScriptedMotion::STimingData GetInitialTimingData(CStateManager& mgr);
  bool OverallSetDirection(CStateManager& mgr, NScriptedMotion::EDirection direction);
  bool OverallReverseDirection(CStateManager& mgr);
  bool OverallSetTime(CStateManager& mgr, float time);
  float GetCurrentTime() const;
  NScriptedMotion::SActionResult TrackStart(CStateManager& mgr, const CDataEnumValue& tag, NScriptedMotion::EDriveType driveType);
  NScriptedMotion::SActionResult TrackStop(CStateManager& mgr, const CDataEnumValue& tag, NScriptedMotion::EDriveType driveType);
  NScriptedMotion::SActionResult TrackReset(CStateManager& mgr, const CDataEnumValue& tag);
  NScriptedMotion::SActionResult TrackSetDirection(CStateManager& mgr, const CDataEnumValue& tag, NScriptedMotion::EDirection direction);
  NScriptedMotion::SActionResult TrackReverseDirection(CStateManager& mgr, const CDataEnumValue& tag);
  NScriptedMotion::SActionResult TrackSetTime(CStateManager& mgr, const CDataEnumValue& tag, const SLdrIScriptedMotionTimestamp& timestamp);
  NScriptedMotion::SActionResult ControlStart(CStateManager& mgr, const CDataEnumValue& tag, NScriptedMotion::EDriveType driveType);
  NScriptedMotion::SActionResult ControlStop(CStateManager& mgr, const CDataEnumValue& tag, NScriptedMotion::EDriveType driveType);
  NScriptedMotion::SActionResult ControlReset(CStateManager& mgr, const CDataEnumValue& tag);
  NScriptedMotion::SActionResult ControlSetDirection(CStateManager& mgr, const CDataEnumValue& tag, NScriptedMotion::EDirection direction);
  NScriptedMotion::SActionResult ControlReverseDirection(CStateManager& mgr, const CDataEnumValue& tag);
  NScriptedMotion::SActionResult ControlSetTime(CStateManager& mgr, const CDataEnumValue& tag, const SLdrIScriptedMotionTimestamp& timestamp);
  bool IsSelfDriven() const;
  float GetEffectiveDuration() const;
  float GetAbsoluteDuration() const;
  void HookUpThink(CStateManager& mgr);
  void RefreshMotionTracks();
  void RegisterMovedObjects(CStateManager& mgr, ERegisterOption option);
  void Tick(NScriptedMotion::IContext& context, float dt);
  void UpdateAndApplyMotion(CStateManager& mgr, NScriptedMotion::IContext& context, NScriptedMotion::CMovedObject& object);
  void PostUpdate(CStateManager& mgr, NScriptedMotion::IContext& context);
  void RegisterMovedObject(CStateManager& mgr, ERegisterOption option, rstl::vector< NScriptedMotion::CMovedObject >& old, const TUniqueId& id);

private:
  TFrameSignal::slot mThinkSlot;
  TFrameSignal mThinkSignal; // for motions that go on right after this one
  rstl::vector< rstl::auto_ptr< NScriptedMotion::CMotionTrack > > mTracks;
  rstl::vector< NScriptedMotion::CMovedObject > mMovedObjects;
  float mPreviousTime;
  bool mDrivenByParent;
};
CHECK_SIZEOF(CScriptedMotionGOC, 0x1c0);
