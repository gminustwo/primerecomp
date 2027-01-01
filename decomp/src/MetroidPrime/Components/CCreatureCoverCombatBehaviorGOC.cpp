#include "MetroidPrime/Components/CCreatureCoverCombatBehaviorGOC.hpp"

#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAIPostOwnerGOC.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCoverPointGOC.hpp"
#include "MetroidPrime/Components/CCreatureChangePostureBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CLineOfSightGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NAI.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/NCreatureConditionUtils.hpp"
#include "MetroidPrime/NCreatureObstruction.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/NPosture.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureCoverCombatBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"

static const CCollisionFilterList skLineOfSightInclude(0x10000);
static const CCollisionFilterList skLineOfSightExclude(0x10002d);
static const NScriptMsg::EScriptLink skSL_SpawnInCover = {0x25ecc130}; // guess
static const uint kCIT_AIPost = 0xe5f0b0fd;

static const float skOnCoverPointDistanceSquared = 1.f;
static const float skOnEntryPointDistanceSquared = 0.25f;

static const NPosture::EPosture skCoverPostures[] = {NPosture::kP_Unknown1, NPosture::kP_Unknown7}; // by ELdrCoverType

static inline float Square(float value) {
  return value * value;
}

static inline CVector2f ForwardOnGround(const CEntityGOC& entity) {
  const CTransform4f& xf = entity.Placement().mTransform;
  return CVector2f(xf.Get(0, 2), xf.Get(2, 2));
}

// From b to a, without the height.
static inline CVector3f DirectionOnGround(const CVector3f& a, const CVector3f& b) {
  return CVector3f(a.GetX() - b.GetX(), 0.f, a.GetZ() - b.GetZ()).AsNormalizedOrZero();
}

inline CVector3f CCreatureCoverCombatBehaviorGOC::GetEntryPosition(const CCoverPointGOC& point,
                                                                   const CVector3f& direction) const {
  return point.EntityGOC()->Placement().mTranslation + direction * mEntryMethod->mDistance;
}

COMPONENT_CASTS_SOURCE(CCreatureCoverCombatBehaviorGOC, 0x9e73eb5d)

COMPONENT_TYPE_SOURCE(CCreatureCoverCombatBehaviorGOC, 0x9e73eb5d)

void CCreatureCoverCombatBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x4b34165f:
    OnAction_DisableAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x79607de6:
    OnAction_EnableCoverCombatBehavior(mgr, msg);
    break;
  case 0x90436015:
    OnAction_EnableAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xfdf73054:
    OnAction_DisableCoverCombatBehavior(mgr, msg);
    break;
  }
}

void CCreatureCoverCombatBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mAIPostChangedConnection.reset(nullptr);
  CancelCoverSearchRequest(mgr);
}

void CCreatureCoverCombatBehaviorGOC::OnAction_EnableAction(CStateManager& mgr, const CScriptMsg& msg,
                                                            const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
      if (action->GetCommonActionData().mAction == payload.mValue) {
        action->SetActionEnabled(true);
      }
    }
  }
}

void CCreatureCoverCombatBehaviorGOC::OnAction_DisableAction(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
      if (action->GetCommonActionData().mAction == payload.mValue) {
        action->SetActionEnabled(false);
      }
    }
  }
}

void CCreatureCoverCombatBehaviorGOC::OnAction_EnableCoverCombatBehavior(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = 1;
  }
}

void CCreatureCoverCombatBehaviorGOC::OnAction_DisableCoverCombatBehavior(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = 0;
  }
}

CCreatureCoverCombatBehaviorGOC::CCreatureCoverCombatBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureCoverCombatBehaviorGOC::Think)
, mAnimationControllerId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mDeployActionBehaviorId(kInvalidUniqueId)
, mTurnBehaviorId(kInvalidUniqueId)
, mNavigateBehaviorId(kInvalidUniqueId)
, mSteeringId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mPhysicsId(kInvalidUniqueId)
, mAIPostOwnerId(kInvalidUniqueId)
, mPostureBehaviorId(kInvalidUniqueId)
, mLineOfSightId(kInvalidUniqueId)
, mActionSelector(ICreatureActionSelector::BuildFromScriptData(
      InterfaceOf< SLdrICreatureActionSelector >(Properties< SLdrCreatureCoverCombatBehavior >().mActionSelector)))
, mLineOfSightFilter(CIncludeCollisionFilter(skLineOfSightInclude), CExcludeCollisionFilter(skLineOfSightExclude))
, mTimeWithoutLineOfSight(0.f)
, mTimeWithoutCover(0.f)
, mEntryMethod(nullptr)
, mEntryGridParameters(0.f, 0.f)
, mForcedTime(0.f)
, mEnabled(Properties< SLdrCreatureCoverCombatBehavior >().mStartsEnabled)
, mInCoverCombat(false)
, mMoveToCoverPoint(true)
, mExitRequested(false) {
  const SLdrCreatureCoverCombatBehavior& properties = Properties< SLdrCreatureCoverCombatBehavior >();
  mActions.reserve(properties.mActions.size());
  for (const rstl::rc_ptr< SLdrICreatureAction >& action : properties.mActions) {
    rstl::auto_ptr< ICreatureAction > made = ICreatureAction::BuildFromScriptData(action);
    mActions.push_back(rstl::ncrc_ptr< ICreatureAction >(made.owns() ? made.release() : nullptr));
  }
  mCoverPointConditions.reserve(properties.mCoverPointConditions.size());
  for (const rstl::rc_ptr< SLdrICreatureCondition >& condition : properties.mCoverPointConditions) {
    mCoverPointConditions.push_back(ICreatureCondition::BuildFromScriptData(condition));
  }
}

void CCreatureCoverCombatBehaviorGOC::Think(CStateManager& mgr, float dt) {
  if (ICreatureActionSelector* const selector = mActionSelector.get()) {
    selector->Update(dt);
  }
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action) {
      action->Update(mgr, dt);
    }
  }
}

CCreatureCoverCombatBehaviorGOC::~CCreatureCoverCombatBehaviorGOC() {}

void CCreatureCoverCombatBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureCoverCombatBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!SetupRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectCreatureFunctors(mgr);
  mEntryMethods.reserve(3);
  const CChar& character = GetAnimationControllerComponent(mgr)->GetAnimationController().GetChar();
  const float scale = EntityGOC()->Placement().mScale.GetZ();
  for (int method = 2; method <= 3; ++method) {
    const int anim =
        character
            .FindFirstPASAnimation(
                CPASAnimParmData(0x0ab8ec99, CPASAnimParm::FromEnum(2), CPASAnimParm::FromEnum(method)), 100.f)
            .second;
    if (anim != -1) {
      CCoordsNoScale movement;
      if (const CCoordsNoScale* const average = character.GetAverageMovement(anim, &movement)) {
        const CVector3f onGround(average->GetTranslation().GetX(), 0.f, average->GetTranslation().GetZ());
        const SEntryMethod entry = {method, scale * onGround.Magnitude()};
        mEntryMethods.push_back(entry);
      }
    }
  }
}

bool CCreatureCoverCombatBehaviorGOC::SetupRequiredComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  mDeployActionBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  mTurnBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTurnBehavior));
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
  mNavigateBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  mMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  mPhysicsId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_DynamicActorCollision));
  mAIPostOwnerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AIPostOwner));
  mPostureBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureChangePostureBehavior));
  mLineOfSightId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_LineOfSight)); // may be missing
  return mAnimationControllerId != kInvalidUniqueId && mTargetingId != kInvalidUniqueId &&
         mDeployActionBehaviorId != kInvalidUniqueId && mTurnBehaviorId != kInvalidUniqueId &&
         mSteeringId != kInvalidUniqueId && mNavigateBehaviorId != kInvalidUniqueId &&
         mMovementId != kInvalidUniqueId && mPathFindId != kInvalidUniqueId && mPhysicsId != kInvalidUniqueId &&
         mAIPostOwnerId != kInvalidUniqueId && mPostureBehaviorId != kInvalidUniqueId;
}

void CCreatureCoverCombatBehaviorGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureCoverCombatBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureCoverCombatBehaviorGOC::Reset});
  }
  if (CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), 0x81519976)) {
    health->ConnectDead({this, &CCreatureCoverCombatBehaviorGOC::HandleDead});
  }
  mAIPostChangedConnection =
      PostOwner(mgr).ConnectAIPostChanged({this, &CCreatureCoverCombatBehaviorGOC::HandleAssignedAIPostChanged});
}

const CAnimationControllerGOC*
CCreatureCoverCombatBehaviorGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

void CCreatureCoverCombatBehaviorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  NCreatureConditionUtils::InitializeConditionList(mgr, *EntityGOC(), mCoverPointConditions);
  NCreatureAction::InitializeActionList(mgr, *EntityGOC(), mActions);
}

void CCreatureCoverCombatBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (!active) {
    ReleaseCoverPoint(mgr);
    CancelCoverSearchRequest(mgr);
  }
  mThinkSlot.SetActive(active);
}

void CCreatureCoverCombatBehaviorGOC::ReleaseCoverPoint(CStateManager& mgr) {
  PostOwner(mgr).ReleasePost(mgr);
  CSteeringGOC& steering = Steering(mgr);
  steering.ConnectOverrideFaceTargetId(CSteeringGOC::TFaceTargetIdFunctor());
  steering.SetFaceTargetMode(CSteeringGOC::kFTM_None);
}

void CCreatureCoverCombatBehaviorGOC::ReleaseCoverPoint(CStateManager& mgr, const CFSMProperties& properties,
                                                        float dt) {
  ReleaseCoverPoint(mgr);
}

void CCreatureCoverCombatBehaviorGOC::CancelCoverSearchRequest(CStateManager& mgr) {
  if (mSearchRequest.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*mSearchRequest);
    mSearchRequest.clear();
  }
}

void CCreatureCoverCombatBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("CoverCombat_IsEnabled"), {this, &CCreatureCoverCombatBehaviorGOC::IsEnabled}},
      {FSM_NAME("CoverCombat_ShouldSpawnInCover"), {this, &CCreatureCoverCombatBehaviorGOC::ShouldSpawnInCover}},
      {FSM_NAME("CoverCombat_HasCoverPoint"), {this, &CCreatureCoverCombatBehaviorGOC::HasCoverPoint}},
      {FSM_NAME("CoverCombat_IsOnCoverPoint"), {this, &CCreatureCoverCombatBehaviorGOC::IsOnCoverPoint}},
      {FSM_NAME("CoverCombat_IsOnEntryMethodPoint"), {this, &CCreatureCoverCombatBehaviorGOC::IsOnEntryMethodPoint}},
      {FSM_NAME("CoverCombat_ShouldSearchForNewCoverPoint"),
       {this, &CCreatureCoverCombatBehaviorGOC::ShouldSearchForNewCoverPoint}},
      {FSM_NAME("CoverCombat_ShouldAbandonCoverPoint"),
       {this, &CCreatureCoverCombatBehaviorGOC::ShouldAbandonCoverPoint}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("CoverCombat_SpawnInCover"), {this, &CCreatureCoverCombatBehaviorGOC::SpawnInCover}},
      {FSM_NAME("CoverCombat_SearchForCoverPoint"), {this, &CCreatureCoverCombatBehaviorGOC::SearchForCoverPoint}},
      {FSM_NAME("CoverCombat_SetInitialNavigationTarget"),
       {this, &CCreatureCoverCombatBehaviorGOC::SetInitialNavigationTarget}},
      {FSM_NAME("CoverCombat_UpdateNavigationTarget"),
       {this, &CCreatureCoverCombatBehaviorGOC::UpdateNavigationTarget}},
      {FSM_NAME("CoverCombat_SetInitialLocomotionMode"),
       {this, &CCreatureCoverCombatBehaviorGOC::SetInitialLocomotionMode}},
      {FSM_NAME("CoverCombat_TrySelectAction"), {this, &CCreatureCoverCombatBehaviorGOC::TrySelectAction}},
      {FSM_NAME("CoverCombat_ReleaseCoverPoint"), {this, &CCreatureCoverCombatBehaviorGOC::ReleaseCoverPoint}},
      {FSM_NAME("CoverCombat_RequestExit"), {this, &CCreatureCoverCombatBehaviorGOC::RequestExit}},
      {FSM_NAME("CoverCombat_SetupCoverEntry"), {this, &CCreatureCoverCombatBehaviorGOC::SetupCoverEntry}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("CoverCombat_EnterCover"), {this, &CCreatureCoverCombatBehaviorGOC::EnterCover}},
      {FSM_NAME("CoverCombat_ExitCover"), {this, &CCreatureCoverCombatBehaviorGOC::ExitCover}},
      {FSM_NAME("CoverCombat_CoverIdle"), {this, &CCreatureCoverCombatBehaviorGOC::CoverIdle}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("CoverCombat"), {this, &CCreatureCoverCombatBehaviorGOC::CoverCombat}},
      {FSM_NAME("CoverCombat_OnCoverPoint"), {this, &CCreatureCoverCombatBehaviorGOC::OnCoverPoint}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

void CCreatureCoverCombatBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  ReleaseCoverPoint(mgr);
  CancelCoverSearchRequest(mgr);
  mEnabled = Properties< SLdrCreatureCoverCombatBehavior >().mStartsEnabled;
  mInCoverCombat = false;
  mMoveToCoverPoint = true;
  mExitRequested = false;
  mForcedTime = 0.f;
  mTimeWithoutLineOfSight = 0.f;
  mTimeWithoutCover = 0.f;
  mEntryMethod = nullptr;
  mEntryGridParameters = CVector2f(0.f, 0.f);
  if (ICreatureActionSelector* const selector = mActionSelector.get()) {
    selector->Reset();
  }
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action) {
      action->Reset();
    }
  }
}

