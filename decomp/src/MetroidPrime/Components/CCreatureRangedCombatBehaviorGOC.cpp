#include "MetroidPrime/Components/CCreatureRangedCombatBehaviorGOC.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CLineOfSightGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NAI.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureRangedCombatBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "float.h"

static inline float DistanceSquaredOnGround(const CVector3f& a, const CVector3f& b) {
  const float x = a.GetX() - b.GetX();
  const float z = a.GetZ() - b.GetZ();
  return x * x + z * z;
}

static inline bool Differ(const rstl::optional_object< CVector3f >& a, const rstl::optional_object< CVector3f >& b) {
  return a.valid() != b.valid() ||
         (a.valid() && (a->GetX() != b->GetX() || a->GetY() != b->GetY() || a->GetZ() != b->GetZ()));
}

COMPONENT_CASTS_SOURCE(CCreatureRangedCombatBehaviorGOC, 0x834cf41d)

COMPONENT_TYPE_SOURCE(CCreatureRangedCombatBehaviorGOC, 0x834cf41d)

void CCreatureRangedCombatBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x25d86f5e:
    OnAction_DisableAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xfea962cd:
    OnAction_EnableAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

void CCreatureRangedCombatBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CCreatureRangedCombatBehaviorGOC::OnAction_EnableAction(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
      if (action->GetCommonActionData().mAction == payload.mValue) {
        action->SetActionEnabled(true);
      }
    }
  }
}

void CCreatureRangedCombatBehaviorGOC::OnAction_DisableAction(CStateManager& mgr, const CScriptMsg& msg,
                                                              const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
      if (action->GetCommonActionData().mAction == payload.mValue) {
        action->SetActionEnabled(false);
      }
    }
  }
}

CCreatureRangedCombatBehaviorGOC::CCreatureRangedCombatBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureRangedCombatBehaviorGOC::Think)
, mFSMControllerId(kInvalidUniqueId)
, mCreatureTargetingId(kInvalidUniqueId)
, mCreatureDeployActionBehaviorId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mCreatureTurnBehaviorId(kInvalidUniqueId)
, mCreatureNavigateBehaviorId(kInvalidUniqueId)
, mSteeringId(kInvalidUniqueId)
, mLineOfSightId(kInvalidUniqueId)
, mCreaturePositioningId(kInvalidUniqueId)
, mActionSelector(ICreatureActionSelector::BuildFromScriptData(
      InterfaceOf< SLdrICreatureActionSelector >(Properties< SLdrCreatureRangedCombatBehavior >().x30_)))
, mLocomotionTime(FLT_MAX)
, mNavigationTargetId(kInvalidUniqueId)
, mInRangedCombat(false) {
  const SLdrCreatureRangedCombatBehavior& properties = Properties< SLdrCreatureRangedCombatBehavior >();
  mActions.reserve(properties.x8_.size());
  for (const rstl::rc_ptr< SLdrICreatureAction >& action : properties.x8_) {
    rstl::auto_ptr< ICreatureAction > made = ICreatureAction::BuildFromScriptData(action);
    mActions.push_back(rstl::ncrc_ptr< ICreatureAction >(made.owns() ? made.release() : nullptr));
  }
}

void CCreatureRangedCombatBehaviorGOC::Think(CStateManager& mgr, const float dt) {
  mLocomotionTime += dt;
  if (ICreatureActionSelector* const selector = mActionSelector.get()) {
    selector->Update(dt);
  }
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action) {
      action->Update(mgr, dt);
    }
  }
}

CCreatureRangedCombatBehaviorGOC::~CCreatureRangedCombatBehaviorGOC() {}

void CCreatureRangedCombatBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mFSMControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_FSMController));
  mCreatureTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  mCreatureDeployActionBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  if (mFSMControllerId == kInvalidUniqueId || mCreatureTargetingId == kInvalidUniqueId ||
      mCreatureDeployActionBehaviorId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  mCreatureTurnBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTurnBehavior));
  mCreatureNavigateBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
  mLineOfSightId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_LineOfSight));
  mCreaturePositioningId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreaturePositioning));
  ConnectCreatureFunctors(mgr);
}

bool CCreatureRangedCombatBehaviorGOC::CacheRequiredComponents() {
  mFSMControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_FSMController));
  mCreatureTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  mCreatureDeployActionBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  return mFSMControllerId != kInvalidUniqueId && mCreatureTargetingId != kInvalidUniqueId &&
         mCreatureDeployActionBehaviorId != kInvalidUniqueId;
}

