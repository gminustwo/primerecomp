#include "MetroidPrime/Components/CCreatureMeleeCombatBehaviorGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NAI.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "float.h"

static const float skTargetNearDistanceSquared = 4.5f * 4.5f;
static const float skTimeToUseAttack = 2.f;

static inline bool SamePosition(const rstl::optional_object< CVector3f >& a,
                                const rstl::optional_object< CVector3f >& b) {
  return a.valid() == b.valid() && (!a.valid() || *a == *b);
}

template < typename T >
static inline rstl::ncrc_ptr< T > Shared(rstl::auto_ptr< T > made) {
  return rstl::ncrc_ptr< T >(made.owns() ? made.release() : nullptr);
}

static void AddActions(rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions,
                       const TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > >& data) {
  actions.reserve(data.size());
  for (const rstl::rc_ptr< SLdrICreatureAction >& action : data) {
    actions.push_back(Shared(ICreatureAction::BuildFromScriptData(action)));
  }
}

static void SetActionEnabled(const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, const CDataEnumValue& id,
                             bool enabled) {
  for (const rstl::ncrc_ptr< ICreatureAction >& action : actions) {
    if (action->GetCommonActionData().mAction == id) {
      action->SetActionEnabled(enabled);
    }
  }
}

static void UpdateActions(const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, CStateManager& mgr,
                          float dt) {
  for (const rstl::ncrc_ptr< ICreatureAction >& action : actions) {
    if (ICreatureAction* const it = action.get()) {
      it->Update(mgr, dt);
    }
  }
}

static void ResetActions(const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions) {
  for (const rstl::ncrc_ptr< ICreatureAction >& action : actions) {
    if (ICreatureAction* const it = action.get()) {
      it->Reset();
    }
  }
}

COMPONENT_CASTS_SOURCE(CCreatureMeleeCombatBehaviorGOC, 0x45924f80)

COMPONENT_TYPE_SOURCE(CCreatureMeleeCombatBehaviorGOC, 0x45924f80)

void CCreatureMeleeCombatBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 0xa30c3c30:
    OnAction_EnableAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xb9485e73:
    OnAction_DisableAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

void CCreatureMeleeCombatBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mPlayerRespawnConnection.reset(nullptr);
}

void CCreatureMeleeCombatBehaviorGOC::OnAction_EnableAction(CStateManager& mgr, const CScriptMsg& msg,
                                                            const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    SetActionEnabled(mAttacks, payload.mValue, true);
    SetActionEnabled(mRunningChargeAttacks, payload.mValue, true);
    SetActionEnabled(mMoveToTargetActions, payload.mValue, true);
  }
}

void CCreatureMeleeCombatBehaviorGOC::OnAction_DisableAction(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    SetActionEnabled(mAttacks, payload.mValue, false);
    SetActionEnabled(mRunningChargeAttacks, payload.mValue, false);
    SetActionEnabled(mMoveToTargetActions, payload.mValue, false);
  }
}

CCreatureMeleeCombatBehaviorGOC::CCreatureMeleeCombatBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureMeleeCombatBehaviorGOC::Think)
, mAnimationControllerId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, x90_(kInvalidUniqueId)
, mNavigateBehaviorId(kInvalidUniqueId)
, mSteeringId(kInvalidUniqueId)
, mDeployActionId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mTurnBehaviorId(kInvalidUniqueId)
, mPositioningId(kInvalidUniqueId)
, mAttackSelector(ICreatureActionSelector::BuildFromScriptData(
      InterfaceOf< SLdrICreatureActionSelector >(Properties< SLdrCreatureMeleeCombatBehavior >().x30_)))
, mRunningChargeSelector(ICreatureActionSelector::BuildFromScriptData(
      InterfaceOf< SLdrICreatureActionSelector >(Properties< SLdrCreatureMeleeCombatBehavior >().x68_)))