void CCreatureCoverCombatBehaviorGOC::HandleDead(CStateManager& mgr) {
  ReleaseCoverPoint(mgr);
  CancelCoverSearchRequest(mgr);
}

void CCreatureCoverCombatBehaviorGOC::HandleAssignedAIPostChanged(CStateManager& mgr, const TUniqueId id) {
  mTimeWithoutLineOfSight = 0.f;
  mTimeWithoutCover = 0.f;
  mEntryMethod = nullptr;
  mForcedTime = 0.f;
  if (mInCoverCombat) {
    CSteeringGOC& steering = Steering(mgr);
    steering.ConnectOverrideFaceTargetId(CSteeringGOC::TFaceTargetIdFunctor());
    steering.SetFaceTargetMode(CSteeringGOC::kFTM_None);
  }
}

bool CCreatureCoverCombatBehaviorGOC::IsEnabled(CStateManager& mgr, const CFSMProperties& properties) const {
  return mEnabled;
}

bool CCreatureCoverCombatBehaviorGOC::ShouldSpawnInCover(CStateManager& mgr, const CFSMProperties& properties) const {
  if (HasLink(skSL_SpawnInCover)) {
    const TUniqueId id =
        FindOneLinkedComponent(mgr.GetObjectManager(), skSL_SpawnInCover, EComponentInterfaceType(kCIT_AIPost));
    const CCoverPointGOC* const point = CCoverPointGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
    if (point != nullptr && point->GetOwner() == kInvalidUniqueId) {
      return true;
    }
  }
  return false;
}

bool CCreatureCoverCombatBehaviorGOC::HasCoverPoint(CStateManager& mgr, const CFSMProperties& properties) const {
  return HasCoverPoint(mgr);
}

bool CCreatureCoverCombatBehaviorGOC::HasCoverPoint(const CStateManager& mgr) const {
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  return point != nullptr && point->IsReallyActive() && point->GetOwner() == GetEntityUniqueId();
}

bool CCreatureCoverCombatBehaviorGOC::IsOnCoverPoint(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsOnCoverPoint(mgr);
}

bool CCreatureCoverCombatBehaviorGOC::IsOnCoverPoint(const CStateManager& mgr) const {
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  return point != nullptr &&
         (point->EntityGOC()->Placement().mTranslation - EntityGOC()->Placement().mTranslation).MagSquared() <=
             skOnCoverPointDistanceSquared;
}

bool CCreatureCoverCombatBehaviorGOC::IsOnEntryMethodPoint(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsOnEntryMethodPoint(mgr);
}

bool CCreatureCoverCombatBehaviorGOC::IsOnEntryMethodPoint(CStateManager& mgr) const {
  if (mEntryMethod == nullptr) {
    return false;
  }
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  if (point == nullptr) {
    return false;
  }
  const CEntityGOC::SPlacement& pointPlacement = point->EntityGOC()->Placement();
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  CVector3f direction;
  if (mEntryMethod->mMethod == 3) {
    direction = pointPlacement.mTransform.GetColumn(2);
  } else {
    direction = DirectionOnGround(position, pointPlacement.mTranslation);
  }
  return (GetEntryPosition(*point, direction) - position).MagSquared() <= skOnEntryPointDistanceSquared;
}

bool CCreatureCoverCombatBehaviorGOC::ShouldSearchForNewCoverPoint(CStateManager& mgr,
                                                                   const CFSMProperties& properties) const {
  return !(mForcedTime > 0.f) && mTimeWithoutLineOfSight > 4.f;
}

bool CCreatureCoverCombatBehaviorGOC::ShouldAbandonCoverPoint(CStateManager& mgr,
                                                              const CFSMProperties& properties) const {
  if (!mEnabled) {
    return true;
  }
  if (mForcedTime > 0.f) {
    return false;
  }
  if (mExitRequested) {
    return true;
  }
  const SLdrCreatureCoverCombatBehavior& cover = Properties< SLdrCreatureCoverCombatBehavior >();
  if (cover.mAbandonWhenExposed && (mTimeWithoutCover > 0.25f || mTimeWithoutLineOfSight > 10.f)) {
    return true;
  }
  if (cover.mPathObstructionRadius > 0.f && GetNavigateBehavior(mgr)->IsActive()) {
    if (const CCoverPointGOC* const point = GetCoverPoint(mgr)) {
      NCreatureObstruction::SObstructedPathQueryOptions options(EntityGOC()->Placement().mTranslation,
                                                                point->EntityGOC()->Placement().mTranslation,
                                                                cover.mPathObstructionRadius);
      options.mFactions = NFaction::AllFactions(mgr);
      options.mIgnored.push_back(EntityGOC()->GetUniqueId());
      if (NCreatureObstruction::IsPathObstructed(mgr, options)) {
        return true;
      }
    }
  }
  return false;
}