void CCreatureRangedCombatBehaviorGOC::CacheOptionalComponents() {
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  mCreatureTurnBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTurnBehavior));
  mCreatureNavigateBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
  mLineOfSightId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_LineOfSight));
  mCreaturePositioningId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreaturePositioning));
}

void CCreatureRangedCombatBehaviorGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureRangedCombatBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureRangedCombatBehaviorGOC::Reset});
  }
  const_cast< CCreatureTargetingGOC* >(GetCreatureTargetingGOC(mgr))
      ->ConnectOnTargetChanged({this, &CCreatureRangedCombatBehaviorGOC::HandleOnTargetChanged});
}

void CCreatureRangedCombatBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureRangedCombatBehaviorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  NCreatureAction::InitializeActionList(mgr, *EntityGOC(), mActions);
}

void CCreatureRangedCombatBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureRangedCombatBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mLocomotionTime = FLT_MAX;
  mNavigationTargetId = kInvalidUniqueId;
  mInRangedCombat = false;
  if (ICreatureActionSelector* const selector = mActionSelector.get()) {
    selector->Reset();
  }
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action) {
      action->Reset();
    }
  }
}

const rstl::optional_object< CVector3f >
CCreatureRangedCombatBehaviorGOC::GetTeamPosition(const CStateManager& mgr) const {
  if (const CCreaturePositioningGOC* const positioning = GetPositioningGOC(mgr)) {
    return positioning->GetWaypointPosition();
  }
  return rstl::optional_object< CVector3f >();
}

const CCreaturePositioningGOC* CCreatureRangedCombatBehaviorGOC::GetPositioningGOC(const CStateManager& mgr) const {
  return CCreaturePositioningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreaturePositioningId));
}

void CCreatureRangedCombatBehaviorGOC::AdjustTeamPosHeight(CVector3f& position, const CStateManager& mgr) const {
  if (const CPathFindGOC* const pathFind = GetPathFindGOC(mgr)) {
    pathFind->AdjustCreatureUp(mgr, position, GetCreatureTargetingGOC(mgr)->GetTargetEntityGOC(mgr),
                               rstl::optional_object< float >());
  }
}

const CPathFindGOC* CCreatureRangedCombatBehaviorGOC::GetPathFindGOC(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

const CCreatureTargetingGOC* CCreatureRangedCombatBehaviorGOC::GetCreatureTargetingGOC(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureTargetingId));
}

const CFSMControllerGOC* CCreatureRangedCombatBehaviorGOC::GetFSMControllerGOC(const CStateManager& mgr) const {
  return CFSMControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mFSMControllerId));
}

const CCreatureDeployActionBehaviorGOC*
CCreatureRangedCombatBehaviorGOC::GetCreatureDeployActionBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureDeployActionBehaviorGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mCreatureDeployActionBehaviorId));
}

const CCreatureTurnBehaviorGOC*
CCreatureRangedCombatBehaviorGOC::GetCreatureTurnBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureTurnBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureTurnBehaviorId));
}

const CCreatureNavigateBehaviorGOC*
CCreatureRangedCombatBehaviorGOC::GetCreatureNavigateBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mCreatureNavigateBehaviorId));
}

const CSteeringGOC* CCreatureRangedCombatBehaviorGOC::GetSteeringComponent(const CStateManager& mgr) const {
  return CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId));
}

const CLineOfSightGOC* CCreatureRangedCombatBehaviorGOC::GetLineOfSightGOC(const CStateManager& mgr) const {
  return CLineOfSightGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mLineOfSightId));
}

void CCreatureRangedCombatBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("HasRangedCombatBehavior"), {this, &CCreatureRangedCombatBehaviorGOC::HasRangedCombatBehavior}},
      {FSM_NAME("RangedCombat_ShouldNavigateBackToTarget"),
       {this, &CCreatureRangedCombatBehaviorGOC::ShouldNavigateBackToTarget}},
      {FSM_NAME("RangedCombat_HeightAdjustmentNeeded"),
       {this, &CCreatureRangedCombatBehaviorGOC::HeightAdjustmentNeeded}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("RangedCombat_TrySelectAttack"), {this, &CCreatureRangedCombatBehaviorGOC::TrySelectAttack}},
      {FSM_NAME("RangedCombat_UpdateNavigationTarget"),
       {this, &CCreatureRangedCombatBehaviorGOC::UpdateNavigationTarget}},
      {FSM_NAME("RangedCombat_SetInitialLocomotionMode"),
       {this, &CCreatureRangedCombatBehaviorGOC::SetInitialLocomotionMode}},
      {FSM_NAME("RangedCombat_UpdateLocomotionMode"), {this, &CCreatureRangedCombatBehaviorGOC::UpdateLocomotionMode}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("RangedCombat"), {this, &CCreatureRangedCombatBehaviorGOC::RangedCombat}},
      {FSM_NAME("RangedMeleeCombatStationary"), {this, &CCreatureRangedCombatBehaviorGOC::RangedCombat}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

void CCreatureRangedCombatBehaviorGOC::HandleOnTargetChanged(CStateManager& mgr, const TUniqueId id) {
  if (mInRangedCombat) {
    if (const CPathFindGOC* const pathFind = GetPathFindGOC(mgr)) {
      pathFind->GetSearch()->SetObstructionTarget(id);
    }
  }
}

bool CCreatureRangedCombatBehaviorGOC::HasRangedCombatBehavior(CStateManager& mgr,
                                                               const CFSMProperties& properties) const {
  return true;
}

bool CCreatureRangedCombatBehaviorGOC::ShouldNavigateBackToTarget(CStateManager& mgr,
                                                                  const CFSMProperties& properties) const {
  const CCreatureNavigateBehaviorGOC* const navigate = GetCreatureNavigateBehaviorGOC(mgr);
  if (navigate == nullptr || navigate->IsActive()) {
    return false;
  }
  const CEntityGOC* const target = GetCreatureTargetingGOC(mgr)->GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return false;
  }
  const float distanceSquared = GetDistanceToTargetSquaredNoUp(mgr);
  const rstl::optional_object< CVector3f > teamPosition = GetTeamPosition(mgr);
  const SLdrCreatureRangedCombatBehavior& data = Properties< SLdrCreatureRangedCombatBehavior >();
  if (distanceSquared > data.x44_ * data.x44_) {
    return true;
  }
  if (distanceSquared < data.x40_ * data.x40_) {
    if (teamPosition.valid() &&
        DistanceSquaredOnGround(target->Placement().mTranslation, *teamPosition) <= distanceSquared) {
      return false; // it would only get closer
    }
  } else {
    const CLineOfSightGOC* const lineOfSight = GetLineOfSightGOC(mgr);
    if (lineOfSight != nullptr && lineOfSight->GetTimeWithLineOfSight(target->GetUniqueId()) <= 0.f) {
      return true;
    }
  }
  if (teamPosition.valid() && DistanceSquaredOnGround(EntityGOC()->Placement().mTranslation, *teamPosition) > 1.f) {
    return true;
  }
  return HeightAdjustmentNeeded(mgr);
}

bool CCreatureRangedCombatBehaviorGOC::HeightAdjustmentNeeded(CStateManager& mgr,
                                                              const CFSMProperties& properties) const {
  return HeightAdjustmentNeeded(mgr);
}

bool CCreatureRangedCombatBehaviorGOC::HeightAdjustmentNeeded(const CStateManager& mgr) const {
  const CPathFindGOC* const pathFind = GetPathFindGOC(mgr);
  if (pathFind == nullptr || !pathFind->GetSearch()->IsInAir()) {
    return false;
  }
  CVector3f position = EntityGOC()->Placement().mTranslation;
  AdjustTeamPosHeight(position, mgr);
  return position.GetY() > EntityGOC()->Placement().mTranslation.GetY();
}

void CCreatureRangedCombatBehaviorGOC::TrySelectAttack(CStateManager& mgr, const CFSMProperties& properties,
                                                       const float dt) {
  CCreatureDeployActionBehaviorGOC* const deploy =
      const_cast< CCreatureDeployActionBehaviorGOC* >(GetCreatureDeployActionBehaviorGOC(mgr));
  if (ICreatureActionSelector* const selector = mActionSelector.get()) {
    if (!deploy->IsDeployingAction()) {
      deploy->TrySelectAction(mgr, *selector, mActions, NAI::EAction(2), NAI::EAction(-1));
    }
  }
}