, mMoveToTargetSelector(ICreatureActionSelector::BuildFromScriptData(
      InterfaceOf< SLdrICreatureActionSelector >(Properties< SLdrCreatureMeleeCombatBehavior >().xa0_)))
, mTimeSinceLocomotionModeChange(FLT_MAX)
, mTimeSinceDamaged(FLT_MAX)
, mNavigationTargetId(kInvalidUniqueId)
, mInMeleeCombat(false) {
  const SLdrCreatureMeleeCombatBehavior& properties = Properties< SLdrCreatureMeleeCombatBehavior >();
  AddActions(mAttacks, properties.x8_);
  AddActions(mRunningChargeAttacks, properties.x40_);
  AddActions(mMoveToTargetActions, properties.x78_);
}

void CCreatureMeleeCombatBehaviorGOC::Think(CStateManager& mgr, float dt) {
  mTimeSinceLocomotionModeChange += dt;
  mTimeSinceDamaged += dt;
  if (ICreatureActionSelector* const selector = mAttackSelector.get()) {
    selector->Update(dt);
  }
  if (ICreatureActionSelector* const selector = mRunningChargeSelector.get()) {
    selector->Update(dt);
  }
  if (ICreatureActionSelector* const selector = mMoveToTargetSelector.get()) {
    selector->Update(dt);
  }
  UpdateActions(mAttacks, mgr, dt);
  UpdateActions(mRunningChargeAttacks, mgr, dt);
  UpdateActions(mMoveToTargetActions, mgr, dt);
}

CCreatureMeleeCombatBehaviorGOC::~CCreatureMeleeCombatBehaviorGOC() {}

void CCreatureMeleeCombatBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (SetupRequiredComponents(mgr)) {
    SetupOptionalComponents();
    ConnectCreatureFunctors(mgr);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

bool CCreatureMeleeCombatBehaviorGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  mNavigateBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  mTurnBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTurnBehavior));
  mDeployActionId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  return mAnimationControllerId != kInvalidUniqueId && mTargetingId != kInvalidUniqueId &&
         mSteeringId != kInvalidUniqueId && mPathFindId != kInvalidUniqueId &&
         mNavigateBehaviorId != kInvalidUniqueId && mTurnBehaviorId != kInvalidUniqueId &&
         mDeployActionId != kInvalidUniqueId;
}

void CCreatureMeleeCombatBehaviorGOC::SetupOptionalComponents() {
  mPositioningId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreaturePositioning));
}

void CCreatureMeleeCombatBehaviorGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  const_cast< CCreatureTargetingGOC* >(GetTargetingComponent(mgr))
      ->ConnectOnTargetChanged({this, &CCreatureMeleeCombatBehaviorGOC::HandleOnTargetChanged});
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureMeleeCombatBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureMeleeCombatBehaviorGOC::Reset});
  }
}

void CCreatureMeleeCombatBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureMeleeCombatBehaviorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (CPlayerDeathFallGOC* const deathFall = mgr.GameData()->GetPlayerDeathFallGOC(mgr)) {
    mPlayerRespawnConnection = deathFall->ConnectPlayerDeathFallRespawn(
        {this, &CCreatureMeleeCombatBehaviorGOC::HandlePlayerDeathfallRespawn});
  }
  NCreatureAction::InitializeActionList(mgr, *EntityGOC(), mAttacks);
  NCreatureAction::InitializeActionList(mgr, *EntityGOC(), mRunningChargeAttacks);
  NCreatureAction::InitializeActionList(mgr, *EntityGOC(), mMoveToTargetActions);
  const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationBehavior(mgr))
      ->ConnectTargetAreaCheck({this, &CCreatureMeleeCombatBehaviorGOC::AllowPathSearch});
}

void CCreatureMeleeCombatBehaviorGOC::HandlePlayerDeathfallRespawn(CStateManager& mgr, const CVector3f& position) {
  if (GetTargetingComponent(mgr)->TargetIsPlayer(mgr)) {
    Reset(mgr);
  }
}

