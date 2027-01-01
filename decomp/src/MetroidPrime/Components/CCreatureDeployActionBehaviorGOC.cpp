#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CCreatureSecondaryAnimationGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CCreatureWanderBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "float.h"
#include "rstl/reserve_more.hpp"

static const NScriptMsg::EScriptEvent skSE_ActionStarted = {0x4315104b}; // guess
static const NScriptMsg::EScriptEvent skSE_ActionEndedUsed = {0xf4bc1};  // guess
static const ETypedefInterfaceType skActionTypes[] = {
    ETypedefInterfaceType(0x81faf6e0), ETypedefInterfaceType(0x14127d89), ETypedefInterfaceType(0xa17046ef)};
static const float skNearTargetDistanceSquared = 0.1f * 0.1f;
static const float skTokenTime = 0.5f;
static const ETypedefInterfaceType skActionReferenceType = ETypedefInterfaceType(0xe720399c);

template < typename T >
static inline T* ActionAs(ICreatureAction* action) {
  return const_cast< T* >(T::CastToConstPtr(action));
}

COMPONENT_CASTS_SOURCE(CCreatureDeployActionBehaviorGOC, 0x949e5bbe)

COMPONENT_TYPE_SOURCE(CCreatureDeployActionBehaviorGOC, 0x949e5bbe)

void CCreatureDeployActionBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x153dbed6:
    OnAction_BreakActionLoop(mgr, msg);
    break;
  case 0x11a95351:
    OnAction_ClearActionHistory(mgr, msg);
    break;
  case 0xd8d99de2:
    OnAction_EnableAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x470742cd:
    OnAction_DisableAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

void CCreatureDeployActionBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mAfterThinkSlot.Disconnect();
  mCurrentAreaChangedConnection.reset(nullptr);
  mPlayerRespawnConnection.reset(nullptr);
  mAttackManagerConnection.reset(nullptr);
  mDeployingAction = false;
  CancelActionTokenRequest(mgr);
  ReleaseActionToken(mgr);
}

void CCreatureDeployActionBehaviorGOC::OnAction_BreakActionLoop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (CCreatureActionAnimSequence* const sequence = ActionAs< CCreatureActionAnimSequence >(GetCurrentAction())) {
      sequence->BreakLoop();
    }
  }
}

void CCreatureDeployActionBehaviorGOC::OnAction_EnableAction(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    if (const rstl::ncrc_ptr< ICreatureAction > action = ActionById(payload.mValue)) {
      action->SetActionEnabled(true);
    }
  }
}

void CCreatureDeployActionBehaviorGOC::OnAction_DisableAction(CStateManager& mgr, const CScriptMsg& msg,
                                                              const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    if (const rstl::ncrc_ptr< ICreatureAction > action = ActionById(payload.mValue)) {
      action->SetActionEnabled(false);
    }
  }
}

void CCreatureDeployActionBehaviorGOC::OnAction_ClearActionHistory(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mHistory.clear();
  }
}

CCreatureDeployActionBehaviorGOC::CCreatureDeployActionBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureDeployActionBehaviorGOC::Think)
, mAfterThinkSlot(this, &CCreatureDeployActionBehaviorGOC::AfterThink)
, mSecondaryAnimationId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mNavigateBehaviorId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mPositioningId(kInvalidUniqueId)
, mSelector(ICreatureActionSelector::BuildFromScriptData(
      InterfaceOf< SLdrICreatureActionSelector >(Properties< SLdrCreatureDeployActionBehavior >().x30_)))
, mCalculateNavigateTargetPosition()
, mTokenRequestAction(nullptr)
, mFollowUpAction(nullptr)
, mFollowUpSelector(nullptr)
, mSelectedFrame(0)
, mFollowUpCandidates(0)
, mActionTag(0)
, mAttackManagerId(kInvalidUniqueId)
, mNextAttackManagerId(kInvalidUniqueId)
, mToken(-1)
, mAttackManagerAreaId(kInvalidAreaUniqueId)
, mTokenTimeLeft(0.f)
, mAttackManagerOutdated(false)
, mTimeSinceDamagedCurrentTarget(FLT_MAX)
, mTimeSinceAnyDamageApplied(FLT_MAX)
, mTimeSinceLastAction(FLT_MAX)
, mTimeSinceStartedAttacking(FLT_MAX)
, mTimeNearTargetPos(0.f)
, mDeployingAction(false)
, mAttacking(false)
, mActionStarted(false)
, mCanInterruptAction(false)
, mAllowActionUseInNavigation(false)
, x329_(false) {
  const TSLdrVector< SLdrCreatureActionCollection >& collections = Properties< SLdrCreatureDeployActionBehavior >().x8_;
  int count = 0;
  for (const SLdrCreatureActionCollection& collection : collections) {
    count += collection.mActions.size();
  }
  mActions.reserve(count);
  mCollections.reserve(collections.size());
  for (const SLdrCreatureActionCollection& collection : collections) {
    mCollections.push_back(NCreatureAction::SCreatureActionCollection(collection));
    const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions = mCollections.back().mActions;
    for (const rstl::ncrc_ptr< ICreatureAction >& action : actions) {
      mActions.push_back(action);
    }
  }
}

void CCreatureDeployActionBehaviorGOC::Think(CStateManager& mgr, float dt) {
  if (ICreatureActionSelector* const selector = mSelector.get()) {
    selector->Update(dt);
  }
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    action->Update(mgr, dt);
  }
}

void CCreatureDeployActionBehaviorGOC::AfterThink(CStateManager& mgr, float dt) {
  mTimeSinceDamagedCurrentTarget += dt;
  mTimeSinceAnyDamageApplied += dt;
  mTimeSinceLastAction += dt;
  mTimeSinceStartedAttacking += dt;
  if (GetCurrentAction() != nullptr && mFollowUpCandidates != 0) {
    TrySelectFollowUpAction(mgr, mFollowUpCandidates);
  }
  if (!mDeployingAction && mTokenTimeLeft > 0.f) {
    mTokenTimeLeft -= dt;
    if (mTokenTimeLeft <= 0.f) {
      ReleaseActionToken(mgr);
    }
  }
}

CCreatureDeployActionBehaviorGOC::~CCreatureDeployActionBehaviorGOC() {}

void CCreatureDeployActionBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!SetupRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectCreatureFunctors(mgr);
  AddAnimationUserEventHandlers(mgr);
}

bool CCreatureDeployActionBehaviorGOC::SetupRequiredComponents(const CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  mTargetingId = entity.GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  if (mTargetingId == kInvalidUniqueId) {
    return false;
  }
  mPathFindId = entity.GetFirstComponentByComponentType(EGOComponentType(0xd0368513));
  mNavigateBehaviorId = entity.GetFirstComponentByComponentType(EGOComponentType(0x228a335d));
  mSecondaryAnimationId = entity.GetFirstComponentByComponentType(EGOComponentType(0x16169aea));
  mPositioningId = entity.GetFirstComponentByComponentType(EGOComponentType(0xd5dcb013));
  return true;
}

void CCreatureDeployActionBehaviorGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureDeployActionBehaviorGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureDeployActionBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(4));
  }
  if (CCreatureSecondaryAnimationGOC* const secondary =
          FindComponent< CCreatureSecondaryAnimationGOC >(mgr, entity, 0x16169aea)) {
    secondary->ConnectConnectSecondaryFSM({this, &CCreatureDeployActionBehaviorGOC::ConnectFSM});
  }
  if (CCreatureMovementGOC* const movement = FindComponent< CCreatureMovementGOC >(mgr, entity, 0xa60a6693)) {
    movement->ConnectMovementContextChanged({this, &CCreatureDeployActionBehaviorGOC::MovementContextChanged});
  }
  if (CCreatureRulesGOC* const rules = FindComponent< CCreatureRulesGOC >(mgr, entity, 0x4a8d8e14)) {
    rules->ConnectAppliedDamage({this, &CCreatureDeployActionBehaviorGOC::OnAppliedDamage});
  }
  CCreatureTargetingGOC* const targeting = const_cast< CCreatureTargetingGOC* >(GetTargetingComponent(mgr));
  targeting->ConnectCanSelectNewTarget({this, &CCreatureDeployActionBehaviorGOC::CanSelectNewTarget});
  targeting->ConnectOnTargetChanged({this, &CCreatureDeployActionBehaviorGOC::HandleOnTargetChanged});
  if (CCreatureWanderBehaviorGOC* const wander = FindComponent< CCreatureWanderBehaviorGOC >(mgr, entity, 0x24eb1a32)) {
    wander->ConnectArrivedAtWanderLocation({this, &CCreatureDeployActionBehaviorGOC::OnArrivedAtNavLocation});
    wander->ConnectDepartedWanderLocation({this, &CCreatureDeployActionBehaviorGOC::OnDepartedNavLocation});
  }
  if (CCreatureRulesGOC* const rules = FindComponent< CCreatureRulesGOC >(mgr, entity, 0x4a8d8e14)) {
    rules->ConnectIsAttackingFunctor({this, &CCreatureDeployActionBehaviorGOC::IsAttacking});
  }
}

void CCreatureDeployActionBehaviorGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  if (CAnimationControllerGOC* const animation =
          FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), kGOC_AnimationController)) {
    CAnimationUserEventRouter& router = animation->UserEventRouter();
    router.AddHandler(20043, {this, &CCreatureDeployActionBehaviorGOC::HandleAllowInterruptAttack});
    router.AddHandler(20009, {this, &CCreatureDeployActionBehaviorGOC::HandleSetIsAttacking});
    router.AddHandler(20080, {this, &CCreatureDeployActionBehaviorGOC::HandleTrySelectAnyFollowUpAction});
    router.AddHandler(20081, {this, &CCreatureDeployActionBehaviorGOC::HandleTrySelectFollowUpAction});
    router.AddHandler(20082, {this, &CCreatureDeployActionBehaviorGOC::HandleTrySelectFollowUpAction});
    router.AddHandler(20083, {this, &CCreatureDeployActionBehaviorGOC::HandleTrySelectFollowUpAction});
    router.AddHandler(20084, {this, &CCreatureDeployActionBehaviorGOC::HandleTrySelectFollowUpAction});
    router.AddHandler(20085, {this, &CCreatureDeployActionBehaviorGOC::HandleTrySelectFollowUpAction});
  }
}

void CCreatureDeployActionBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(active);
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
  mAfterThinkSlot.SetActive(active);
  mCurrentAreaChangedConnection = mgr.AreaManager()->ConnectToCurrentAreaChangedSignal(
      {this, &CCreatureDeployActionBehaviorGOC::HandleCurrentAreaChanged});
  if (CPlayerDeathFallGOC* const deathFall = mgr.GameData()->GetPlayerDeathFallGOC(mgr)) {
    mPlayerRespawnConnection = deathFall->ConnectPlayerDeathFallRespawn(
        {this, &CCreatureDeployActionBehaviorGOC::HandlePlayerDeathfallRespawn});
  }
}

void CCreatureDeployActionBehaviorGOC::HandleCurrentAreaChanged(CStateManager& mgr) {
  if (mDeployingAction) {
    mAttackManagerOutdated = true;
  } else {
    RefreshAttackManager(mgr);
  }
}

void CCreatureDeployActionBehaviorGOC::HandlePlayerDeathfallRespawn(CStateManager& mgr, const CVector3f& position) {
  if (GetTargetingComponent(mgr)->TargetIsPlayer(mgr)) {
    Reset(mgr);
  }
}

void CCreatureDeployActionBehaviorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  NCreatureAction::InitializeActionList(mgr, *EntityGOC(), mActions);
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    x329_ |= Properties< SLdrCreatureDeployActionBehavior >().xb0_.IsBitSet(action->GetCommonActionData().mTokenType);
  }
  RefreshAttackManager(mgr);
}

void CCreatureDeployActionBehaviorGOC::RefreshAttackManager(CStateManager& mgr) {
  if (mDeployingAction) {
    return;
  }
  const TAreaId area = EntityGOC()->GetArea()->GetRoomType() == NGameArea::ERoomType(0)
                           ? EntityGOC()->GetAreaId()
                           : mgr.AreaManager()->GetCurrentAreaId();
  const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
  if (target != nullptr) {
    TUniqueId id;
    if (mNextAttackManagerId != kInvalidUniqueId && IsEligibleForNextAttackManager(mgr)) {
      id = mNextAttackManagerId;
      mNextAttackManagerId = kInvalidUniqueId;
    } else {
      id = CAttackManagerGOC::FindBestAttackManager(mgr, *EntityGOC(), *target, area);
    }
    if (mAttackManagerId != id) {
      CancelActionTokenRequest(mgr);
      ReleaseActionToken(mgr);
      SetAttackManagerId(mgr, id);
    }
  }
  mAttackManagerAreaId = area;
}

void CCreatureDeployActionBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  Reset(mgr);
}

void CCreatureDeployActionBehaviorGOC::Reset(CStateManager& mgr) {
  mDeployingAction = false;
  CancelActionTokenRequest(mgr);
  ReleaseActionToken(mgr);
  mTokenRequestAction = nullptr;
  mSelectedAction.clear();
  mFollowUpAction = nullptr;
  mSelectedFrame = 0;
  mActionStack.clear();
  mHistory.clear();
  mFollowUpCandidates = 0;
  mActionTag = CStringCRC32(0);
  mAttackManagerId = kInvalidUniqueId;
  mNextAttackManagerId = kInvalidUniqueId;
  mAttackManagerAreaId = kInvalidAreaUniqueId;
  mTokenTimeLeft = 0.f;
  mAttackManagerOutdated = false;
  mTimeSinceDamagedCurrentTarget = FLT_MAX;
  mTimeSinceAnyDamageApplied = FLT_MAX;
  mTimeSinceLastAction = FLT_MAX;
  mTimeSinceStartedAttacking = FLT_MAX;
  mTimeNearTargetPos = 0.f;
  mAttacking = false;
  mActionStarted = false;
  mCanInterruptAction = false;
  mAllowActionUseInNavigation = false;
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    action->Reset();
  }
  RefreshAttackManager(mgr);
}

void CCreatureDeployActionBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("DeployAction_ShouldDeployAction"), {this, &CCreatureDeployActionBehaviorGOC::ShouldDeployAction}},
      {FSM_NAME("DeployAction_CanUseSelectedAction"), {this, &CCreatureDeployActionBehaviorGOC::CanUseSelectedAction}},
      {FSM_NAME("DeployAction_ShouldCancelSelectedAction"),
       {this, &CCreatureDeployActionBehaviorGOC::ShouldCancelSelectedAction}},
      {FSM_NAME("DeployAction_SelectedActionIsOfType"),
       {this, &CCreatureDeployActionBehaviorGOC::SelectedActionIsOfType}},
      {FSM_NAME("DeployAction_SelectedActionIsPattern"),
       {this, &CCreatureDeployActionBehaviorGOC::SelectedActionIsPattern}},
      {FSM_NAME("DeployAction_SelectedFollowUpAction"),
       {this, &CCreatureDeployActionBehaviorGOC::SelectedFollowUpAction}},
      {FSM_NAME("DeployAction_IsActionOver"), {this, &CCreatureDeployActionBehaviorGOC::IsActionOver}},
      {FSM_NAME("DeployAction_SequenceActionAnimIsLooping"),
       {this, &CCreatureDeployActionBehaviorGOC::SequenceActionAnimIsLooping}},
      {FSM_NAME("DeployAction_ShouldNavigateToIdealRange"),
       {this, &CCreatureDeployActionBehaviorGOC::ShouldNavigateToIdealRange}},
      {FSM_NAME("DeployAction_IsAtIdealRange"), {this, &CCreatureDeployActionBehaviorGOC::IsAtIdealRange}},
      {FSM_NAME("DeployAction_CanInterruptAction"), {this, &CCreatureDeployActionBehaviorGOC::CanInterruptAction}},
      {FSM_NAME("DeployAction_ShouldAbortExternalActionFSM"),
       {this, &CCreatureDeployActionBehaviorGOC::ShouldAbortExternalActionFSM}},
      {FSM_NAME("DeployAction_TimeNearTargetPosGT"), {this, &CCreatureDeployActionBehaviorGOC::TimeNearTargetPosGT}},
      {FSM_NAME("DeployAction_AllowActionUseInNavigation"),
       {this, &CCreatureDeployActionBehaviorGOC::AllowActionUseInNavigation}},
      {FSM_NAME("DeployAction_CurrentActionTagIsValid"),
       {this, &CCreatureDeployActionBehaviorGOC::CurrentActionTagIsValid}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("DeployAction_TrySelectAnyAction"), {this, &CCreatureDeployActionBehaviorGOC::TrySelectAnyAction}},
      {FSM_NAME("DeployAction_TrySelectActionFromCollection"),
       {this, &CCreatureDeployActionBehaviorGOC::TrySelectActionFromCollection}},
      {FSM_NAME("DeployAction_SwitchToFollowUpAction"),
       {this, &CCreatureDeployActionBehaviorGOC::SwitchToFollowUpAction}},
      {FSM_NAME("DeployAction_SequenceActionChooseNextAnim"),
       {this, &CCreatureDeployActionBehaviorGOC::SequenceActionChooseNextAnim}},
      {FSM_NAME("DeployAction_LeapActionIssueJumpRequest"),
       {this, &CCreatureDeployActionBehaviorGOC::LeapActionIssueJumpRequest}},
      {FSM_NAME("DeployAction_StartAction"), {this, &CCreatureDeployActionBehaviorGOC::StartAction}},
      {FSM_NAME("DeployAction_PopAction"), {this, &CCreatureDeployActionBehaviorGOC::PopAction}},
      {FSM_NAME("DeployAction_ClearActionStack"), {this, &CCreatureDeployActionBehaviorGOC::ClearActionStack}},
      {FSM_NAME("DeployAction_PushNextPatternAction"),
       {this, &CCreatureDeployActionBehaviorGOC::PushNextPatternAction}},
      {FSM_NAME("DeployAction_PopBackToActionPattern"),
       {this, &CCreatureDeployActionBehaviorGOC::PopBackToActionPattern}},
      {FSM_NAME("DeployAction_AdvanceToNextActionInPattern"),
       {this, &CCreatureDeployActionBehaviorGOC::AdvanceToNextActionInPattern}},
      {FSM_NAME("DeployAction_UpdateNavigationTarget"),
       {this, &CCreatureDeployActionBehaviorGOC::UpdateNavigationTarget}},
      {FSM_NAME("DeployAction_SetInitialLocomotionMode"),
       {this, &CCreatureDeployActionBehaviorGOC::SetInitialLocomotionMode}},
      {FSM_NAME("DeployAction_SetupExternalActionFSM"),
       {this, &CCreatureDeployActionBehaviorGOC::SetupExternalActionFSM}},
      {FSM_NAME("DeployAction_RequestAbortExternalActionFSM"),
       {this, &CCreatureDeployActionBehaviorGOC::RequestAbortExternalActionFSM}},
      {FSM_NAME("DeployAction_EnableAllowActionUseInNavigation"),
       {this, &CCreatureDeployActionBehaviorGOC::EnableAllowActionUseInNavigation}},
      {FSM_NAME("DeployAction_CancelAction"), {this, &CCreatureDeployActionBehaviorGOC::CancelAction}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("DeployAction_SequenceAnimOneShot"), {this, &CCreatureDeployActionBehaviorGOC::SequenceAnimOneShot}},
      {FSM_NAME("DeployAction_SequenceAnimLooping"), {this, &CCreatureDeployActionBehaviorGOC::SequenceAnimLooping}},
      {FSM_NAME("DeployAction_LeapActionJump"), {this, &CCreatureDeployActionBehaviorGOC::LeapActionJump}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("DeployAction"), {this, &CCreatureDeployActionBehaviorGOC::DeployAction}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

void CCreatureDeployActionBehaviorGOC::MovementContextChanged(CStateManager& mgr, CCreatureMovementGOC& movement,
                                                              NActorMovement::EContext context) {
  if (context == NActorMovement::EContext(0) && mDeployingAction) {
    movement.Stop(mgr);
  }
}

void CCreatureDeployActionBehaviorGOC::OnAppliedDamage(CStateManager& mgr, const TUniqueId target,
                                                       const CDamageInfo& info) {
  mTimeSinceAnyDamageApplied = 0.f;
  if (GetTargetingComponent(mgr)->GetTargetId() == target) {
    mTimeSinceDamagedCurrentTarget = 0.f;
  }
}

const bool CCreatureDeployActionBehaviorGOC::CanSelectNewTarget(const CStateManager& mgr) {
  return !mDeployingAction;
}

void CCreatureDeployActionBehaviorGOC::HandleOnTargetChanged(CStateManager& mgr, const TUniqueId target) {
  if (mDeployingAction) {
    mAttackManagerOutdated = true;
    if (const CPathFindGOC* const pathFind = GetPathfindingComponent(mgr)) {
      pathFind->GetSearch()->SetObstructionTarget(target);
    }
  } else {
    RefreshAttackManager(mgr);
  }
}

void CCreatureDeployActionBehaviorGOC::OnArrivedAtNavLocation(CStateManager& mgr, const TUniqueId& id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  if (component != nullptr && component->EntityGOC() != nullptr) {
    if (const CActionControlPointGOC* const point = CActionControlPointGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(component->EntityGOC()->GetFirstComponentByInterfaceType(
                mgr.GetObjectManager(), EComponentInterfaceType(0xe795d2b1))))) {
      mActionTag = static_cast< const SLdrActionControlPoint& >(point->GetProperties()).x8_;
    }
  }
}

