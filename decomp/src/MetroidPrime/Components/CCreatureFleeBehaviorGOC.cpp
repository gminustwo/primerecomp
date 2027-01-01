#include "MetroidPrime/Components/CCreatureFleeBehaviorGOC.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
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
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "float.h"
#include "rstl/algorithm.hpp"

static const NScriptMsg::EScriptEvent skSE_StartedFleeing = {0xb8e8addc};     // guess
static const NScriptMsg::EScriptEvent skSE_StoppedFleeing = {0x95692f5f};     // guess
static const NScriptMsg::EScriptEvent skSE_ArrivedAtFleePoint = {0xbecd0c9f}; // guess
static const NScriptMsg::EScriptLink skSL_FleePoint = {0x22ada8b9};           // guess
static const CRelAngle skMaxAngleToPreviousTarget = CRelAngle::FromDegrees(55.f);
static const float skTimeToKeepDirection = 2.f;
static const float skFleeCheckStep = 45.f;

COMPONENT_CASTS_SOURCE(CCreatureFleeBehaviorGOC, 0x2ab5ef6f)

COMPONENT_TYPE_SOURCE(CCreatureFleeBehaviorGOC, 0x2ab5ef6f)

void CCreatureFleeBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x60580895:
    OnAction_Flee(mgr, msg);
    break;
  }
}

void CCreatureFleeBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CCreatureFleeBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAIPostChangedConnection.reset(nullptr);
}

void CCreatureFleeBehaviorGOC::OnAction_Flee(CStateManager& mgr, const CScriptMsg& msg) {
  mFleeRequested = true;
}

CCreatureFleeBehaviorGOC::CCreatureFleeBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mNavigateBehaviorId(kInvalidUniqueId)
, mSteeringId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mAIPostOwnerId(kInvalidUniqueId)
, mCreatureBaseId(kInvalidUniqueId)
, mFactions(Properties< SLdrCreatureFleeBehavior >().mFactionFlags.mFactions)
, mCondition(ICreatureCondition::BuildFromScriptData(
      InterfaceOf< SLdrICreatureCondition >(Properties< SLdrCreatureFleeBehavior >().x78_)))
, mLastFleeFrame(-1)
, x114_(0.f)
, mDelay(0.f)
, mTimesDamaged(0)
, mTimesFled(0)
, mFleeing(false)
, mFleeRequested(false)
, mEnabled(Properties< SLdrCreatureFleeBehavior >().xcc_) {}

CCreatureFleeBehaviorGOC::~CCreatureFleeBehaviorGOC() {}

void CCreatureFleeBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (CacheRequiredComponents(mgr)) {
    ConnectCreatureFunctors(mgr);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

bool CCreatureFleeBehaviorGOC::CacheRequiredComponents(const CStateManager& mgr) {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mNavigateBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
  mMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  mAIPostOwnerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AIPostOwner));
  mCreatureBaseId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureBase));
  return mAnimationControllerId != kInvalidUniqueId && mNavigateBehaviorId != kInvalidUniqueId &&
         mSteeringId != kInvalidUniqueId && mMovementId != kInvalidUniqueId && mPathFindId != kInvalidUniqueId &&
         mAIPostOwnerId != kInvalidUniqueId && mCreatureBaseId != kInvalidUniqueId;
}

void CCreatureFleeBehaviorGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureFleeBehaviorGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureFleeBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, entity, 0x81519976)) {
    health->ConnectDamaged({this, &CCreatureFleeBehaviorGOC::HandleDamaged});
    health->ConnectNotDamagedByContact({this, &CCreatureFleeBehaviorGOC::HandleNotDamagedByContact});
  }
  if (CCreatureArmorGOC* const armor = FindComponent< CCreatureArmorGOC >(mgr, entity, 0x1f969d66)) {
    armor->ConnectArmorDamaged({this, &CCreatureFleeBehaviorGOC::HandleDamaged});
  }
  mAIPostChangedConnection = const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerComponent(mgr))
                                 ->ConnectAIPostChanged({this, &CCreatureFleeBehaviorGOC::HandleAssignedAIPostChanged});
}

void CCreatureFleeBehaviorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (ICreatureCondition* const condition = mCondition.get()) {
    condition->Initialize(mgr, *EntityGOC());
  }
}

void CCreatureFleeBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerComponent(mgr))->ReleasePost(mgr);
  }
}

void CCreatureFleeBehaviorGOC::Flee(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  switch (msg) {
  case kFSM_Activate: {
    mFleeing = true;
    mFleeRequested = false;
    mTimesDamaged = 0;
    ++mTimesFled;
    const SLdrMinMaxDouble& delay = Properties< SLdrCreatureFleeBehavior >().mMinMaxDouble;
    mDelay = EntityGOC()->GetArea()->Random().RangeF(delay.mMin, delay.mMax);
    const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationComponent(mgr))
        ->SetDesiredDistance(Properties< SLdrCreatureFleeBehavior >().xb0_);
    QueueScriptMsgs(skSE_StartedFleeing, mgr);
    break;
  }
  case kFSM_Update:
    mDelay = CMath::NeonMax(mDelay - dt, 0.f);
    break;
  case kFSM_Deactivate:
    mFleeing = false;
    mPreviousTargetPos = mTargetPos;
    mTargetPos.clear();
    mLastFleeFrame = mgr.GetFrameCount();
    const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationComponent(mgr))->SetDesiredDistance(0.f);
    const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerComponent(mgr))->ReleasePost(mgr);
    QueueScriptMsgs(skSE_StoppedFleeing, mgr);
    break;
  }
}

bool CCreatureFleeBehaviorGOC::ShouldFlee(CStateManager& mgr, const CFSMProperties& properties) const {
  return ShouldFlee(mgr);
}

bool CCreatureFleeBehaviorGOC::ShouldFlee(const CStateManager& mgr) const {
  if (!IsReallyActive() || !mEnabled) {
    return false;
  }
  if (mFleeRequested) {
    return true;
  }
  const SLdrCreatureFleeBehavior& properties = Properties< SLdrCreatureFleeBehavior >();
  if (properties.xce_ && properties.x88_.size() != 0) {
    // How often it has to be hit, for each time it fled; the last number counts from then on.
    if (mTimesDamaged >= properties.x88_[rstl::min_val(properties.x88_.size() - 1, mTimesFled)]) {
      return true;
    }
  }
  if (const ICreatureCondition* const condition = mCondition.get()) {
    return NCreatureConditionUtils::CheckCreatureCondition(mgr, *condition, *EntityGOC(),
                                                           rstl::optional_object< CTransform4f >(),
                                                           rstl::optional_object< CTransform4f >());
  }
  return false;
}

void CCreatureFleeBehaviorGOC::HandleDamaged(CStateManager& mgr, const rstl::array< float, 5 >& damage,
                                             const float health, const TUniqueId id, const CDamageInfo& info,
                                             const TUniqueId originator) {
  if (NDamageUtil::GetTotalDamage(damage) > 0.f) {
    ++mTimesDamaged;
  }
}

void CCreatureFleeBehaviorGOC::HandleNotDamagedByContact(CStateManager& mgr) {
  if (Properties< SLdrCreatureFleeBehavior >().xcf_) {
    ++mTimesDamaged;
  }
}

bool CCreatureFleeBehaviorGOC::IsDelayed(CStateManager& mgr, const CFSMProperties& properties) const {
  return mDelay > 0.f;
}

bool CCreatureFleeBehaviorGOC::HasTargetPos(CStateManager& mgr, const CFSMProperties& properties) const {
  return mTargetPos.valid();
}

bool CCreatureFleeBehaviorGOC::IsAtTargetPos(const CStateManager& mgr) const {
  return mTargetPos.valid() && GetNavigationComponent(mgr)->IsWithinDesiredDistance();
}

const CCreatureNavigateBehaviorGOC* CCreatureFleeBehaviorGOC::GetNavigationComponent(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigateBehaviorId));
}

bool CCreatureFleeBehaviorGOC::CanExit(CStateManager& mgr, const CFSMProperties& properties) const {
  return CanExit(mgr);
}