void CCreatureCoverCombatBehaviorGOC::SpawnInCover(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  const TUniqueId id =
      FindOneLinkedComponent(mgr.GetObjectManager(), skSL_SpawnInCover, EComponentInterfaceType(kCIT_AIPost));
  CCoverPointGOC* const point =
      const_cast< CCoverPointGOC* >(CCoverPointGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id)));
  if (point != nullptr && PostOwner(mgr).TryReservePost(mgr, *point)) {
    const CTransform4f& xf = point->EntityGOC()->Placement().mTransform;
    const CQuaternion rotation = CQuaternion::LookAt(static_cast< const CUnitVector3f& >(CVector3f::skForwardVector),
                                                     CUnitVector3f(xf.Get(0, 2), xf.Get(1, 2), xf.Get(2, 2)),
                                                     CRelAngle::FromRadians(6.2831855f));
    const CTransform4f place = rotation.BuildTransform4f(xf.GetTranslation());
    Movement(mgr).Teleport(mgr, place, CPhysicsObject::kRP_Yes);
    PostureBehavior(mgr).SetPosture(mgr, skCoverPostures[point->GetCoverType()]);
  }
}

void CCreatureCoverCombatBehaviorGOC::SearchForCoverPoint(CStateManager& mgr, const CFSMProperties& properties,
                                                          float dt) {
  if (!mEnabled) {
    return;
  }
  if (!mSearchRequest.valid() || mSearchRequest->IsExpired(mgr)) {
    mSearchRequest =
        mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(GetUniqueId(), mgr, kAITT_FindCoverPoint, 0.f, 0.1f);
  }
  if (mSearchRequest.valid() && mSearchRequest->TryExecute(mgr)) {
    CCoverPointGOC* const point = DetermineBestCoverPoint(mgr);
    if (point != nullptr && point != GetCoverPoint(mgr)) {
      PostOwner(mgr).TryReservePost(mgr, *point);
    }
  }
}

void CCreatureCoverCombatBehaviorGOC::SetInitialNavigationTarget(CStateManager& mgr, const CFSMProperties& properties,
                                                                 float dt) {
  CCreatureNavigateBehaviorGOC& navigate = NavigateBehavior(mgr);
  if (const CCoverPointGOC* const point = GetCoverPoint(mgr)) {
    navigate.SetTargetPosition(point->EntityGOC()->Placement().mTranslation);
    navigate.SetDesiredDistance(0.f);
    DetermineCoverEntryMethod(mgr);
  }
}

void CCreatureCoverCombatBehaviorGOC::UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties,
                                                             float dt) {
  CCreatureNavigateBehaviorGOC& navigate = NavigateBehavior(mgr);
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  if (point == nullptr || mEntryMethod == nullptr || mEntryMethod->mMethod != 2) {
    return;
  }
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  const CVector3f direction = DirectionOnGround(position, point->EntityGOC()->Placement().mTranslation);
  static const CRelAngle skMaxAngle = CRelAngle::FromDegrees(45.f);
  if (CVector2f::IsAngleBetweenLessThan(CVector2f(direction.GetX(), direction.GetZ()),
                                        ForwardOnGround(*point->EntityGOC()), skMaxAngle)) {
    const CVector3f target = GetEntryPosition(*point, direction);
    static const float skMinDistanceSquared = Square(2.f);
    const float x = target.GetX() - position.GetX();
    const float z = target.GetZ() - position.GetZ();
    if (x * x + z * z > skMinDistanceSquared) {
      navigate.SetTargetPosition(target);
    }
  } else {
    navigate.SetTargetPosition(point->EntityGOC()->Placement().mTranslation);
    navigate.SetDesiredDistance(0.f);
  }
}

void CCreatureCoverCombatBehaviorGOC::SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties,
                                                               float dt) {
  CCreatureNavigateBehaviorGOC& navigate = NavigateBehavior(mgr);
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  if (point == nullptr) {
    return;
  }
  const SLdrCreatureCoverCombatBehavior& cover = Properties< SLdrCreatureCoverCombatBehavior >();
  if (mEntryMethod != nullptr ||
      (point->EntityGOC()->Placement().mTranslation - EntityGOC()->Placement().mTranslation).MagSquared() >=
          cover.mDirectionalDistance * cover.mDirectionalDistance) {
    navigate.SetLocomotionMode(mgr, CPathFindNavigation::kLM_Forward);
    navigate.OverrideMaxSpeed(mgr, NCreaturePasDefs::ELocomotionAnimation(2));
  } else {
    navigate.SetLocomotionMode(mgr, CPathFindNavigation::kLM_Directional);
    navigate.SetOrientationTarget(GetTargetingComponent(mgr)->GetTargetId());
    navigate.SetDirectionalLocoTurnToFaceTargetThreshold(CRelAngle::FromDegrees(cover.mDirectionalTurnThreshold));
  }
}

void CCreatureCoverCombatBehaviorGOC::TrySelectAction(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  CCreatureDeployActionBehaviorGOC* const deploy =
      const_cast< CCreatureDeployActionBehaviorGOC* >(GetDeployActionBehavior(mgr));
  if (ICreatureActionSelector* const selector = mActionSelector.get()) {
    if (!deploy->IsDeployingAction()) {
      deploy->TrySelectAction(mgr, *selector, mActions, NAI::EAction(2), NAI::EAction(-1));
    }
  }
}

void CCreatureCoverCombatBehaviorGOC::RequestExit(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mExitRequested = 1;
}