void CCreatureDeployActionBehaviorGOC::OnDepartedNavLocation(CStateManager& mgr) {
  mActionTag = CStringCRC32(0);
}

const bool CCreatureDeployActionBehaviorGOC::IsAttacking(const CStateManager& mgr) const {
  return mAttacking;
}

void CCreatureDeployActionBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  mAfterThinkSlot.SetActive(active);
  if (active) {
    if (mDeployingAction) {
      mAttackManagerOutdated = true;
    } else {
      RefreshAttackManager(mgr);
    }
  } else {
    CancelActionTokenRequest(mgr);
    ReleaseActionToken(mgr);
  }
}

void CCreatureDeployActionBehaviorGOC::CancelActionTokenRequest(CStateManager& mgr) {
  if (mTokenRequestAction != nullptr) {
    if (CAttackManagerGOC* const manager = AttackManagerComponent(mgr)) {
      const NCreatureAction::SActionTokenRequester requester = {GetEntityUniqueId(), mAttackManagerAreaId,
                                                                mTokenRequestAction->GetCommonActionData().mTokenType};
      manager->CancelRequest(requester);
    }
    mTokenRequestAction = nullptr;
  }
}

void CCreatureDeployActionBehaviorGOC::ReleaseActionToken(CStateManager& mgr) {
  if (!mDeployingAction && mToken != -1) {
    if (CAttackManagerGOC* const manager = AttackManagerComponent(mgr)) {
      manager->ReleaseToken(mAttackManagerAreaId, mToken);
    }
    mToken = -1;
    mTokenTimeLeft = 0.f;
    if (mSelectedAction.valid() &&
        !(mSelectedAction->mAction->GetCommonActionData().mTokenType == CDataEnumValue::Invalid())) {
      mSelectedAction.clear();
    }
  }
}

NGeneration::EResetResult
CCreatureDeployActionBehaviorGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  if (!SetupRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  } else {
    NCreatureAction::InitializeActionList(mgr, *EntityGOC(), mActions);
    Reset(mgr);
  }
  return NGeneration::EResetResult(0);
}

rstl::ncrc_ptr< ICreatureAction > CCreatureDeployActionBehaviorGOC::ActionById(const CDataEnumValue& id) {
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action->GetTypedefInterfaceType() != skActionReferenceType && action->GetCommonActionData().mAction == id) {
      return action;
    }
  }
  return rstl::ncrc_ptr< ICreatureAction >();
}

bool CCreatureDeployActionBehaviorGOC::ShouldDeployAction(CStateManager& mgr, const CFSMProperties& properties) const {
  return ShouldDeployAction(mgr);
}

bool CCreatureDeployActionBehaviorGOC::ShouldDeployAction(const CStateManager& mgr) const {
  return !mDeployingAction && mSelectedAction.valid() && GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr) != nullptr;
}

bool CCreatureDeployActionBehaviorGOC::CanUseSelectedAction(CStateManager& mgr,
                                                            const CFSMProperties& properties) const {
  return CanUseSelectedAction(mgr);
}

bool CCreatureDeployActionBehaviorGOC::CanUseSelectedAction(const CStateManager& mgr) const {
  if (const ICreatureAction* const action = GetCurrentAction()) {
    const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
    if (target != nullptr && !NActorTargeting::ShouldNotAttack(mgr, *target)) {
      return action->CanUseAction(mgr, CCreatureAccess(*EntityGOC()), CUseConditionTarget(*target));
    }
  }
  return false;
}

bool CCreatureDeployActionBehaviorGOC::ShouldCancelSelectedAction(CStateManager& mgr,
                                                                  const CFSMProperties& properties) const {
  return ShouldCancelSelectedAction(mgr);
}

bool CCreatureDeployActionBehaviorGOC::ShouldCancelSelectedAction(const CStateManager& mgr) const {
  if (const ICreatureAction* const action = GetCurrentAction()) {
    const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
    if (target != nullptr && !NActorTargeting::ShouldNotAttack(mgr, *target)) {
      return action->CanCancelAction(mgr, CCreatureAccess(*EntityGOC()), CUseConditionTarget(*target));
    }
  }
  return true;
}

bool CCreatureDeployActionBehaviorGOC::SelectedActionIsOfType(CStateManager& mgr,
                                                              const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties)) {
    if (uint(data->mParameter.GetValue()) < 3) {
      return GetCurrentActionType() == skActionTypes[data->mParameter.GetValue()];
    }
  }
  return false;
}

bool CCreatureDeployActionBehaviorGOC::SelectedActionIsPattern(CStateManager& mgr,
                                                               const CFSMProperties& properties) const {
  return ICreatureActionPattern::CastToConstPtr(GetCurrentAction()) != nullptr;
}

bool CCreatureDeployActionBehaviorGOC::SelectedFollowUpAction(CStateManager& mgr,
                                                              const CFSMProperties& properties) const {
  return mFollowUpAction != nullptr;
}

bool CCreatureDeployActionBehaviorGOC::IsActionOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsActionOver();
}

bool CCreatureDeployActionBehaviorGOC::IsActionOver() const {
  const ICreatureAction* const action = GetCurrentAction();
  return action == nullptr || action->IsActionOver();
}

bool CCreatureDeployActionBehaviorGOC::SequenceActionAnimIsLooping(CStateManager& mgr,
                                                                   const CFSMProperties& properties) const {
  return SequenceActionAnimIsLooping();
}

bool CCreatureDeployActionBehaviorGOC::SequenceActionAnimIsLooping() const {
  const CCreatureActionAnimSequence* const sequence = CCreatureActionAnimSequence::CastToConstPtr(GetCurrentAction());
  return sequence != nullptr && sequence->CurrentAnimIsLooping(*this);
}

bool CCreatureDeployActionBehaviorGOC::ShouldNavigateToIdealRange(CStateManager& mgr,
                                                                  const CFSMProperties& properties) const {
  return ShouldNavigateToIdealRange(mgr);
}

bool CCreatureDeployActionBehaviorGOC::ShouldNavigateToIdealRange(const CStateManager& mgr) const {
  const ICreatureAction* const action = GetCurrentAction();
  if (action == nullptr || mNavigateBehaviorId == kInvalidUniqueId ||
      action->GetAnimationChannel() != ELdrActionAnimationChannel(0)) {
    return false;
  }
  const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return false;
  }
  const float ideal = action->GetIdealDistance();
  const float x = EntityGOC()->Placement().mTranslation.GetX() - target->Placement().mTranslation.GetX();
  const float z = EntityGOC()->Placement().mTranslation.GetZ() - target->Placement().mTranslation.GetZ();
  const float distanceSquared = x * x + 0.f + z * z;
  const float range = ideal + NActorTargeting::GetEntityRadius(mgr, *target);
  const float nearest = CMath::FastMax(0.f, range - 0.1f);
  const float farthest = range + 0.1f;
  return !(nearest * nearest <= distanceSquared && !(distanceSquared > farthest * farthest));
}