bool CCreatureFleeBehaviorGOC::CanExit(const CStateManager& mgr) const {
  if (IsAtTargetPos(mgr)) {
    if (GetAIPostOwnerComponent(mgr)->OwnsPost()) {
      return true;
    }
    NCreatureObstruction::SObstructedPointQueryOptions options(EntityGOC()->Placement().mTranslation,
                                                               Properties< SLdrCreatureFleeBehavior >().xc4_);
    options.mFactions = mFactions;
    options.mIgnored.push_back(EntityGOC()->GetUniqueId());
    return !NCreatureObstruction::IsPointObstructed(mgr, options);
  }
  return false;
}

const CAIPostOwnerGOC* CCreatureFleeBehaviorGOC::GetAIPostOwnerComponent(const CStateManager& mgr) const {
  return CAIPostOwnerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAIPostOwnerId));
}

bool CCreatureFleeBehaviorGOC::IsFleeing(CStateManager& mgr, const CFSMProperties& properties) const {
  return mFleeing;
}

void CCreatureFleeBehaviorGOC::TryPickTargetPos(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  const CVector3f position = EntityGOC()->Placement().mTransform.GetTranslation();
  if (!TryToPickFleePoint(mgr, position)) {
    FleeInRandomDirection(mgr, position);
  }
}

bool CCreatureFleeBehaviorGOC::TryToPickFleePoint(CStateManager& mgr, const CVector3f& position) {
  mTargetPos.clear();
  if (FindLinkedFleePoint(mgr, position) || FindUnlinkedFleePoint(mgr, position)) {
    if (const IAIPostGOC* const post = GetAIPostOwnerComponent(mgr)->GetOwnedAIPost(mgr)) {
      mTargetPos = post->EntityGOC()->Placement().mTranslation;
    }
  }
  return mTargetPos.valid();
}

bool CCreatureFleeBehaviorGOC::FleeInRandomDirection(CStateManager& mgr, const CVector3f& position) {
  const CVector3f check = GetInitialFleeCheckDirection(mgr);
  const CVector3f direction = CVector3f(check.GetX(), 0.f, check.GetZ()).AsNormalizedOrZero();
  const float step = CMath::CeilingF(skFleeCheckStep);
  // To both sides in turn, farther and farther from the first one.
  for (int i = 0; i < 8; ++i) {
    const float degrees = step * CMath::CeilingF(float(i) * 0.5f);
    const CVector3f target =
        position + CTransform4f::RotateY(CRelAngle::FromDegrees((i & 1) != 0 ? -degrees : degrees)) * direction *
                       Properties< SLdrCreatureFleeBehavior >().xb8_;
    if (CanFleeTo(mgr, target)) {
      mTargetPos = target;
      return true;
    }
  }
  return false;
}

void CCreatureFleeBehaviorGOC::UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (mTargetPos.valid()) {
    CCreatureNavigateBehaviorGOC* const navigation =
        const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigationComponent(mgr));
    navigation->SetTargetPosition(*mTargetPos);
    navigation->SetDesiredDistance(Properties< SLdrCreatureFleeBehavior >().xb0_);
    navigation->SetLocomotionMode(mgr, CPathFindNavigation::ELocomotionMode(0));
  }
}

void CCreatureFleeBehaviorGOC::NotifyArrivedAtFleePoint(CStateManager& mgr, const CFSMProperties& properties,
                                                        float dt) {
  QueueScriptMsgs(skSE_ArrivedAtFleePoint, mgr);
}