void CCreatureCoverCombatBehaviorGOC::SetupCoverEntry(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mEntryGridParameters = CVector2f(0.f, 0.f);
  if (mEntryMethod == nullptr) {
    return;
  }
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  if (point == nullptr) {
    return;
  }
  if (mEntryMethod->mMethod == 3) {
    if (IsOnEntryMethodPoint(mgr)) {
      mMoveToCoverPoint = false;
      return;
    }
  } else if (mEntryMethod->mMethod == 2) {
    const CVector3f& pointPosition = point->EntityGOC()->Placement().mTranslation;
    const CVector3f& position = EntityGOC()->Placement().mTranslation;
    const CVector3f direction = DirectionOnGround(position, pointPosition);
    const CVector3f entryPosition = GetEntryPosition(*point, direction);
    if ((entryPosition - position).MagSquared() <= skOnEntryPointDistanceSquared) {
      const CVector2f direction2(direction.GetX(), direction.GetZ());
      const float angle = CVector2f::GetAngleDiff(direction2, ForwardOnGround(*point->EntityGOC()));
      const CTransform4f& pointXf = point->EntityGOC()->Placement().mTransform;
      const float side = direction2.GetY() * -pointXf.Get(2, 0) - direction2.GetX() * pointXf.Get(0, 0);
      mEntryGridParameters.SetX(angle * (side >= 0.f ? 1.f : -1.f) * -57.295776f);
      CTransform4f xf = EntityGOC()->Placement().mTransform;
      xf.SetTranslation(pointPosition);
      if (!close_enough(entryPosition, pointPosition, 0.0001f)) {
        xf = CTransform4f::LookAt(entryPosition, pointPosition, CVector3f::skUpVector, 1.9073486e-06f);
      }
      Movement(mgr).Teleport(mgr, xf, CPhysicsObject::kRP_Yes);
      mMoveToCoverPoint = false;
      return;
    }
  } else {
    return;
  }
  mEntryMethod = nullptr;
}

void CCreatureCoverCombatBehaviorGOC::EnterCover(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                                 float dt) {
  if (msg == kFSM_Deactivate) {
    mMoveToCoverPoint = true;
    mEntryMethod = nullptr;
  } else if (msg == kFSM_Activate) {
    const NPosture::EPosture posture = skCoverPostures[GetCoverType(mgr)];
    PostureBehavior(mgr).RequestPosture(posture);
  }
  CAnimationControllerProxy& proxy = AnimationProxy(mgr);
  if (msg != kFSM_Deactivate && mEntryMethod != nullptr) {
    proxy.GetController().SetGridParameters(mEntryGridParameters);
    proxy.MasterSlaveGridParametersUpdate(mgr, msg, dt);
  }
  proxy.OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureCoverCombatBehaviorGOC::ExitCover(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                                float dt) {
  if (msg == kFSM_Activate) {
    mMoveToCoverPoint = false;
    CSteeringGOC& steering = Steering(mgr);
    steering.SetFaceTargetMode(CSteeringGOC::kFTM_None);
    steering.ConnectOverrideFaceTargetId(CSteeringGOC::TFaceTargetIdFunctor());
    PostureBehavior(mgr).RequestPosture(NPosture::kP_Unknown1);
  }
  AnimationProxy(mgr).OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureCoverCombatBehaviorGOC::CoverIdle(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                                float dt) {
  if (msg == kFSM_Activate) {
    if (GetCoverPoint(mgr) != nullptr) {
      CSteeringGOC& steering = Steering(mgr);
      steering.ConnectOverrideFaceTargetId({this, &CCreatureCoverCombatBehaviorGOC::GetCoverPointId});
      steering.SetFaceTargetMode(CSteeringGOC::kFTM_TargetsFacing);
    }
  }
  AnimationProxy(mgr).LoopingAnimation(mgr, msg, properties, dt);
}

void CCreatureCoverCombatBehaviorGOC::CoverCombat(CStateManager& mgr, EFSMStateMsg msg,
                                                  const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Activate) {
    mInCoverCombat = true;
    mExitRequested = false;
    if (const CCoverPointGOC* const point = GetCoverPoint(mgr)) {
      if (!IsCoverPointValidForCurrentTarget(mgr, *point, 0.f)) {
        ReleaseCoverPoint(mgr);
      }
    }
    CCreatureTargetingGOC& targeting = Targeting(mgr);
    if (CLineOfSightGOC* const sight = const_cast< CLineOfSightGOC* >(GetLineOfSightGOC(mgr))) {
      sight->PushGatherCheckedTargetsFunctor({&targeting, &CCreatureTargetingGOC::GatherTargetsForLineOfSight});
      sight->PushCustomCalculateLineOfSightFunctor({this, &CCreatureCoverCombatBehaviorGOC::CalculateHasLoSToTarget});
      sight->TryUpdateHasLineOfSight(mgr, EAITaskScheduling(0));
    }
  } else if (msg == kFSM_Update) {
    if (const CCoverPointGOC* const point = GetCoverPoint(mgr)) {
      if (point->CanProvideCoverForEntity(mgr, *EntityGOC())) {
        mTimeWithoutCover = 0.f;
      } else {
        mTimeWithoutCover += dt;
      }
    }
    if (const CLineOfSightGOC* const sight = GetLineOfSightGOC(mgr)) {
      if (sight->GetTimeWithLineOfSight(GetTargetingComponent(mgr)->GetTargetId()) > 0.f) {
        mTimeWithoutLineOfSight = 0.f;
        return;
      }
    }
    mTimeWithoutLineOfSight += dt;
  } else if (msg == kFSM_Deactivate) {
    mInCoverCombat = false;
    CCreatureTargetingGOC& targeting = Targeting(mgr);
    if (CLineOfSightGOC* const sight = const_cast< CLineOfSightGOC* >(GetLineOfSightGOC(mgr))) {
      sight->PopGatherCheckedTargetsFunctor({&targeting, &CCreatureTargetingGOC::GatherTargetsForLineOfSight});
      sight->PopCustomCalculateLineOfSightFunctor({this, &CCreatureCoverCombatBehaviorGOC::CalculateHasLoSToTarget});
    }
  }
}

void CCreatureCoverCombatBehaviorGOC::OnCoverPoint(CStateManager& mgr, EFSMStateMsg msg,
                                                   const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Activate) {
    mTimeWithoutCover = 0.f;
    mMoveToCoverPoint = true;
    CCreatureTurnBehaviorGOC& turn = TurnBehavior(mgr);
    turn.PushGetDesiredFaceDirOverrideFunctor({this, &CCreatureCoverCombatBehaviorGOC::GetDesiredFaceDir});
    turn.PushGetTurnThresholdOverrideFunctor({this, &CCreatureCoverCombatBehaviorGOC::GetTurnThreshold});
  } else if (msg == kFSM_Update) {
    mForcedTime = CMath::FastMax(0.f, mForcedTime - dt);
    if (mMoveToCoverPoint) {
      if (const CCoverPointGOC* const point = GetCoverPoint(mgr)) {
        CVector3f delta = point->EntityGOC()->Placement().mTranslation - EntityGOC()->Placement().mTranslation;
        const float distanceSquared = delta.GetX() * delta.GetX() + delta.GetZ() * delta.GetZ();
        if (dt > 0.f && distanceSquared <= 2.25f && !(__builtin_fabsf(distanceSquared) < 1e-05f)) {
          const float distance = delta.NormalizeOrZeroWithMagnitude();
          CTransform4f xf = EntityGOC()->Placement().mTransform;
          xf.AddTranslation(delta * CMath::FastMin(distance, dt * 6.f));
          Movement(mgr).Teleport(mgr, xf, CPhysicsObject::kRP_Yes);
        }
      }
    }
  } else if (msg == kFSM_Deactivate) {
    if (IsOnCoverPoint(mgr)) {
      ReleaseCoverPoint(mgr);
    }
    CCreatureTurnBehaviorGOC& turn = TurnBehavior(mgr);
    turn.PopGetDesiredFaceDirOverrideFunctor({this, &CCreatureCoverCombatBehaviorGOC::GetDesiredFaceDir});
    turn.PopGetTurnThresholdOverrideFunctor({this, &CCreatureCoverCombatBehaviorGOC::GetTurnThreshold});
  }
}

