#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningManagerGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CAutoVarFSM.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorAutoVarFunction.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerData.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonPositioningData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLocomotionModeControl.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositioning.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/ICreaturePositionLogic.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CPathFindGOC;
class CVector3f;
class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CCreatureNavigateBehaviorGOC;
class CCreaturePositioningManagerGOC;
class CCreatureTargetingGOC;
class CDataEnumValue;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CSteeringGOC;
struct SLdrCreaturePositioning;
struct SLdrDataEnumValueActionPayload;
struct SLdrIntActionPayload;

class CCreaturePositioningGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreaturePositioningGOC);

  CCreaturePositioningGOC(SGOComponentInfo& info);
  ~CCreaturePositioningGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryPositionLogic(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  TUniqueId GetTargetId(const CStateManager& mgr) const;
  const CPathFindGOC* GetPathFindGOC(const CStateManager& mgr) const;
  bool IsPositionReserved(const CStateManager& mgr, const CVector3f& position, float radius) const;
  bool ReservePosition(const CStateManager& mgr, const CVector3f& position, float radius);
  void ForceReservePosition(const CStateManager& mgr, const CVector3f& position);
  void ForceReservePosition(const CStateManager& mgr, const CVector3f& position, float radius);
  void FreePosition(const CStateManager& mgr, const CVector3f& position);
  void SetDesiredPosition(CStateManager& mgr, const CVector3f& position);
  const rstl::optional_object< CVector3f > GetWaypointPosition() const;

  // The game inlines these; the names are guesses.
  inline TUniqueId GetAnchorPointId() const { return mAnchorPointId; }
  inline float GetTimeAtPosition() const { return mTimeAtPosition; } // 0 when it isn't there
  inline const SLdrCreaturePositioning& GetProperties() const {
    return *static_cast< const SLdrCreaturePositioning* >(mProperties.get());
  }
  void OnAction_SetPositionLogic(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_SetPositionLogicAndQuery(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrIntActionPayload& payload);
  void OnAction_SetPositionLogicId(CStateManager& mgr, const CScriptMsg& msg,
                                   const SLdrDataEnumValueActionPayload& payload);
  void OnAction_SetPositionLogicIdAndQuery(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload);
  rstl::ncrc_ptr< ICreaturePositionLogic > GetCurrentLogic() const;

  void ChooseTimeAtPositionLimit();

  void ClearPositioningLogic(CStateManager& mgr);

  bool HasDesiredPosition() const;

  float DistanceSquaredTo(const CVector3f& position) const;
  bool CacheRequiredComponents(const CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void UpdateThinkHandles(CStateManager& mgr);
  bool HasPositioningComponent(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldNavigateToTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HeightAdjustmentNeeded(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HeightAdjustmentNeeded(const CStateManager& mgr) const;
  bool IsCurrentPositionLogic(CStateManager& mgr, const CFSMProperties& properties) const;
  void UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInitialLocomotionMode(CStateManager& mgr);
  void UpdateLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateLocomotionMode(CStateManager& mgr);
  void ChangePositioningLogic(CStateManager& mgr, const CFSMProperties& properties, float dt);
  bool ChangePositioningLogic(CStateManager& mgr, int logic);
  bool ChangePositioningLogic(CStateManager& mgr, const CDataEnumValue& logicType);
  void ForceUpdatePositionLogic(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ForceUpdatePositionLogic(CStateManager& mgr, float dt);
  const rstl::optional_object< CVector3f > GetDesiredPosition() const;
  const CCreatureTargetingGOC* GetTargetingGOC(const CStateManager& mgr) const;
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  bool RestoreDefaultPositioningLogic(CStateManager& mgr);
  void SuspendThink(CStateManager& mgr, bool suspend);
  void UpdateTimeAtPosition(const CStateManager& mgr, float dt);
  const CCreaturePositioningManagerGOC* GetPositioningManagerGOC(const CStateManager& mgr) const;
  bool ReservePosition(const CStateManager& mgr, const CVector3f& position);
  bool FindReservationForOwner(const CStateManager& mgr, CCreaturePositioningManagerGOC::SReservedPosition& out) const;
  void ChangePositioningLogic_Internal(CStateManager& mgr, int logic);
  void AdjustTeamPosHeight(CVector3f& position, const CStateManager& mgr) const;
  const CCreatureNavigateBehaviorGOC* GetNavigationBehavior(const CStateManager& mgr) const;
  const CSteeringGOC* GetSteeringGOC(const CStateManager& mgr) const;
  const CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  bool WillRequireTurnToFaceTargetAtDest(const CStateManager& mgr, const CVector3f& position) const;
  inline const rstl::vector< rstl::ncrc_ptr< ICreaturePositionLogic > >& GetPositionLogics() const { return mPositionLogics; }

private:
  TFrameSignal::slot mThinkSlot;
  rstl::vector< rstl::ncrc_ptr< ICreaturePositionLogic > > mPositionLogics;
  TUniqueId mAnimationControllerId;
  TUniqueId mNavigateBehaviorId;
  TUniqueId mPathFindId;
  TUniqueId mPositioningManagerId;
  TUniqueId mTargetingId;
  TUniqueId mAnchorPointId;
  TUniqueId mSteeringId;
  int mCurrentLogic;
  rstl::optional_object< CVector3f > mNavigationTarget;
  TFunctorR< const TUniqueId > mGetTargetId;
  float mTimeAtPosition;
  float mTimeAwayFromPosition;
  float mArrivalDistanceSquared;
  float mTimeAtPositionLimit;
  float mTimeWithoutValidPosition;
  float mTimeSinceLogicChange;
  bool mThinkSuspended;
};
CHECK_SIZEOF(CCreaturePositioningGOC, 0x100);