bool CCreatureDeployActionBehaviorGOC::IsAtIdealRange(CStateManager& mgr, const CFSMProperties& properties) const {
  const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return false;
  }
  const float ideal = mActionStack[mActionStack.size() - 1].mAction->GetIdealDistance();
  const float x = EntityGOC()->Placement().mTranslation.GetX() - target->Placement().mTranslation.GetX();
  const float z = EntityGOC()->Placement().mTranslation.GetZ() - target->Placement().mTranslation.GetZ();
  const float distanceSquared = x * x + 0.f + z * z;
  const float range = ideal + NActorTargeting::GetEntityRadius(mgr, *target);
  const float farthest = range + FLT_EPSILON;
  const float nearest = CMath::FastMax(0.f, range - 0.25f);
  return distanceSquared <= farthest * farthest && nearest * nearest <= distanceSquared;
}

bool CCreatureDeployActionBehaviorGOC::CanInterruptAction(CStateManager& mgr, const CFSMProperties& properties) const {
  return mCanInterruptAction;
}

bool CCreatureDeployActionBehaviorGOC::ShouldAbortExternalActionFSM(CStateManager& mgr,
                                                                    const CFSMProperties& properties) const {
  if (const CCreatureActionExternalFSM* const external =
          CCreatureActionExternalFSM::CastToConstPtr(GetCurrentAction())) {
    return external->IsAbortRequested();
  }
  return true;
}

bool CCreatureDeployActionBehaviorGOC::TimeNearTargetPosGT(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithReal32Data* const data = SLdrFSMEditorTriggerWithReal32Data::GetProperties(properties);
  return data != nullptr && mTimeNearTargetPos > data->mValue;
}

bool CCreatureDeployActionBehaviorGOC::AllowActionUseInNavigation(CStateManager& mgr,
                                                                  const CFSMProperties& properties) const {
  return mAllowActionUseInNavigation;
}

bool CCreatureDeployActionBehaviorGOC::CurrentActionTagIsValid(CStateManager& mgr,
                                                               const CFSMProperties& properties) const {
  return mActionTag.GetValue() != 0;
}

void CCreatureDeployActionBehaviorGOC::TrySelectAnyAction(CStateManager& mgr, const CFSMProperties& properties,
                                                          float dt) {
  if (!mDeployingAction && !ShouldDeployAction(mgr)) {
    if (ICreatureActionSelector* const selector = mSelector.get()) {
      TrySelectAction(mgr, *selector, mActions, NAI::EAction(-1), NAI::EAction(-1));
    }
  }
}

void CCreatureDeployActionBehaviorGOC::TrySelectActionFromCollection(CStateManager& mgr,
                                                                     const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithDataEnumValue* const data =
          SLdrFSMEditorFunctionWithDataEnumValue::GetProperties(properties)) {
    TrySelectActionFromCollection(mgr, data->xc_);
  }
}

bool CCreatureDeployActionBehaviorGOC::TrySelectActionFromCollection(CStateManager& mgr,
                                                                     const CDataEnumValue& collection) {
  if (!mDeployingAction && !ShouldDeployAction(mgr)) {
    for (const NCreatureAction::SCreatureActionCollection& it : mCollections) {
      if (it.mData->mId == collection) {
        if (ICreatureActionSelector* const selector = it.mSelector.get()) {
          return TrySelectAction(mgr, *selector, it.mActions, NAI::EAction(-1), NAI::EAction(-1));
        }
        return false;
      }
    }
  }
  return false;
}

void CCreatureDeployActionBehaviorGOC::SwitchToFollowUpAction(CStateManager& mgr, const CFSMProperties& properties,
                                                              float dt) {
  if (mFollowUpAction != nullptr) {
    const SActionState state = {mFollowUpAction, mFollowUpSelector, NAI::EAction(-1), NAI::EAction(-1)};
    mActionStack.push_back(state);
    mFollowUpAction = nullptr;
    mFollowUpSelector = nullptr;
  }
}

void CCreatureDeployActionBehaviorGOC::SequenceActionChooseNextAnim(CStateManager& mgr,
                                                                    const CFSMProperties& properties, float dt) {
  SequenceActionChooseNextAnim();
}

void CCreatureDeployActionBehaviorGOC::SequenceActionChooseNextAnim() {
  if (CCreatureActionAnimSequence* const sequence = ActionAs< CCreatureActionAnimSequence >(GetCurrentAction())) {
    sequence->ChooseNextAnim();
  }
}

void CCreatureDeployActionBehaviorGOC::LeapActionIssueJumpRequest(CStateManager& mgr, const CFSMProperties& properties,
                                                                  float dt) {
  LeapActionIssueJumpRequest(mgr);
}

void CCreatureDeployActionBehaviorGOC::LeapActionIssueJumpRequest(CStateManager& mgr) {
  if (CCreatureActionLeap* const leap = ActionAs< CCreatureActionLeap >(GetCurrentAction())) {
    leap->IssueJumpRequest(mgr);
  }
}

void CCreatureDeployActionBehaviorGOC::StartAction(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  StartAction(mgr);
}

void CCreatureDeployActionBehaviorGOC::StartAction(CStateManager& mgr) {
  if (ICreatureAction* const action = GetCurrentAction()) {
    action->OnStartedAction(mgr);
    if (ICreatureActionSelector* const selector = mActionStack.back().mSelector) {
      selector->OnStartedAction();
    }
    if (mActionStack.size() == 1) {
      mActionStarted = true;
    }
    for (const TActionCallback& callback : mStartedAction) {
      callback(mgr, *action);
    }
    SendActionEvent(mgr, skSE_ActionStarted, *action);
  }
}

void CCreatureDeployActionBehaviorGOC::PopAction(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  PopAction(mgr);
}

void CCreatureDeployActionBehaviorGOC::PopAction(CStateManager& mgr) {
  if (ICreatureAction* const action = GetCurrentAction()) {
    if (mActionStarted) {
      mTimeSinceLastAction = 0.f;
      action->OnEndedUsedAction(mgr);
      if (ICreatureActionSelector* const selector = mActionStack.back().mSelector) {
        selector->OnEndedUsedAction();
      }
      for (const TActionCallback& callback : mEndedUsedAction) {
        callback(mgr, *action);
      }
      SendActionEvent(mgr, skSE_ActionEndedUsed, *action);
    }
    action->OnEndedAction(mgr);
    for (const TActionCallback& callback : mEndedAction) {
      callback(mgr, *action);
    }
    mActionStack.pop_back();
    if (mActionStack.empty()) {
      mActionStarted = false;
      mFollowUpAction = nullptr;
    }
  }
}

void CCreatureDeployActionBehaviorGOC::ClearActionStack(CStateManager& mgr, const CFSMProperties& properties,
                                                        float dt) {
  ClearActionStack(mgr);
}

void CCreatureDeployActionBehaviorGOC::ClearActionStack(CStateManager& mgr) {
  while (!mActionStack.empty()) {
    PopAction(mgr);
  }
}

void CCreatureDeployActionBehaviorGOC::PushNextPatternAction(CStateManager& mgr, const CFSMProperties& properties,
                                                             float dt) {
  if (ICreatureActionPattern* const pattern = ActionAs< ICreatureActionPattern >(GetCurrentAction())) {
    if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
      pattern->TrySelectActionInPattern(mgr, CCreatureAccess(*EntityGOC()), CUseConditionTarget(*target));
    }
    if (const rstl::ncrc_ptr< ICreatureAction > action = pattern->CurrentAction()) {
      const SActionState state = {action.get(), mActionStack.back().mSelector, NAI::EAction(-1), NAI::EAction(-1)};
      mActionStack.push_back(state);
    }
  }
}