bool CCreatureFleeBehaviorGOC::CanFleeTo(const CStateManager& mgr, const CVector3f& position) const {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  {
    NCreatureObstruction::SObstructedPathQueryOptions options(xf.GetTranslation(), position,
                                                              Properties< SLdrCreatureFleeBehavior >().xbc_);
    options.mFactions = NFaction::AllFactions(mgr);
    options.mIgnored.push_back(EntityGOC()->GetUniqueId());
    if (NCreatureObstruction::IsPathObstructed(mgr, options)) {
      return false;
    }
  }
  {
    NCreatureObstruction::SObstructedPointQueryOptions options(position, Properties< SLdrCreatureFleeBehavior >().xc0_);
    options.mFactions = mFactions;
    options.mIgnored.push_back(EntityGOC()->GetUniqueId());
    if (NCreatureObstruction::IsPointObstructed(mgr, options)) {
      return false;
    }
  }
  {
    NCreatureObstruction::SObstructedPointQueryOptions options(position,
                                                               GetCreatureBaseComponent(mgr)->GetCollisionRadius());
    options.mFactions = NFaction::AllFactions(mgr);
    options.mIgnored.push_back(EntityGOC()->GetUniqueId());
    if (NCreatureObstruction::IsPointObstructed(mgr, options)) {
      return false;
    }
  }
  const CPathFindSearch* const search = GetPathFindComponent(mgr)->GetSearch();
  const CVector3f delta(position.GetX() - xf.Get(0, 3), 0.f, position.GetZ() - xf.Get(2, 3));
  const float distance = delta.Magnitude();
  if (close_enough(distance, 0.f)) {
    return true;
  }
  const float scale = 1.f / distance;
  const CUnitVector3f direction(scale * delta.GetX(), scale * delta.GetY(), scale * delta.GetZ());
  return !search->NavMeshRayCast(xf.GetTranslation(), direction, distance, search->GetMaxSearchRadiusOutsideRegion())
              .mHit;
}

const CCreatureBaseGOC* CCreatureFleeBehaviorGOC::GetCreatureBaseComponent(const CStateManager& mgr) const {
  return CCreatureBaseGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureBaseId));
}

const CPathFindGOC* CCreatureFleeBehaviorGOC::GetPathFindComponent(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

CVector3f CCreatureFleeBehaviorGOC::GetInitialFleeCheckDirection(const CStateManager& mgr) const {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const CVector3f position = xf.GetTranslation();
  const SLdrCreatureFleeBehavior& properties = Properties< SLdrCreatureFleeBehavior >();
  if (properties.xcd_) {
    bool far = !(properties.xc8_ > 0.f);
    if (!far) {
      if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
        far = (player->Placement().mTranslation - position).MagSquared() > properties.xc8_ * properties.xc8_;
      }
    }
    if (far) {
      if (mTargetPos.valid()) {
        return *mTargetPos - position;
      }
      if (mPreviousTargetPos.valid() && mLastFleeFrame != -1 &&
          CGameArchitectureSupport::GetSimulationTimeStep() * float(uint(mgr.GetFrameCount() - mLastFleeFrame)) <=
              skTimeToKeepDirection) {
        const CVector3f direction = *mPreviousTargetPos - position;
        if (CVector2f::IsAngleBetweenLessThan(CVector2f(direction.GetX(), direction.GetZ()),
                                              CVector2f(xf.Get(0, 2), xf.Get(2, 2)), skMaxAngleToPreviousTarget)) {
          return direction;
        }
      }
      if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
        return player->Placement().mTranslation - position;
      }
    }
  }
  const CEntityGOC* nearest = nullptr;
  float distance = FLT_MAX;
  if (mFactions.AnyMatchingSetBits(NFaction::NonPlayer(mgr))) {
    TGameObjectIterator< TCreatureBaseList > it(
        mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures));
    while (const CCreatureBaseGOC* const creature = it.Next()) {
      const CEntityGOC* const entity = creature->EntityGOC();
      if (entity->GetUniqueId() != EntityGOC()->GetUniqueId()) {
        const float to = (entity->Placement().mTranslation - position).MagSquared();
        if (to < distance) {
          distance = to;
          nearest = entity;
        }
      }
    }
  }
  if (mFactions.AnyMatchingSetBits(NFaction::Player(mgr))) {
    if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
      if ((player->Placement().mTranslation - position).MagSquared() < distance) {
        nearest = player;
      }
    }
  }
  if (nearest != nullptr) {
    return position - nearest->Placement().mTranslation;
  }
  return CVector3f(xf.Get(0, 2), xf.Get(1, 2), xf.Get(2, 2));
}

const CAnimationControllerGOC*
CCreatureFleeBehaviorGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CSteeringGOC* CCreatureFleeBehaviorGOC::GetSteeringComponent(const CStateManager& mgr) const {
  return CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId));
}