const bool CCreatureMeleeCombatBehaviorGOC::AllowPathSearch(CStateManager& mgr) const {
  if (mInMeleeCombat) {
    if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
      return NPathFind::TargetPathFindAreaIsValidForSearch(mgr, *GetPathfindingComponent(mgr), *target);
    }
  }
  return true;
}

void CCreatureMeleeCombatBehaviorGOC::HandleOnTargetChanged(CStateManager& mgr, const TUniqueId target) {
  if (mInMeleeCombat) {
    GetPathfindingComponent(mgr)->GetSearch()->SetObstructionTarget(target);
  }
}

void CCreatureMeleeCombatBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("MeleeCombat_ShouldNavigateBackToTarget"),
       {this, &CCreatureMeleeCombatBehaviorGOC::ShouldNavigateBackToTarget}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("MeleeCombat_TrySelectAttack"), {this, &CCreatureMeleeCombatBehaviorGOC::TrySelectAttack}},
      {FSM_NAME("MeleeCombat_TrySelectUsableAttack"), {this, &CCreatureMeleeCombatBehaviorGOC::TrySelectUsableAttack}},
      {FSM_NAME("MeleeCombat_TrySelectRunningChargeAttack"),
       {this, &CCreatureMeleeCombatBehaviorGOC::TrySelectRunningChargeAttack}},
      {FSM_NAME("MeleeCombat_TrySelectMoveToTargetAction"),
       {this, &CCreatureMeleeCombatBehaviorGOC::TrySelectMoveToTargetAction}},
      {FSM_NAME("MeleeCombat_UpdateNavigationTarget"),
       {this, &CCreatureMeleeCombatBehaviorGOC::UpdateNavigationTarget}},
      {FSM_NAME("MeleeCombat_SetInitialLocomotionMode"),
       {this, &CCreatureMeleeCombatBehaviorGOC::SetInitialLocomotionMode}},
      {FSM_NAME("MeleeCombat_UpdateLocomotionMode"), {this, &CCreatureMeleeCombatBehaviorGOC::UpdateLocomotionMode}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("MeleeCombat"), {this, &CCreatureMeleeCombatBehaviorGOC::MeleeCombat}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

void CCreatureMeleeCombatBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  Reset(mgr);
}

void CCreatureMeleeCombatBehaviorGOC::Reset(CStateManager& mgr) {
  mTimeSinceLocomotionModeChange = FLT_MAX;
  mTimeSinceDamaged = FLT_MAX;
  mNavigationTargetId = kInvalidUniqueId;
  mInMeleeCombat = false;
  if (ICreatureActionSelector* const selector = mAttackSelector.get()) {
    selector->Reset();
  }
  if (ICreatureActionSelector* const selector = mRunningChargeSelector.get()) {
    selector->Reset();
  }
  if (ICreatureActionSelector* const selector = mMoveToTargetSelector.get()) {
    selector->Reset();
  }
  ResetActions(mAttacks);
  ResetActions(mRunningChargeAttacks);
  ResetActions(mMoveToTargetActions);
}

bool CCreatureMeleeCombatBehaviorGOC::ShouldNavigateBackToTarget(CStateManager& mgr,
                                                                 const CFSMProperties& properties) const {
  const rstl::optional_object< CVector3f > desired = GetDesiredPosition(mgr);
  if (!desired.valid()) {
    return false;
  }
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  const SLdrCreatureMeleeCombatBehavior& data = Properties< SLdrCreatureMeleeCombatBehavior >();
  const float height = desired->GetY() - position.GetY();
  const float x = desired->GetX() - position.GetX();
  const float z = desired->GetZ() - position.GetZ();
  float range = data.xb4_;
  bool atTarget = false;
  float targetDistance = FLT_MAX;
  if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
    atTarget = close_enough(target->Placement().mTranslation, *desired, 1.f);
    if (atTarget) {
      range = data.xb8_;
    }
    targetDistance = (target->Placement().mTranslation - position).MagSquared();
  }
  if (x * x + z * z > range * range) {
    return atTarget || !(mTimeSinceDamaged < data.xbc_) || !(targetDistance < skTargetNearDistanceSquared);
  }
  if (atTarget && !GetNavigationBehavior(mgr)->IsActive()) {
    return height > data.xcc_ || height < -data.xd0_;
  }
  return false;
}