void CCreatureDeployActionBehaviorGOC::PopBackToActionPattern(CStateManager& mgr, const CFSMProperties& properties,
                                                              float dt) {
  while (!mActionStack.empty() && ICreatureActionPattern::CastToConstPtr(mActionStack.back().mAction) == nullptr) {
    PopAction(mgr);
  }
}

void CCreatureDeployActionBehaviorGOC::AdvanceToNextActionInPattern(CStateManager& mgr,
                                                                    const CFSMProperties& properties, float dt) {
  if (ICreatureActionPattern* const pattern = ActionAs< ICreatureActionPattern >(GetCurrentAction())) {
    pattern->AdvanceToNextAction(mgr);
  }
}

void CCreatureDeployActionBehaviorGOC::UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties,
                                                              float dt) {
  if (mPathFindId == kInvalidUniqueId || mNavigateBehaviorId == kInvalidUniqueId) {
    return;
  }
  const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return;
  }
  const ICreatureAction* const action = GetCurrentAction();
  if (action == nullptr) {
    return;
  }
  const float distance = action->GetIdealDistance() + NActorTargeting::GetEntityRadius(mgr, *target);
  rstl::optional_object< CVector3f > position;
  if (mCalculateNavigateTargetPosition) {
    position = mCalculateNavigateTargetPosition(mgr);
  } else if (const CCreaturePositioningGOC* const positioning = GetPositioningGOC(mgr)) {
    position = positioning->GetWaypointPosition();
  }
  if (!position.valid()) {
    CVector3f direction = EntityGOC()->Placement().mTranslation - target->Placement().mTranslation;
    direction.SetY(0.f);
    if (!direction.IsNormalizable()) {
      const CTransform4f& transform = EntityGOC()->Placement().mTransform;
      direction = CVector3f(-transform.Get(0, 2), 0.f, -transform.Get(2, 2));
    }
    direction.Normalize();
    position = target->Placement().mTranslation + direction * distance;
  }
  AdjustPositionHeightForAction(mgr, *target, *position);
  const CVector3f offset = EntityGOC()->Placement().mTranslation - *position;
  if (offset.MagSquared() <= skNearTargetDistanceSquared) {
    mTimeNearTargetPos += dt;
  } else {
    mTimeNearTargetPos = 0.f;
  }
  CCreatureNavigateBehaviorGOC* const navigation = NavigationBehavior(mgr);
  navigation->SetTargetPosition(*position);
  navigation->SetDesiredDistance(0.f);
  GetPathfindingComponent(mgr)->GetSearch()->SetObstructionTarget(GetTargetingComponent(mgr)->GetTargetId());
  if (mDeployingAction && navigation->IsActive()) {
    navigation->TryOverrideFinalPointPosition(mgr, *position);
  }
}

void CCreatureDeployActionBehaviorGOC::SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties,
                                                                float dt) {
  SetInitialLocomotionMode(mgr);
}

void CCreatureDeployActionBehaviorGOC::SetInitialLocomotionMode(CStateManager& mgr) {
  if (CCreatureNavigateBehaviorGOC* const navigation = NavigationBehavior(mgr)) {
    navigation->SetLocomotionMode(mgr,
                                  CPathFindNavigation::ELocomotionMode(navigation->SupportsDirectionalLocomotion()));
    const TUniqueId target = GetTargetingComponent(mgr)->GetTargetId();
    navigation->SetOrientationTarget(target);
  }
}

void CCreatureDeployActionBehaviorGOC::SetupExternalActionFSM(CStateManager& mgr, const CFSMProperties& properties,
                                                              float dt) {
  if (CCreatureActionExternalFSM* const external = ActionAs< CCreatureActionExternalFSM >(GetCurrentAction())) {
    external->SetupExternalActionFSM(mgr);
  }
}

void CCreatureDeployActionBehaviorGOC::RequestAbortExternalActionFSM(CStateManager& mgr,
                                                                     const CFSMProperties& properties, float dt) {
  if (CCreatureActionExternalFSM* const external = ActionAs< CCreatureActionExternalFSM >(GetCurrentAction())) {
    external->RequestAbort();
  }
}

void CCreatureDeployActionBehaviorGOC::EnableAllowActionUseInNavigation(CStateManager& mgr,
                                                                        const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithIntegerData* const data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    mAllowActionUseInNavigation = data->xc_ != 0;
  }
}

void CCreatureDeployActionBehaviorGOC::CancelAction(CStateManager& mgr, const CFSMProperties& properties, float dt) {}

void CCreatureDeployActionBehaviorGOC::SequenceAnimOneShot(CStateManager& mgr, EFSMStateMsg msg,
                                                           const CFSMProperties& properties, float dt) {
  if (CCreatureActionAnimSequence* const sequence = ActionAs< CCreatureActionAnimSequence >(GetCurrentAction())) {
    sequence->SequenceAnimOneShot(mgr, msg, properties, dt);
  }
}

void CCreatureDeployActionBehaviorGOC::SequenceAnimLooping(CStateManager& mgr, EFSMStateMsg msg,
                                                           const CFSMProperties& properties, float dt) {
  if (CCreatureActionAnimSequence* const sequence = ActionAs< CCreatureActionAnimSequence >(GetCurrentAction())) {
    sequence->SequenceAnimLooping(mgr, msg, properties, dt);
  }
}

void CCreatureDeployActionBehaviorGOC::LeapActionJump(CStateManager& mgr, EFSMStateMsg msg,
                                                      const CFSMProperties& properties, float dt) {
  if (CCreatureActionLeap* const leap = ActionAs< CCreatureActionLeap >(GetCurrentAction())) {
    leap->LeapActionJump(mgr, msg, properties, dt);
  }
}

void CCreatureDeployActionBehaviorGOC::DeployAction(CStateManager& mgr, EFSMStateMsg msg,
                                                    const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Deactivate) {
    mDeployingAction = false;
    ReleaseActionToken(mgr);
    if (mAttackManagerOutdated) {
      mAttackManagerOutdated = false;
      RefreshAttackManager(mgr);
    }
    ClearActionStack(mgr);
  } else if (msg == kFSM_Activate) {
    mDeployingAction = true;
    if (mSelectedAction.valid()) {
      mActionStack.push_back(*mSelectedAction);
      mSelectedAction.clear();
    }
    if (ICreatureAction* const action = GetCurrentAction()) {
      if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
        action->OnAttemptedAction(mgr, CCreatureAccess(*EntityGOC()), CUseConditionTarget(*target));
      }
      mHistory.push_front(action);
    }
    const TUniqueId target = GetTargetingComponent(mgr)->GetTargetId();
    if (const CPathFindGOC* const pathFind = GetPathfindingComponent(mgr)) {
      pathFind->GetSearch()->SetObstructionTarget(target);
    }
    mTimeNearTargetPos = 0.f;
  }
}

void CCreatureDeployActionBehaviorGOC::HandleAllowInterruptAttack(CStateManager& mgr, const CAnimUserNotify& notify) {
  mCanInterruptAction = notify.GetValue() == 1;
}

void CCreatureDeployActionBehaviorGOC::HandleSetIsAttacking(CStateManager& mgr, const CAnimUserNotify& notify) {
  SetAttacking(notify.GetValue() == 1);
}