const CCoverPointGOC* CCreatureCoverCombatBehaviorGOC::GetCoverPoint(const CStateManager& mgr) const {
  return CCoverPointGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(GetAIPostOwnerComponent(mgr)->GetOwnedAIPostId()));
}

const CCreatureNavigateBehaviorGOC*
CCreatureCoverCombatBehaviorGOC::GetNavigateBehavior(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigateBehaviorId));
}

CCoverPointGOC* CCreatureCoverCombatBehaviorGOC::DetermineBestCoverPoint(CStateManager& mgr) {
  const SLdrCreatureCoverCombatBehavior& cover = Properties< SLdrCreatureCoverCombatBehavior >();
  const float radius = cover.mSearchRadius;
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  rstl::growable_reserved_vector< NCover::SScoredCoverPoint, 32 > candidates;
  CAABox bounds(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
  bounds.AccumulateBounds(position);
  const NActorTargeting::TPossibleTargets& targets = Targeting(mgr).CalculatePossibleTargetsList(mgr);
  bool allUpdated = true;
  TGameObjectIterator< TCoverPointList > it(mgr.ObjectManager().GameObjectSmallList(NGameObjectList::kSL_CoverPoints));
  while (CCoverPointGOC* const point = it.Next()) {
    if (!point->IsReallyActive()) {
      continue;
    }
    const CVector3f& pointPosition = point->EntityGOC()->Placement().mTranslation;
    if ((pointPosition - position).MagSquared() > radius * radius) {
      continue;
    }
    if (point->IsOnlyForFactions() &&
        !point->GetFactions().AnyMatchingSetBits(NFaction::GetFactions(mgr.GetObjectManager(), *EntityGOC()))) {
      continue;
    }
    if (!IsCoverPointValidForAnyTarget(mgr, *point, targets)) {
      continue;
    }
    // The game asks them, but nothing depends on the answers.
    for (int i = 0; i < mCoverPointConditions.size(); ++i) {
      if (const ICreatureCondition* const condition = mCoverPointConditions[i].get()) {
        NCreatureConditionUtils::CheckCreatureCondition(mgr, *condition, *EntityGOC(), point->EntityGOC(),
                                                        rstl::optional_object< CTransform4f >(),
                                                        rstl::optional_object< CTransform4f >());
      }
    }
    if (point->GetOwner() != kInvalidUniqueId && point->GetOwner() != GetEntityUniqueId()) {
      const CGameObjectComponent* const owner = mgr.GetObjectManager().GetComponentById(point->GetOwner());
      if (owner != nullptr && owner->EntityGOC() != nullptr) {
        // Only when its owner is farther away.
        const float distanceSquared = (position - pointPosition).MagSquared();
        const float ownerDistanceSquared = (owner->EntityGOC()->Placement().mTranslation - pointPosition).MagSquared();
        static const float skMinOwnerDistanceSquared = Square(3.f);
        if (ownerDistanceSquared < distanceSquared || ownerDistanceSquared < skMinOwnerDistanceSquared) {
          continue;
        }
      }
    }
    point->NotifyAIInterested();
    allUpdated &= point->HasBeenUpdatedRecently();
    if (cover.mIgnoreCoverLimits || point->CanProvideCoverForEntity(mgr, *EntityGOC())) {
      candidates.push_back(NCover::SScoredCoverPoint(*point));
      bounds.AccumulateBounds(GetFiringTransform(*point).GetTranslation());
    }
  }
  if (!allUpdated || candidates.size() == 0) {
    return nullptr;
  }
  for (NCover::SScoredCoverPoint& candidate : candidates) {
    PrioritizeCoverPoint(mgr, candidate);
  }
  rstl::sort(candidates.begin(), candidates.end());
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), bounds, kInvalidPhysicsObjectId, nearList);
  const CPathFindSearch* const search = GetPathfindingComponent(mgr)->GetSearch();
  const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return nullptr;
  }
  const CVector3f aim = NEntityUtils::CalculateAimTargetPosition(mgr, *target, -1, 0.f);
  for (const NCover::SScoredCoverPoint& candidate : candidates) {
    CCoverPointGOC* const point = candidate.mPoint;
    if (cover.mPathObstructionRadius > 0.f) {
      NCreatureObstruction::SObstructedPathQueryOptions options(position, point->EntityGOC()->Placement().mTranslation,
                                                                cover.mPathObstructionRadius);
      options.mFactions = NFaction::AllFactions(mgr);
      options.mIgnored.push_back(EntityGOC()->GetUniqueId());
      if (NCreatureObstruction::IsPathObstructed(mgr, options)) {
        continue;
      }
    }
    const CFixedLengthRay ray(GetSelfFiringFromTransform_LoS(*point, aim).GetTranslation(), aim);
    if (NPhysicsCollision::RayIntersection_Boolean(*mgr.PhysicsWorld(), nearList, ray, mLineOfSightFilter) != 0) {
      continue;
    }
    if (search->PathExists(position, point->EntityGOC()->Placement().mTranslation) == 0) {
      return point;
    }
  }
  return nullptr;
}

void CCreatureCoverCombatBehaviorGOC::ForceSelectCoverPoint(CStateManager& mgr, CCoverPointGOC& point) {
  if (point.GetOwner() != GetEntityUniqueId() && PostOwner(mgr).TryReservePost(mgr, point)) {
    mForcedTime = 3.f;
    DetermineCoverEntryMethod(mgr);
  }
}