void CCreatureMeleeCombatBehaviorGOC::TrySelectAttack(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  CCreatureDeployActionBehaviorGOC* const deploy =
      const_cast< CCreatureDeployActionBehaviorGOC* >(GetDeployActionBehavior(mgr));
  if (!deploy->IsDeployingAction()) {
    if (Properties< SLdrCreatureMeleeCombatBehavior >().xd9_) {
      TrySelectUsableAttack(mgr, properties, dt);
    }
    if (!deploy->ShouldDeployAction(mgr)) {
      if (ICreatureActionSelector* const selector = mAttackSelector.get()) {
        deploy->TrySelectAction(mgr, *selector, mAttacks, NAI::EAction(0), NAI::EAction(1));
      }
    }
  }
}

void CCreatureMeleeCombatBehaviorGOC::TrySelectUsableAttack(CStateManager& mgr, const CFSMProperties& properties,
                                                            float dt) {
  if (ICreatureActionSelector* const selector = mAttackSelector.get()) {
    CCreatureDeployActionBehaviorGOC* const deploy =
        const_cast< CCreatureDeployActionBehaviorGOC* >(GetDeployActionBehavior(mgr));
    if (!deploy->IsDeployingAction() && deploy->GetTimeSinceLastAction() < skTimeToUseAttack) {
      deploy->TrySelectUsableAction(mgr, *selector, mAttacks, NAI::EAction(1));
    }
  }
}

void CCreatureMeleeCombatBehaviorGOC::TrySelectRunningChargeAttack(CStateManager& mgr, const CFSMProperties& properties,
                                                                   float dt) {
  CCreatureDeployActionBehaviorGOC* const deploy =
      const_cast< CCreatureDeployActionBehaviorGOC* >(GetDeployActionBehavior(mgr));
  if (ICreatureActionSelector* const selector = mRunningChargeSelector.get()) {
    if (!deploy->IsDeployingAction()) {
      deploy->TrySelectAction(mgr, *selector, mRunningChargeAttacks, NAI::EAction(1), NAI::EAction(-1));
    }
  }
}

void CCreatureMeleeCombatBehaviorGOC::TrySelectMoveToTargetAction(CStateManager& mgr, const CFSMProperties& properties,
                                                                  float dt) {
  CCreatureDeployActionBehaviorGOC* const deploy =
      const_cast< CCreatureDeployActionBehaviorGOC* >(GetDeployActionBehavior(mgr));
  if (ICreatureActionSelector* const selector = mMoveToTargetSelector.get()) {
    if (!deploy->IsDeployingAction()) {
      deploy->TrySelectAction(mgr, *selector, mMoveToTargetActions, NAI::EAction(0), NAI::EAction(-1));
    }
  }
}