void CCreatureDeployActionBehaviorGOC::HandleTrySelectAnyFollowUpAction(CStateManager& mgr,
                                                                        const CAnimUserNotify& notify) {
  switch (notify.GetValue()) {
  case 0:
    TrySelectFollowUpAction(mgr, 0xffffffff);
    break;
  case 1:
    mFollowUpCandidates = 0xffffffff;
    break;
  case 2:
    mFollowUpCandidates = 0;
    break;
  }
}

void CCreatureDeployActionBehaviorGOC::HandleTrySelectFollowUpAction(CStateManager& mgr,
                                                                     const CAnimUserNotify& notify) {
  const uint candidate = 1u << (notify.GetType() - 20081);
  switch (notify.GetValue()) {
  case 0:
    TrySelectFollowUpAction(mgr, candidate);
    break;
  case 1:
    mFollowUpCandidates |= candidate;
    break;
  case 2:
    mFollowUpCandidates &= ~candidate;
    break;
  }
}

ICreatureAction* CCreatureDeployActionBehaviorGOC::GetCurrentAction() const {
  return mActionStack.empty() ? nullptr : mActionStack[mActionStack.size() - 1].mAction;
}

void CCreatureDeployActionBehaviorGOC::TrySelectFollowUpAction(CStateManager& mgr, uint candidates) {
  if (mDeployingAction) {
    if (ICreatureAction* const action = GetCurrentAction()) {
      if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
        if (ICreatureAction* const followUp = action->TrySelectFollowUpAction(
                mgr, candidates, CCreatureAccess(*EntityGOC()), CUseConditionTarget(*target))) {
          mFollowUpAction = followUp;
          mFollowUpSelector = action->FollowUpActionSelector();
        }
      }
    }
  }
}

const CCreatureTargetingGOC* CCreatureDeployActionBehaviorGOC::GetTargetingComponent(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

bool CCreatureDeployActionBehaviorGOC::IsEligibleForNextAttackManager(CStateManager& mgr) const {
  const CAttackManagerGOC* const manager =
      CAttackManagerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNextAttackManagerId));
  return manager != nullptr && manager->IsAttackerEligible(mgr, *EntityGOC());
}

void CCreatureDeployActionBehaviorGOC::SetAttackManagerId(CStateManager& mgr, const TUniqueId id) {
  mAttackManagerId = id;
  if (CAttackManagerGOC* const manager = AttackManagerComponent(mgr)) {
    mAttackManagerConnection =
        manager->ConnectDeactivated({this, &CCreatureDeployActionBehaviorGOC::OnAttackManagerDeactivation});
  }
}

void CCreatureDeployActionBehaviorGOC::RequestActionToken(CStateManager& mgr, ICreatureAction& action) {
  if (!mDeployingAction) {
    const CDataEnumValue& token = action.GetCommonActionData().mTokenType;
    if (!(token == CDataEnumValue::Invalid())) {
      if (CAttackManagerGOC* const manager = AttackManagerComponent(mgr)) {
        const NCreatureAction::SActionTokenRequest request = {
            token,
            GetEntityUniqueId(),
            mAttackManagerAreaId,
            {this, &CCreatureDeployActionBehaviorGOC::OnActionTokenRequestResponse}};
        manager->RequestToken(mgr, request);
        mTokenRequestAction = &action;
      }
    }
  }
}

void CCreatureDeployActionBehaviorGOC::OnActionTokenRequestResponse(
    CStateManager& mgr, const CDataEnumValue& token, const NCreatureAction::SRequestTokenResult& result) {
  if (mTokenRequestAction != nullptr && mTokenRequestAction->GetCommonActionData().mTokenType == token) {
    mTokenRequestAction = nullptr;
    if (!result.mRefused) {
      ReleaseActionToken(mgr);
      mToken = result.mTokenId;
      mTokenTimeLeft = skTokenTime;
    }
  }
}

bool CCreatureDeployActionBehaviorGOC::TryAcquireActionToken(CStateManager& mgr, ICreatureAction& action) {
  const CDataEnumValue& token = action.GetCommonActionData().mTokenType;
  if (token == CDataEnumValue::Invalid()) {
    CancelActionTokenRequest(mgr);
    ReleaseActionToken(mgr);
    return true;
  }
  if (mToken != -1) {
    if (const CAttackManagerGOC* const manager = GetAttackManagerComponent(mgr)) {
      if (manager->GetTokenType(mAttackManagerAreaId, mToken) == token) {
        return true;
      }
      ReleaseActionToken(mgr);
    }
  }
  if (mTokenRequestAction != nullptr) {
    if (mTokenRequestAction->GetCommonActionData().mTokenType == token) {
      mTokenRequestAction = &action;
      return false;
    }
    CancelActionTokenRequest(mgr);
  }
  RequestActionToken(mgr, action);
  return false;
}

void CCreatureDeployActionBehaviorGOC::OnAttackManagerDeactivation(CStateManager& mgr, const TUniqueId next) {
  mNextAttackManagerId = next;
  if (mDeployingAction) {
    mAttackManagerOutdated = true;
  } else {
    RefreshAttackManager(mgr);
  }
}

bool CCreatureDeployActionBehaviorGOC::TrySelectAction(CStateManager& mgr, ICreatureActionSelector& selector,
                                                       const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions,
                                                       NAI::EAction action, NAI::EAction other) {
  return TrySelectActionInternal(mgr, actions, &selector, ICreatureActionSelector::kCS_Select, action, other);
}

bool CCreatureDeployActionBehaviorGOC::TrySelectAction(CStateManager& mgr, rstl::ncrc_ptr< ICreatureAction >& action) {
  const rstl::vector< rstl::ncrc_ptr< ICreatureAction > > actions(1, action);
  return TrySelectActionInternal(mgr, actions, nullptr, ICreatureActionSelector::kCS_Select, NAI::EAction(-1),
                                 NAI::EAction(-1));
}

bool CCreatureDeployActionBehaviorGOC::TrySelectActionInternal(
    CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions,
    ICreatureActionSelector* selector, ICreatureActionSelector::EConditionSet conditions, NAI::EAction teamAction,
    NAI::EAction other) {
  if (actions.empty()) {
    return false;
  }
  const CEntityGOC* const targetEntity = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
  if (targetEntity == nullptr) {
    return false;
  }
  if (NActorTargeting::ShouldNotAttack(mgr, *targetEntity)) {
    mSelectedAction.clear();
    CancelActionTokenRequest(mgr);
    ReleaseActionToken(mgr);
    return false;
  }
  const CCreatureAccess creature(*EntityGOC());
  const CUseConditionTarget target(*targetEntity);
  ICreatureAction* action = nullptr;
  if (selector != nullptr) {
    action = conditions == ICreatureActionSelector::kCS_Select
                 ? selector->TrySelectAction(mgr, actions, 0xffffffff, creature, target)
                 : selector->TrySelectUsableAction(mgr, actions, 0xffffffff, creature, target);
  } else if (ICreatureAction* const first = actions.front().get()) {
    if (conditions == ICreatureActionSelector::kCS_Select ? first->CanSelectAction(mgr, creature, target)
                                                          : first->CanUseAction(mgr, creature, target)) {
      action = first;
    }
  }
  if (action != nullptr) {
    if (mAttackManagerId == kInvalidUniqueId) {
      RefreshAttackManager(mgr);
    }
    if (!TryAcquireActionToken(mgr, *action)) {
      return false;
    }
    if (teamAction == NAI::EAction(-1)) {
      teamAction = NAI::EAction(action->GetCommonActionData().mTeamAIAction);
    }
    const SActionState state = {action, selector, teamAction, other};
    mSelectedAction = state;
    mSelectedFrame = mgr.GetFrameCount();
    return true;
  }
  if (mTokenRequestAction != nullptr) {
    for (const rstl::ncrc_ptr< ICreatureAction >& it : actions) {
      if (mTokenRequestAction == it.get()) {
        CancelActionTokenRequest(mgr);
        break;
      }
    }
  } else if (mSelectedAction.valid()) {
    for (const rstl::ncrc_ptr< ICreatureAction >& it : actions) {
      if (mSelectedAction->mAction == it.get()) {
        mSelectedAction.clear();
        ReleaseActionToken(mgr);
        break;
      }
    }
  }
  return false;
}