const CCreatureMovementGOC* CCreatureFleeBehaviorGOC::GetMovementComponent(const CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId));
}

void CCreatureFleeBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Flee_ShouldFlee"), {this, &CCreatureFleeBehaviorGOC::ShouldFlee}},
      {FSM_NAME("Flee_IsDelayed"), {this, &CCreatureFleeBehaviorGOC::IsDelayed}},
      {FSM_NAME("Flee_HasTargetPos"), {this, &CCreatureFleeBehaviorGOC::HasTargetPos}},
      {FSM_NAME("Flee_CanExit"), {this, &CCreatureFleeBehaviorGOC::CanExit}},
      {FSM_NAME("Flee_IsFleeing"), {this, &CCreatureFleeBehaviorGOC::IsFleeing}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Flee_TryPickTargetPos"), {this, &CCreatureFleeBehaviorGOC::TryPickTargetPos}},
      {FSM_NAME("Flee_UpdateNavigationTarget"), {this, &CCreatureFleeBehaviorGOC::UpdateNavigationTarget}},
      {FSM_NAME("Flee_NotifyArrivedAtFleePoint"), {this, &CCreatureFleeBehaviorGOC::NotifyArrivedAtFleePoint}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("Flee"), {this, &CCreatureFleeBehaviorGOC::Flee}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

void CCreatureFleeBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mLastFleeFrame = -1;
  mTargetPos.clear();
  mPreviousTargetPos.clear();
  mFleeRequested = false;
  x114_ = 0.f;
  mDelay = 0.f;
  mTimesDamaged = 0;
  mTimesFled = 0;
}

void CCreatureFleeBehaviorGOC::HandleAssignedAIPostChanged(CStateManager& mgr, const TUniqueId id) {
  if (mFleeing) {
    mTargetPos.clear();
  }
}

bool CCreatureFleeBehaviorGOC::FindLinkedFleePoint(CStateManager& mgr, const CVector3f& position) {
  FindLinkedComponents_if(mgr.GetObjectManager(), skSL_FleePoint, EComponentInterfaceType(0xe5f0b0fd),
                          NEntityUtils::CIsActiveEntityPredicate(), mLinkedFleePoints);
  rstl::sort(mLinkedFleePoints.begin(), mLinkedFleePoints.end(), NEntityUtils::SSortByDistancePredicate(position, mgr));
  for (const TUniqueId id : mLinkedFleePoints) {
    if (CFleePointGOC* const point = CFleePointGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      const CVector3f target = point->EntityGOC()->Placement().mTranslation;
      if (point->CanBeReservedBy(GetEntityUniqueId()) && CanFleeTo(mgr, target)) {
        return const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerComponent(mgr))->TryReservePost(mgr, *point);
      }
    }
  }
  return false;
}

bool CCreatureFleeBehaviorGOC::FindUnlinkedFleePoint(CStateManager& mgr, const CVector3f& position) {
  const float range = Properties< SLdrCreatureFleeBehavior >().xb4_;
  bool found = false;
  float distance = range * range;
  TGameObjectIterator< TFleePointList > it(mgr.ObjectManager().GameObjectSmallList(NGameObjectList::kSL_FleePoints));
  while (CFleePointGOC* const point = it.Next()) {
    if (!point->IsReallyActive() || !point->CanBeReservedBy(GetEntityUniqueId())) {
      continue;
    }
    if (rstl::find(mLinkedFleePoints.begin(), mLinkedFleePoints.end(), point->GetUniqueId()) !=
        mLinkedFleePoints.end()) {
      continue;
    }
    const CVector3f target = point->EntityGOC()->Placement().mTranslation;
    const float to = (target - position).MagSquared();
    if (!(to > distance) && CanFleeTo(mgr, target)) {
      const bool reserved = const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerComponent(mgr))->TryReservePost(mgr, *point);
      if (reserved) {
        distance = to;
      }
      found |= reserved;
    }
  }
  return found;
}

COMPONENT_CONSTRUCT(CCreatureFleeBehaviorGOC)
COMPONENT_SIZE(CCreatureFleeBehaviorGOC)