void CCreatureMeleeCombatBehaviorGOC::UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties,
                                                             float dt) {
  const rstl::optional_object< CVector3f > desired = GetDesiredPosition(mgr);
  if (!desired.valid()) {
    return;
  }
  CCreatureNavigateBehaviorGOC* const navigation =
      const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationBehavior(mgr));
  navigation->SetTargetPosition(*desired);
  navigation->SetDesiredDistance(0.f);
  bool targetChanged = false;
  if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
    if (close_enough(target->Placement().mTranslation, *desired, 1.f)) {
      navigation->SetDesiredDistance(NActorTargeting::GetEntityRadius(mgr, *target) +
                                     Properties< SLdrCreatureMeleeCombatBehavior >().xb8_);
      navigation->SetPinDestinationToTargetEntityId(mgr, target->GetUniqueId());
    }
    if (mNavigationTargetId != kInvalidUniqueId && mNavigationTargetId != target->GetUniqueId()) {
      navigation->RequestUpdatedPath(mgr);
      targetChanged = true;
    }
    mNavigationTargetId = target->GetUniqueId();
  }
  const rstl::optional_object< CVector3f >& current = navigation->GetTargetPosition();
  if (!targetChanged && current.valid() && navigation->IsActive()) {
    const SLdrCreatureMeleeCombatBehavior& data = Properties< SLdrCreatureMeleeCombatBehavior >();
    const float movedX = desired->GetX() - current->GetX();
    const float movedZ = desired->GetZ() - current->GetZ();
    if (movedX * movedX + movedZ * movedZ > data.xb4_ * data.xb4_) {
      const CVector3f& position = EntityGOC()->Placement().mTranslation;
      const float x = desired->GetX() - position.GetX();
      const float z = desired->GetZ() - position.GetZ();
      if (x * x + z * z <= data.xb0_ * data.xb0_) {
        navigation->RequestUpdatedPath(mgr);
      }
    }
  } else if (!SamePosition(mLastTargetPosition, desired)) {
    navigation->RequestUpdatedPath(mgr);
    mLastTargetPosition = desired;
  }
}

void CCreatureMeleeCombatBehaviorGOC::SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties,
                                                               float dt) {
  const rstl::optional_object< CVector3f > desired = GetDesiredPosition(mgr);
  if (!desired.valid()) {
    return;
  }
  const CVector3f delta = *desired - EntityGOC()->Placement().mTranslation;
  const uint wayPoints = GetPathfindingComponent(mgr)->GetSearch()->GetNumRemainingWayPoints();
  CCreatureNavigateBehaviorGOC* const navigation =
      const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationBehavior(mgr));
  const SLdrCreatureMeleeCombatBehavior& data = Properties< SLdrCreatureMeleeCombatBehavior >();
  CPathFindNavigation::ELocomotionMode mode = CPathFindNavigation::ELocomotionMode(0);
  if (data.xd8_ && navigation->SupportsDirectionalLocomotion()) {
    const float distance = delta.MagSquared();
    if (wayPoints < 3 && distance < data.xc4_ * data.xc4_) {
      mode = CPathFindNavigation::ELocomotionMode(1);
    } else if (distance <= data.xb0_ * data.xb0_) {
      mode = CPathFindNavigation::ELocomotionMode(WillRequireTurnToFaceTargetAtDest(mgr, *desired));
    }
  }
  navigation->SetLocomotionMode(mgr, mode);
  mTimeSinceLocomotionModeChange = 0.f;
  navigation->SetOrientationTarget(GetTargetingComponent(mgr)->GetTargetId());
  navigation->SetDirectionalLocoTurnToFaceTargetThreshold(GetTurnThreshold(mgr));
}