bool CCreatureDeployActionBehaviorGOC::TrySelectUsableAction(
    CStateManager& mgr, ICreatureActionSelector& selector,
    const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions, NAI::EAction action) {
  return TrySelectActionInternal(mgr, actions, &selector, ICreatureActionSelector::kCS_Use, action, NAI::EAction(-1));
}

bool CCreatureDeployActionBehaviorGOC::ShouldCancelActiveAction(const CStateManager& mgr) const {
  if (const ICreatureAction* const action = GetCurrentAction()) {
    if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
      return action->CanCancelAction(mgr, CCreatureAccess(*EntityGOC()), CUseConditionTarget(*target));
    }
  }
  return true;
}

ETypedefInterfaceType CCreatureDeployActionBehaviorGOC::GetCurrentActionType() const {
  const ICreatureAction* const action = GetCurrentAction();
  return action != nullptr ? action->GetType() : ETypedefInterfaceType(0);
}

int CCreatureDeployActionBehaviorGOC::GetCurrentActionAnimSet() const {
  const ICreatureAction* const action = GetCurrentAction();
  return action != nullptr ? action->GetActionAnimSet() : -1;
}

int CCreatureDeployActionBehaviorGOC::GetCurrentActionSequenceAnimType() const {
  const CCreatureActionAnimSequence* const sequence = CCreatureActionAnimSequence::CastToConstPtr(GetCurrentAction());
  return sequence != nullptr ? int(sequence->GetCurrentActionSequenceAnimType()) : -1;
}

const CCreaturePositioningGOC* CCreatureDeployActionBehaviorGOC::GetPositioningGOC(const CStateManager& mgr) const {
  return CCreaturePositioningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPositioningId));
}

const rstl::optional_object< float >
CCreatureDeployActionBehaviorGOC::AdjustPositionHeightForAction(const CStateManager& mgr, const CEntityGOC& target,
                                                                CVector3f& position) const {
  const CPathFindGOC* const pathFind = GetPathfindingComponent(mgr);
  float height = 0.f;
  if (pathFind->GetSearch()->GetHeightOfPointAboveMesh(position, height, 0.f, 0, 0) == 0) {
    position.SetY(position.GetY() - height);
  }
  if (!pathFind->GetSearch()->GetXC87()) {
    return rstl::optional_object< float >();
  }
  float above = static_cast< const SLdrPathFind& >(pathFind->GetProperties()).mPathFindNavigationParameters.x1c_;
  const ICreatureAction* const action = GetCurrentAction();
  if (action->GetCommonActionData().x9d_) {
    above = action->GetCommonActionData().mHeight;
  }
  pathFind->AdjustCreatureUp(mgr, position, &target, above);
  return above;
}

void CCreatureDeployActionBehaviorGOC::ConnectStartedAction(const TStartedActionCallback& callback) {
  rstl::reserve_more(mStartedAction, 1);
  mStartedAction.push_back(callback);
}

void CCreatureDeployActionBehaviorGOC::ConnectEndedUsedAction(const TEndedUsedActionCallback& callback) {
  rstl::reserve_more(mEndedUsedAction, 1);
  mEndedUsedAction.push_back(callback);
}

void CCreatureDeployActionBehaviorGOC::ConnectEndedAction(const TEndedActionCallback& callback) {
  rstl::reserve_more(mEndedAction, 1);
  mEndedAction.push_back(callback);
}

void CCreatureDeployActionBehaviorGOC::ConnectCalculateNavigateTargetPosition(
    const TCalculateNavigateTargetPositionCallback& callback) {
  mCalculateNavigateTargetPosition = callback;
}

bool CCreatureDeployActionBehaviorGOC::IsActionTokenAvailable(const CStateManager& mgr,
                                                              const CDataEnumValue& tokenType) const {
  if (const CAttackManagerGOC* const manager = GetAttackManagerComponent(mgr)) {
    if (mToken != -1 && manager->GetTokenType(mAttackManagerAreaId, mToken) == tokenType) {
      return true;
    }
    const NCreatureAction::SActionTokenQuery query = {tokenType, mAttackManagerAreaId};
    return manager->IsTokenAvailable(query);
  }
  return false;
}

const CAttackManagerGOC* CCreatureDeployActionBehaviorGOC::GetAttackManagerComponent(const CStateManager& mgr) const {
  return CAttackManagerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAttackManagerId));
}

const CPathFindGOC* CCreatureDeployActionBehaviorGOC::GetPathfindingComponent(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

void CCreatureDeployActionBehaviorGOC::SetAttacking(bool attacking) {
  mAttacking = attacking;
  if (attacking) {
    mTimeSinceStartedAttacking = 0.f;
  }
}

const rstl::ncrc_ptr< ICreatureAction >
CCreatureDeployActionBehaviorGOC::GetActionById(const CDataEnumValue& id) const {
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action->GetTypedefInterfaceType() != skActionReferenceType && action->GetCommonActionData().mAction == id) {
      return action;
    }
  }
  return rstl::ncrc_ptr< ICreatureAction >();
}

const CCreatureNavigateBehaviorGOC*
CCreatureDeployActionBehaviorGOC::GetNavigationBehavior(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigateBehaviorId));
}

// Also the messages meant for this one action.
inline void CCreatureDeployActionBehaviorGOC::SendActionEvent(CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                                              const ICreatureAction& action) {
  if (HasConnectedEvent(event)) {
    const NScriptMsg::SOriginator originator = OriginatorOf(*this);
    const SConnectionRange connections = GetConnectionRange(event, ETypedefInterfaceType(0xa62a133d));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (action.GetCommonActionData().mAction ==
          static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
      }
    }
  }
}

inline CAttackManagerGOC* CCreatureDeployActionBehaviorGOC::AttackManagerComponent(CStateManager& mgr) const {
  return const_cast< CAttackManagerGOC* >(GetAttackManagerComponent(mgr));
}

inline CCreatureNavigateBehaviorGOC* CCreatureDeployActionBehaviorGOC::NavigationBehavior(CStateManager& mgr) const {
  return const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationBehavior(mgr));
}

COMPONENT_CONSTRUCT(CCreatureDeployActionBehaviorGOC)
COMPONENT_SIZE(CCreatureDeployActionBehaviorGOC)