void CCreatureRangedCombatBehaviorGOC::UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties,
                                                              const float dt) {
  CCreatureNavigateBehaviorGOC* const navigate =
      const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr));
  if (navigate == nullptr) {
    return;
  }
  rstl::optional_object< CVector3f > position;
  const CEntityGOC* const target = GetCreatureTargetingGOC(mgr)->GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return;
  }
  const SLdrCreatureRangedCombatBehavior& data = Properties< SLdrCreatureRangedCombatBehavior >();
  const float distanceSquared = GetDistanceToTargetSquaredNoUp(mgr);
  const rstl::optional_object< CVector3f > teamPosition = GetTeamPosition(mgr);
  if (distanceSquared > data.x44_ * data.x44_ || !teamPosition.valid()) {
    position = target->Placement().mTranslation;
  } else {
    position = *teamPosition;
  }
  const CPathFindGOC* const pathFind = GetPathFindGOC(mgr);
  if (pathFind != nullptr && pathFind->GetSearch()->IsInAir()) {
    AdjustTeamPosHeight(*position, mgr);
  }
  navigate->SetTargetPosition(*position);
  navigate->SetDesiredDistance(0.f);
  if (const CEntityGOC* const current = GetCreatureTargetingGOC(mgr)->GetTargetEntityGOC(mgr)) {
    if (close_enough(current->Placement().mTranslation, *position, 1.f)) {
      navigate->SetDesiredDistance(data.x40_);
      navigate->SetPinDestinationToTargetEntityId(mgr, current->GetUniqueId());
    }
    if (mNavigationTargetId == kInvalidUniqueId || mNavigationTargetId == current->GetUniqueId()) {
      if (Differ(mNavigationTarget, position)) {
        navigate->RequestUpdatedPath(mgr);
        mNavigationTarget = position;
      }
    } else {
      navigate->RequestUpdatedPath(mgr);
    }
    mNavigationTargetId = current->GetUniqueId();
  }
}

void CCreatureRangedCombatBehaviorGOC::SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties,
                                                                const float dt) {
  mLocomotionTime = 0.f;
  if (CCreatureNavigateBehaviorGOC* const navigate =
          const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr))) {
    navigate->SetLocomotionMode(mgr, CPathFindNavigation::kLM_Directional);
    navigate->SetOrientationTarget(GetCreatureTargetingGOC(mgr)->GetTargetId());
    navigate->SetDirectionalLocoTurnToFaceTargetThreshold(
        CRelAngle::FromDegrees(Properties< SLdrCreatureRangedCombatBehavior >().x48_));
  }
}

void CCreatureRangedCombatBehaviorGOC::UpdateLocomotionMode(CStateManager& mgr, const CFSMProperties& properties,
                                                            const float dt) {
  if (CCreatureNavigateBehaviorGOC* const navigate =
          const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr))) {
    navigate->SetOrientationTarget(GetCreatureTargetingGOC(mgr)->GetTargetId());
  }
}

void CCreatureRangedCombatBehaviorGOC::RangedCombat(CStateManager& mgr, const EFSMStateMsg msg,
                                                    const CFSMProperties& properties, const float dt) {
  switch (msg) {
  case kFSM_Activate:
    mInRangedCombat = true;
    if (CCreatureTurnBehaviorGOC* const turn =
            const_cast< CCreatureTurnBehaviorGOC* >(GetCreatureTurnBehaviorGOC(mgr))) {
      turn->PushGetTurnThresholdOverrideFunctor({this, &CCreatureRangedCombatBehaviorGOC::GetTurnThreshold});
    }
    if (const CPathFindGOC* const pathFind = GetPathFindGOC(mgr)) {
      pathFind->GetSearch()->SetObstructionTarget(GetCreatureTargetingGOC(mgr)->GetTargetId());
    }
    break;
  case kFSM_Update:
    break;
  case kFSM_Deactivate:
    if (CCreatureTurnBehaviorGOC* const turn =
            const_cast< CCreatureTurnBehaviorGOC* >(GetCreatureTurnBehaviorGOC(mgr))) {
      turn->PopGetTurnThresholdOverrideFunctor({this, &CCreatureRangedCombatBehaviorGOC::GetTurnThreshold});
    }
    if (CCreatureNavigateBehaviorGOC* const navigate =
            const_cast< CCreatureNavigateBehaviorGOC* >(GetCreatureNavigateBehaviorGOC(mgr))) {
      navigate->SetDesiredDistance(0.f);
    }
    mNavigationTargetId = kInvalidUniqueId;
    mInRangedCombat = false;
    break;
  }
}

const CRelAngle CCreatureRangedCombatBehaviorGOC::GetTurnThreshold(const CStateManager& mgr) const {
  return CRelAngle::FromDegrees(Properties< SLdrCreatureRangedCombatBehavior >().x48_);
}

float CCreatureRangedCombatBehaviorGOC::GetDistanceToTargetSquaredNoUp(const CStateManager& mgr) const {
  if (const CEntityGOC* const target = GetCreatureTargetingGOC(mgr)->GetTargetEntityGOC(mgr)) {
    return DistanceSquaredOnGround(target->Placement().mTranslation, EntityGOC()->Placement().mTranslation);
  }
  return FLT_MAX;
}

COMPONENT_CONSTRUCT(CCreatureRangedCombatBehaviorGOC)
COMPONENT_SIZE(CCreatureRangedCombatBehaviorGOC)