void CCreatureMeleeCombatBehaviorGOC::UpdateLocomotionMode(CStateManager& mgr, const CFSMProperties& properties,
                                                           float dt) {
  CCreatureNavigateBehaviorGOC* const navigation =
      const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationBehavior(mgr));
  if (!navigation->Getx2f7() || navigation->IsPathOver(mgr) || !Properties< SLdrCreatureMeleeCombatBehavior >().xd8_) {
    return;
  }
  const CPathFindGOC* const pathFind = GetPathfindingComponent(mgr);
  const CPathFindSearch* const search = pathFind->GetSearch();
  if (search->GetWayPoints().size() < 2) {
    return;
  }
  const CVector3f end = search->GetWayPoints()[search->GetWayPoints().size() - 1].GetPointWR();
  const SLdrCreatureMeleeCombatBehavior& data = Properties< SLdrCreatureMeleeCombatBehavior >();
  const float distance = (end - EntityGOC()->Placement().mTranslation).MagSquared();
  const float nearDistance = data.xc4_ * data.xc4_;
  const uint wayPoints = search->GetNumRemainingWayPoints();
  const CPathFindNavigation::ELocomotionMode current = navigation->GetLocomotionMode();
  CPathFindNavigation::ELocomotionMode mode = current;
  TUniqueId target = GetTargetingComponent(mgr)->GetTargetId();
  const bool canChange = mTimeSinceLocomotionModeChange >= data.xc8_ && !pathFind->GetSearch()->Getxc83() &&
                         navigation->SupportsDirectionalLocomotion() && navigation->SupportsForwardLocomotion(mgr);
  if (canChange && current == CPathFindNavigation::ELocomotionMode(0)) {
    if (!close_enough(GetSteeringComponent(mgr)->GetSeparation(), CVector3f::skZeroVector, 0.0001f)) {
      mode = CPathFindNavigation::ELocomotionMode(1);
    }
    if (wayPoints < 3 && distance < nearDistance && WillRequireTurnToFaceTargetAtDest(mgr, end)) {
      mode = CPathFindNavigation::ELocomotionMode(1);
    }
  } else if (canChange && current == CPathFindNavigation::ELocomotionMode(1)) {
    if (close_enough(GetSteeringComponent(mgr)->GetSeparation(), CVector3f::skZeroVector, 0.0001f)) {
      if (wayPoints > 2 || distance >= data.xb0_ * data.xb0_) {
        mode = CPathFindNavigation::ELocomotionMode(0);
      } else if (!(distance < nearDistance) && search->GetWayPoints().size() <= 2 &&
                 pathFind->FacingPoint2D(end, CRelAngle::FromDegrees(data.xd4_).AsRadians()) &&
                 !WillRequireTurnToFaceTargetAtDest(mgr, end)) {
        mode = CPathFindNavigation::ELocomotionMode(0);
      }
    }
  }
  if (mode != navigation->GetLocomotionMode()) {
    navigation->SetLocomotionMode(mgr, mode);
    mTimeSinceLocomotionModeChange = 0.f;
  }
  if (wayPoints > 2 && mode == CPathFindNavigation::ELocomotionMode(1) && !(distance < nearDistance)) {
    target = kInvalidUniqueId;
  }
  navigation->SetOrientationTarget(target);
}

void CCreatureMeleeCombatBehaviorGOC::MeleeCombat(CStateManager& mgr, EFSMStateMsg msg,
                                                  const CFSMProperties& properties, float dt) {
  switch (msg) {
  case kFSM_Activate:
    mInMeleeCombat = true;
    const_cast< CCreatureTurnBehaviorGOC* >(GetTurnBehavior(mgr))
        ->PushGetTurnThresholdOverrideFunctor({this, &CCreatureMeleeCombatBehaviorGOC::GetTurnThreshold});
    {
      const TUniqueId target = GetTargetingComponent(mgr)->GetTargetId();
      GetPathfindingComponent(mgr)->GetSearch()->SetObstructionTarget(target);
    }
    break;
  case kFSM_Deactivate:
    const_cast< CCreatureTurnBehaviorGOC* >(GetTurnBehavior(mgr))
        ->PopGetTurnThresholdOverrideFunctor({this, &CCreatureMeleeCombatBehaviorGOC::GetTurnThreshold});
    const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationBehavior(mgr))->SetDesiredDistance(0.f);
    mTimeSinceLocomotionModeChange = FLT_MAX;
    mNavigationTargetId = kInvalidUniqueId;
    mInMeleeCombat = false;
    break;
  }
}

void CCreatureMeleeCombatBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

const CRelAngle CCreatureMeleeCombatBehaviorGOC::GetTurnThreshold(const CStateManager& mgr) const {
  return CRelAngle::FromDegrees(Properties< SLdrCreatureMeleeCombatBehavior >().xd4_);
}