void CCreatureCoverCombatBehaviorGOC::DetermineCoverEntryMethod(CStateManager& mgr) {
  CCreatureNavigateBehaviorGOC& navigate = NavigateBehavior(mgr);
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  if (point == nullptr) {
    return;
  }
  mEntryMethod = nullptr;
  const CPathFindSearch* const search = GetPathfindingComponent(mgr)->GetSearch();
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  const CVector3f& pointPosition = point->EntityGOC()->Placement().mTranslation;
  const CPhysicsObject* const object = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr);
  for (const SEntryMethod& entry : mEntryMethods) {
    if (entry.mMethod == 3) {
      if (GetPostureBehavior(mgr)->GetPosture() == NPosture::kP_Unknown7) {
        const CTransform4f& xf = EntityGOC()->Placement().mTransform;
        const CVector3f reached = position + xf.GetColumn(2) * entry.mDistance;
        if (close_enough(reached, pointPosition, 0.5f)) {
          mEntryMethod = &entry;
        }
      }
    } else if (entry.mMethod == 2) {
      static const float skMinDistanceSquared = Square(10.f);
      const float x = pointPosition.GetX() - position.GetX();
      const float z = pointPosition.GetZ() - position.GetZ();
      if (!(x * x + z * z < skMinDistanceSquared)) {
        const CVector3f direction = DirectionOnGround(position, pointPosition);
        static const CRelAngle skMaxAngle = CRelAngle::FromDegrees(45.f);
        if (CVector2f::IsAngleBetweenLessThan(CVector2f(direction.GetX(), direction.GetZ()),
                                              ForwardOnGround(*point->EntityGOC()), skMaxAngle)) {
          const CVector3f entryPosition = pointPosition + direction * entry.mDistance;
          if (search->PathExists(position, entryPosition) == 0) {
            const CFixedLengthRay ray(entryPosition + CVector3f(0.f, 1.f, 0.f),
                                      entryPosition + CVector3f(0.f, -1.f, 0.f));
            NPhysicsCollision::SRayResult result;
            if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, *object->GetState().GetCollisionFilter(),
                                                   object->GetId(), result) == NCollisionRayCast::kRR_Hit) {
              const float height = ray.GetStart().GetY() + result.mDistance * ray.GetDirection().GetY();
              if (__builtin_fabsf(height - point->EntityGOC()->Placement().mTranslation.GetY()) < 0.25f) {
                mEntryMethod = &entry;
                navigate.SetTargetPosition(entryPosition);
                return;
              }
            }
          }
        }
      }
    }
  }
}

bool CCreatureCoverCombatBehaviorGOC::IsCoverPointValidForAnyTarget(
    const CStateManager& mgr, const CCoverPointGOC& point, const NActorTargeting::TPossibleTargets& targets) const {
  if (targets.keys().size() == 0) {
    return true;
  }
  for (const NActorTargeting::SPossibleTarget& target : targets.values()) {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(target.mId);
    if (component != nullptr && component->EntityGOC() != nullptr &&
        IsCoverPointValidForTarget(mgr, point, *component->EntityGOC(),
                                   Properties< SLdrCreatureCoverCombatBehavior >().mMinTargetDistance)) {
      return true;
    }
  }
  return false;
}

CTransform4f CCreatureCoverCombatBehaviorGOC::GetFiringTransform(const CCoverPointGOC& point) const {
  const CTransform4f& xf = point.EntityGOC()->Placement().mTransform;
  if (point.GetCoverType() == 1) {
    return xf.AsTranslated(CVector3f(0.f, 1.f, 0.f) *
                           Properties< SLdrCreatureCoverCombatBehavior >().mFiringOffset.GetY());
  }
  return xf;
}

CTransform4f CCreatureCoverCombatBehaviorGOC::GetFiringTransform(const CStateManager& mgr) const {
  if (IsOnCoverPoint(mgr)) {
    if (const CCoverPointGOC* const point = GetCoverPoint(mgr)) {
      return GetFiringTransform(*point);
    }
  }
  return EntityGOC()->Placement().mTransform.AsTranslated(
      CVector3f(0.f, 1.f, 0.f) * Properties< SLdrCreatureCoverCombatBehavior >().mFiringOffset.GetY());
}

void CCreatureCoverCombatBehaviorGOC::PrioritizeCoverPoint(const CStateManager& mgr,
                                                           NCover::SScoredCoverPoint& point) const {
  NCover::PrioritizeCoverPoint_Distance(point, *EntityGOC(),
                                        Properties< SLdrCreatureCoverCombatBehavior >().mSearchRadius);
  NCover::PrioritizeCoverPoint_ScoringEntityFacing(point, *EntityGOC());
  if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
    NCover::PrioritizeCoverPoint_FacingCombatTarget(point, *target, GetFiringTransform(*point.mPoint));
  }
}

const CPathFindGOC* CCreatureCoverCombatBehaviorGOC::GetPathfindingComponent(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

const CCreatureTargetingGOC* CCreatureCoverCombatBehaviorGOC::GetTargetingComponent(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

CTransform4f CCreatureCoverCombatBehaviorGOC::GetSelfFiringFromTransform_LoS(const CCoverPointGOC& point,
                                                                             const CVector3f& target) const {
  const CEntityGOC::SPlacement& placement = point.EntityGOC()->Placement();
  const CVector3f& offset = Properties< SLdrCreatureCoverCombatBehavior >().mFiringOffset;
  if (point.GetCoverType() == 1) {
    const float x = target.GetX() - placement.mTranslation.GetX();
    const float z = target.GetZ() - placement.mTranslation.GetZ();
    if (x * x + z * z > offset.GetX() * offset.GetX() + offset.GetZ() * offset.GetZ() &&
        x * placement.mTransform.Get(0, 2) + z * placement.mTransform.Get(2, 2) >= 0.f) {
      CTransform4f xf = CTransform4f::LookAt(placement.mTranslation, target, CVector3f::skUpVector, 1.9073486e-06f);
      xf.MakeUpright();
      xf.SetTranslation(xf * offset);
      return xf;
    }
  }
  return placement.mTransform.AsTranslated(CVector3f(0.f, 1.f, 0.f) * offset.GetY());
}

CTransform4f CCreatureCoverCombatBehaviorGOC::GetSelfFiringFromTransform_LoS(const CStateManager& mgr,
                                                                             const CVector3f& target) const {
  if (IsOnCoverPoint(mgr)) {
    if (const CCoverPointGOC* const point = GetCoverPoint(mgr)) {
      return GetSelfFiringFromTransform_LoS(*point, target);
    }
  }
  return EntityGOC()->Placement().mTransform.AsTranslated(
      CVector3f(0.f, 1.f, 0.f) * Properties< SLdrCreatureCoverCombatBehavior >().mFiringOffset.GetY());
}

const CDynamicActorCollisionGOC* CCreatureCoverCombatBehaviorGOC::GetPhysicsComponent(const CStateManager& mgr) const {
  return CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhysicsId));
}