const CCreatureTargetingGOC* CCreatureMeleeCombatBehaviorGOC::GetTargetingComponent(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

const rstl::optional_object< CVector3f >
CCreatureMeleeCombatBehaviorGOC::GetDesiredPosition(const CStateManager& mgr) const {
  const rstl::optional_object< CVector3f > team = GetTeamPosition(mgr);
  if (team.valid()) {
    return team;
  }
  if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
    CVector3f position = target->Placement().mTranslation;
    GetPathfindingComponent(mgr)->AdjustCreatureUp(mgr, position, target, rstl::optional_object< float >());
    return position;
  }
  return rstl::optional_object< CVector3f >();
}

const CCreatureNavigateBehaviorGOC*
CCreatureMeleeCombatBehaviorGOC::GetNavigationBehavior(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigateBehaviorId));
}

const CPathFindGOC* CCreatureMeleeCombatBehaviorGOC::GetPathfindingComponent(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

bool CCreatureMeleeCombatBehaviorGOC::WillRequireTurnToFaceTargetAtDest(const CStateManager& mgr,
                                                                        const CVector3f& destination) const {
  if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
    const CVector3f& position = EntityGOC()->Placement().mTranslation;
    const float distance =
        CVector2f(destination.GetX() - position.GetX(), destination.GetZ() - position.GetZ()).Magnitude();
    CVector3f direction = destination - position;
    if (!direction.IsNormalizable()) {
      const CTransform4f& xf = EntityGOC()->Placement().mTransform;
      direction = CVector3f(xf.Get(0, 2), xf.Get(1, 2), xf.Get(2, 2));
    }
    const float time =
        GetNavigationBehavior(mgr)->CalculateTimeToMoveDistance(mgr, CPathFindNavigation::ELocomotionMode(0), distance);
    const CVector3f face = NActorTargeting::GetDesiredFaceTargetDir(mgr, *target, destination, time);
    return !CVector2f::IsAngleBetweenLessThan(CVector2f(direction.GetX(), direction.GetZ()),
                                              CVector2f(face.GetX(), face.GetZ()), GetTurnThreshold(mgr));
  }
  return false;
}

const CSteeringGOC* CCreatureMeleeCombatBehaviorGOC::GetSteeringComponent(const CStateManager& mgr) const {
  return CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId));
}

void CCreatureMeleeCombatBehaviorGOC::HandleDamaged(CStateManager& mgr, int arg, int arg2, TUniqueId id,
                                                    const CDamageInfo& info, TUniqueId id2) {
  mTimeSinceDamaged = 0;
}

const rstl::optional_object< CVector3f >
CCreatureMeleeCombatBehaviorGOC::GetTeamPosition(const CStateManager& mgr) const {
  if (const CCreaturePositioningGOC* const positioning = GetPositioningComponent(mgr)) {
    return positioning->GetWaypointPosition();
  }
  return rstl::optional_object< CVector3f >();
}

const CCreaturePositioningGOC*
CCreatureMeleeCombatBehaviorGOC::GetPositioningComponent(const CStateManager& mgr) const {
  return CCreaturePositioningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPositioningId));
}

const CAnimationControllerGOC*
CCreatureMeleeCombatBehaviorGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CAnimationControllerProxy*
CCreatureMeleeCombatBehaviorGOC::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId))
      ->GetProxy();
}

const CCreatureDeployActionBehaviorGOC*
CCreatureMeleeCombatBehaviorGOC::GetDeployActionBehavior(const CStateManager& mgr) const {
  return CCreatureDeployActionBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mDeployActionId));
}

const CCreatureTurnBehaviorGOC* CCreatureMeleeCombatBehaviorGOC::GetTurnBehavior(const CStateManager& mgr) const {
  return CCreatureTurnBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTurnBehaviorId));
}

COMPONENT_CONSTRUCT(CCreatureMeleeCombatBehaviorGOC)
COMPONENT_SIZE(CCreatureMeleeCombatBehaviorGOC)