const CCreatureChangePostureBehaviorGOC*
CCreatureCoverCombatBehaviorGOC::GetPostureBehavior(const CStateManager& mgr) const {
  return CCreatureChangePostureBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPostureBehaviorId));
}

ELdrCoverType CCreatureCoverCombatBehaviorGOC::GetCoverType(const CStateManager& mgr) const {
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  return point != nullptr ? point->GetCoverType() : ELdrCoverType(1);
}

const TUniqueId CCreatureCoverCombatBehaviorGOC::GetCoverPointId(const CStateManager& mgr) const {
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  return point != nullptr ? point->GetEntityUniqueId() : kInvalidUniqueId;
}

bool CCreatureCoverCombatBehaviorGOC::IsCoverPointValidForCurrentTarget(const CStateManager& mgr,
                                                                        const CCoverPointGOC& point,
                                                                        float minDistance) const {
  if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
    return IsCoverPointValidForTarget(mgr, point, *target, minDistance);
  }
  return true;
}

const bool CCreatureCoverCombatBehaviorGOC::CalculateHasLoSToTarget(const CStateManager& mgr,
                                                                    const TUniqueId id) const {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return true;
  }
  const CEntityGOC& target = *component->EntityGOC();
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  if (point != nullptr && !IsCoverPointValidForTarget(mgr, *point, target, 0.f)) {
    return false;
  }
  const CTransform4f from =
      GetSelfFiringFromTransform_LoS(mgr, NEntityUtils::CalculateAimTargetPosition(mgr, target, -1, 0.f));
  return GetLineOfSightGOC(mgr)->CalculateHasLineOfSightForTarget(mgr, target, from);
}

const CLineOfSightGOC* CCreatureCoverCombatBehaviorGOC::GetLineOfSightGOC(const CStateManager& mgr) const {
  return CLineOfSightGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mLineOfSightId));
}

const rstl::optional_object< CVector3f > CCreatureCoverCombatBehaviorGOC::GetDesiredFaceDir(const CStateManager& mgr,
                                                                                            const float dt) const {
  if (mEntryMethod == nullptr || mEntryMethod->mMethod != 2) {
    if (const CCoverPointGOC* const point = GetCoverPoint(mgr)) {
      const CTransform4f& xf = point->EntityGOC()->Placement().mTransform;
      return xf.GetColumn(2);
    }
  }
  return rstl::optional_object< CVector3f >();
}

const CRelAngle CCreatureCoverCombatBehaviorGOC::GetTurnThreshold(const CStateManager& mgr) const {
  return CRelAngle::FromDegrees(Properties< SLdrCreatureCoverCombatBehavior >().mTurnThreshold);
}

const CAIPostOwnerGOC* CCreatureCoverCombatBehaviorGOC::GetAIPostOwnerComponent(const CStateManager& mgr) const {
  return CAIPostOwnerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAIPostOwnerId));
}

int CCreatureCoverCombatBehaviorGOC::GetCoverEntryMethod() const {
  return mEntryMethod != nullptr ? mEntryMethod->mMethod : 1;
}

int CCreatureCoverCombatBehaviorGOC::GetCoverTypeAnimParam(const CStateManager& mgr) const {
  const CCoverPointGOC* const point = GetCoverPoint(mgr);
  return point != nullptr ? point->GetCoverType() + 1 : 2;
}

bool CCreatureCoverCombatBehaviorGOC::IsCoverPointValidForTarget(const CStateManager& mgr, const CCoverPointGOC& point,
                                                                 const CEntityGOC& target, float minDistance) const {
  const SLdrCreatureCoverCombatBehavior& cover = Properties< SLdrCreatureCoverCombatBehavior >();
  const CVector3f from = GetFiringTransform(point).GetTranslation();
  const CVector3f delta = NEntityUtils::CalculateAimTargetPosition(mgr, target, -1, 0.f) - from;
  const CTransform4f xf = GetFiringTransform(point);
  if (!CVector2f::IsAngleBetweenLessThan(CVector2f(delta.GetX(), delta.GetZ()), CVector2f(xf.Get(0, 2), xf.Get(2, 2)),
                                         CRelAngle::FromDegrees(cover.mMaxTargetAngle))) {
    return false;
  }
  const float distanceSquared = delta.MagSquared();
  return !(distanceSquared < minDistance * minDistance) &&
         !(distanceSquared > cover.mMaxTargetDistance * cover.mMaxTargetDistance);
}

const CAnimationControllerProxy*
CCreatureCoverCombatBehaviorGOC::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId))
      ->GetProxy();
}

const CCreatureDeployActionBehaviorGOC*
CCreatureCoverCombatBehaviorGOC::GetDeployActionBehavior(const CStateManager& mgr) const {
  return CCreatureDeployActionBehaviorGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mDeployActionBehaviorId));
}

const CCreatureTurnBehaviorGOC* CCreatureCoverCombatBehaviorGOC::GetTurnBehavior(const CStateManager& mgr) const {
  return CCreatureTurnBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTurnBehaviorId));
}

const CSteeringGOC* CCreatureCoverCombatBehaviorGOC::GetSteeringComponent(const CStateManager& mgr) const {
  return CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId));
}

const CCreatureMovementGOC* CCreatureCoverCombatBehaviorGOC::GetMovementComponent(const CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId));
}

COMPONENT_CONSTRUCT(CCreatureCoverCombatBehaviorGOC)
COMPONENT_SIZE(CCreatureCoverCombatBehaviorGOC)
