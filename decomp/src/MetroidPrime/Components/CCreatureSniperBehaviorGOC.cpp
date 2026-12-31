#include "MetroidPrime/Components/CCreatureSniperBehaviorGOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CAIPostOwnerGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CLineOfSightGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CSniperPointGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureObstruction.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureSniperBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSniperPoint.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"
#include "float.h"
#include "rstl/algorithm.hpp"
#include "rstl/reserved_vector.hpp"

static const float skLongTime = 999999.f;
static const float skOnSniperPointDistanceSquared = 0.2f * 0.2f;
static const float skKeepSniperPointDistanceSquared = 15.f * 15.f;

static const NScriptMsg::EScriptLink skSL_SniperPoint = {0xb4318cb4};         // guess
static const NScriptMsg::EScriptEvent skSE_ReachedSniperPoint = {0xa6ed3553}; // guess

static inline CSniperPointGOC* FindSniperPoint(CStateManager& mgr, const TUniqueId id) {
  const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  return component != nullptr && component->EntityGOC() != nullptr
             ? FindComponent< CSniperPointGOC >(mgr, *component->EntityGOC(), kGOC_SniperPoint)
             : nullptr;
}

inline CSniperPointGOC* CCreatureSniperBehaviorGOC::SniperPoint(const CStateManager& mgr) const {
  return const_cast< CSniperPointGOC* >(GetSniperPoint(mgr));
}

COMPONENT_CASTS_SOURCE(CCreatureSniperBehaviorGOC, 0xd8a9f583)

COMPONENT_TYPE_SOURCE(CCreatureSniperBehaviorGOC, 0xd8a9f583)

void CCreatureSniperBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CCreatureSniperBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  MarkLinkedSniperPoints(mgr, false);
  mAIPostChangedConnection.reset(nullptr);
  CancelTaskRequests(mgr);
}

CCreatureSniperBehaviorGOC::CCreatureSniperBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mTargetingId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mNavigateBehaviorId(kInvalidUniqueId)
, mAIPostOwnerId(kInvalidUniqueId)
, mLineOfSightId(kInvalidUniqueId)
, mTimeWithoutLineOfSight(0.f)
, mTimeWithoutPoint(0.f)
, mLocomotionTime(skLongTime)
, mSniping(false)
, mMarkedLinkedPoints(false)
, mNotifiedReached(false)
, mHasLineOfSight(false) {}

CCreatureSniperBehaviorGOC::~CCreatureSniperBehaviorGOC() {}

void CCreatureSniperBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (SetupRequiredComponents()) {
    ConnectCreatureFunctors(mgr);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

bool CCreatureSniperBehaviorGOC::SetupRequiredComponents() {
  mTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  mNavigateBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  mAIPostOwnerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AIPostOwner));
  mLineOfSightId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_LineOfSight));
  return mTargetingId != kInvalidUniqueId && mPathFindId != kInvalidUniqueId &&
         mNavigateBehaviorId != kInvalidUniqueId && mAIPostOwnerId != kInvalidUniqueId &&
         mLineOfSightId != kInvalidUniqueId;
}

void CCreatureSniperBehaviorGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureSniperBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureSniperBehaviorGOC::Reset});
  }
  mAIPostChangedConnection =
      const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerComponent(mgr))
          ->ConnectAIPostChanged({this, &CCreatureSniperBehaviorGOC::HandleAssignedAIPostChanged});
  const_cast< CCreatureTargetingGOC* >(GetTargetingComponent(mgr))
      ->ConnectOnTargetChanged({this, &CCreatureSniperBehaviorGOC::HandleOnTargetChanged});
}

void CCreatureSniperBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Sniper_HasSniperPoints"), {this, &CCreatureSniperBehaviorGOC::HasSniperPoints}},
      {FSM_NAME("Sniper_HasLinkedSniperPoints"), {this, &CCreatureSniperBehaviorGOC::HasLinkedSniperPoints}},
      {FSM_NAME("Sniper_HasAssignedSniperPoint"), {this, &CCreatureSniperBehaviorGOC::HasAssignedSniperPoint}},
      {FSM_NAME("Sniper_IsOnAssignedSniperPoint"), {this, &CCreatureSniperBehaviorGOC::IsOnAssignedSniperPoint}},
      {FSM_NAME("Sniper_ShouldNavigateToSniperPoint"),
       {this, &CCreatureSniperBehaviorGOC::ShouldNavigateToSniperPoint}},
      {FSM_NAME("Sniper_ShouldExitBehavior"), {this, &CCreatureSniperBehaviorGOC::ShouldExitBehavior}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Sniper_UpdateNavigationTarget"), {this, &CCreatureSniperBehaviorGOC::UpdateNavigationTarget}},
      {FSM_NAME("Sniper_SetInitialLocomotionMode"), {this, &CCreatureSniperBehaviorGOC::SetInitialLocomotionMode}},
      {FSM_NAME("Sniper_NotifyReachedSniperPoint"), {this, &CCreatureSniperBehaviorGOC::NotifyReachedSniperPoint}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("Sniper"), {this, &CCreatureSniperBehaviorGOC::Sniper}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

void CCreatureSniperBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  ReleaseSniperPoint(mgr);
  MarkLinkedSniperPoints(mgr, false);
  CancelTaskRequests(mgr);
  mTimeWithoutLineOfSight = 0.f;
  mTimeWithoutPoint = 0.f;
  mLocomotionTime = skLongTime;
  mSniping = false;
  mNotifiedReached = false;
  mHasLineOfSight = false;
}

void CCreatureSniperBehaviorGOC::HandleAssignedAIPostChanged(CStateManager& mgr, const TUniqueId id) {
  mHasLineOfSight = false;
  if (id != kInvalidUniqueId && mSniping) {
    mNotifiedReached = false;
    mHasLineOfSight = true;
    mTimeWithoutLineOfSight = 0.f;
    mTimeWithoutPoint = 0.f;
  }
}

void CCreatureSniperBehaviorGOC::HandleOnTargetChanged(CStateManager& mgr, const TUniqueId id) {
  if (mSniping) {
    GetPathfindingComponent(mgr)->GetSearch()->SetObstructionTarget(id);
  }
}

bool CCreatureSniperBehaviorGOC::HasSniperPoints(CStateManager& mgr, const CFSMProperties& properties) const {
  if (HasLinkedSniperPoints(mgr)) {
    return true;
  }
  const SLdrCreatureSniperBehavior& data = Properties< SLdrCreatureSniperBehavior >();
  if (data.x2c_) {
    const float range = data.x20_;
    const CVector3f& position = EntityGOC()->Placement().mTranslation;
    TGameObjectIterator< TSniperPointList > it(
        mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_SniperPoints));
    while (const CSniperPointGOC* const point = it.Next()) {
      if (point->IsReallyActive() && point->GetDirectlyLinkingCreatures() < 1 &&
          !((point->EntityGOC()->Placement().mTranslation - position).MagSquared() > range * range)) {
        return true;
      }
    }
  }
  return false;
}

bool CCreatureSniperBehaviorGOC::HasLinkedSniperPoints(CStateManager& mgr, const CFSMProperties& properties) const {
  return HasLinkedSniperPoints(mgr);
}

bool CCreatureSniperBehaviorGOC::HasLinkedSniperPoints(const CStateManager& mgr) const {
  rstl::vector< TUniqueId > points;
  FindLinkedSniperPoints(mgr.GetObjectManager(), points);
  return points.size() != 0;
}

bool CCreatureSniperBehaviorGOC::HasAssignedSniperPoint(CStateManager& mgr, const CFSMProperties& properties) const {
  return GetSniperPoint(mgr) != nullptr;
}

bool CCreatureSniperBehaviorGOC::IsOnAssignedSniperPoint(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsOnAssignedSniperPoint(mgr);
}

bool CCreatureSniperBehaviorGOC::IsOnAssignedSniperPoint(const CStateManager& mgr) const {
  return GetDistanceSquaredFromSniperPoint(mgr) < skOnSniperPointDistanceSquared;
}

bool CCreatureSniperBehaviorGOC::ShouldNavigateToSniperPoint(CStateManager& mgr,
                                                             const CFSMProperties& properties) const {
  const CSniperPointGOC* const point = GetSniperPoint(mgr);
  if (point == nullptr) {
    return false;
  }
  if (!HasLineOfSightAtSniperPoint(mgr) && !point->GetProperties().xa1_) {
    return false;
  }
  return !IsOnAssignedSniperPoint(mgr);
}

bool CCreatureSniperBehaviorGOC::ShouldExitBehavior(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrCreatureSniperBehavior& data = Properties< SLdrCreatureSniperBehavior >();
  if (mTimeWithoutPoint >= data.x14_) {
    return true;
  }
  const CSniperPointGOC* const point = GetSniperPoint(mgr);
  const bool stays = point != nullptr && point->GetProperties().xa1_;
  const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return !stays;
  }
  const CVector3f delta = EntityGOC()->Placement().mTranslation - target->Placement().mTranslation;
  float distanceSquared = delta.GetX() * delta.GetX();
  if (GetPathfindingComponent(mgr)->GetSearch()->IsInAir()) {
    distanceSquared += delta.GetY() * delta.GetY();
  }
  distanceSquared += delta.GetZ() * delta.GetZ();
  const float closest =
      rstl::max_val(0.f, (stays ? data.xc_ : data.x8_) + NActorTargeting::GetEntityRadius(mgr, *target));
  return distanceSquared < closest * closest;
}

void CCreatureSniperBehaviorGOC::UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties,
                                                        const float dt) {
  if (const CSniperPointGOC* const point = GetSniperPoint(mgr)) {
    CCreatureNavigateBehaviorGOC* const navigate =
        const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
    navigate->SetTargetPosition(point->EntityGOC()->Placement().mTranslation);
    navigate->SetDesiredDistance(0.f);
  }
}

void CCreatureSniperBehaviorGOC::SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties,
                                                          const float dt) {
  CCreatureNavigateBehaviorGOC* const navigate = const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
  navigate->SetLocomotionMode(mgr, CPathFindNavigation::kLM_Forward);
  navigate->OverrideMaxSpeed(mgr, NCreaturePasDefs::ELocomotionAnimation(2));
  const float range = Properties< SLdrCreatureSniperBehavior >().x18_;
  if (GetDistanceSquaredFromSniperPoint(mgr) <= range * range) {
    navigate->SetLocomotionMode(mgr, CPathFindNavigation::kLM_Directional);
    navigate->SetOrientationTarget(GetTargetingComponent(mgr)->GetTargetId());
  }
  mLocomotionTime = 0.f;
}

void CCreatureSniperBehaviorGOC::NotifyReachedSniperPoint(CStateManager& mgr, const CFSMProperties& properties,
                                                          const float dt) {
  if (mNotifiedReached) {
    return;
  }
  QueueScriptMsgs(skSE_ReachedSniperPoint, mgr);
  if (CSniperPointGOC* const point = SniperPoint(mgr)) {
    point->NotifyOwnerArrived(mgr);
  }
  mNotifiedReached = true;
}

void CCreatureSniperBehaviorGOC::Sniper(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties,
                                        const float dt) {
  switch (msg) {
  case kFSM_Activate:
    mSniping = true;
    mTimeWithoutLineOfSight = 0.f;
    mTimeWithoutPoint = 0.f;
    mLocomotionTime = skLongTime;
    MarkLinkedSniperPoints(mgr, true);
    HandleOnTargetChanged(mgr, GetTargetingComponent(mgr)->GetTargetId());
    break;
  case kFSM_Update: {
    mLocomotionTime = rstl::min_val(mLocomotionTime + dt, skLongTime);
    if (const CSniperPointGOC* const point = GetSniperPoint(mgr)) {
      if (point->GetReservedBy() != GetEntityUniqueId() || !point->IsReallyActive()) {
        ReleaseSniperPoint(mgr);
      }
    }
    if (const CSniperPointGOC* const point = GetSniperPoint(mgr)) {
      if (!IsOnAssignedSniperPoint(mgr)) {
        if (const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr)) {
          if (!mLineOfSightRequest.valid() || mLineOfSightRequest->IsExpired(mgr)) {
            mLineOfSightRequest = mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(GetUniqueId(), mgr,
                                                                                           EAITaskType(2), 0.1f, 0.2f);
          }
          if (mLineOfSightRequest.valid() && mLineOfSightRequest->TryExecute(mgr)) {
            mHasLineOfSight = CalculateHasLineOfSightAtSniperPoint(mgr, *point, *target);
          }
        }
      }
      if (!HasLineOfSightAtSniperPoint(mgr) && !point->GetProperties().xa1_) {
        mTimeWithoutLineOfSight += dt;
        if (mTimeWithoutLineOfSight >= Properties< SLdrCreatureSniperBehavior >().x10_) {
          ReleaseSniperPoint(mgr);
        }
      } else {
        mTimeWithoutLineOfSight = 0.f;
      }
    }
    if (GetSniperPoint(mgr) == nullptr || GetDistanceSquaredFromSniperPoint(mgr) > skKeepSniperPointDistanceSquared) {
      ClaimBestSniperPoint(mgr);
    }
    if (GetSniperPoint(mgr) == nullptr) {
      mTimeWithoutPoint += dt;
    }
    break;
  }
  case kFSM_Deactivate:
    mSniping = false;
    ReleaseSniperPoint(mgr);
    MarkLinkedSniperPoints(mgr, false);
    break;
  }
}

void CCreatureSniperBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    ReleaseSniperPoint(mgr);
    MarkLinkedSniperPoints(mgr, false);
    CancelTaskRequests(mgr);
  }
}

void CCreatureSniperBehaviorGOC::ReleaseSniperPoint(CStateManager& mgr) {
  const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerComponent(mgr))->ReleasePost(mgr);
}

// The points that it is linked to are left alone by the others as long as it snipes.
void CCreatureSniperBehaviorGOC::MarkLinkedSniperPoints(CStateManager& mgr, const bool marked) {
  if (mMarkedLinkedPoints == marked) {
    return;
  }
  rstl::vector< TUniqueId > points;
  FindLinkedSniperPoints(mgr.GetObjectManager(), points);
  if (marked) {
    for (const TUniqueId& id : points) {
      if (CSniperPointGOC* const point = FindSniperPoint(mgr, id)) {
        point->IncrementDirectlyLinkingCreatures();
      }
    }
  } else {
    for (const TUniqueId& id : points) {
      if (CSniperPointGOC* const point = FindSniperPoint(mgr, id)) {
        point->DecrementDirectlyLinkingCreatures();
      }
    }
  }
  mMarkedLinkedPoints = marked;
}

void CCreatureSniperBehaviorGOC::CancelTaskRequests(CStateManager& mgr) {
  if (mClaimRequest.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*mClaimRequest);
  }
  if (mLineOfSightRequest.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*mLineOfSightRequest);
  }
  mClaimRequest.clear();
  mLineOfSightRequest.clear();
}

const CCreatureTargetingGOC* CCreatureSniperBehaviorGOC::GetTargetingComponent(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

const CSniperPointGOC* CCreatureSniperBehaviorGOC::GetSniperPoint(const CStateManager& mgr) const {
  return CSniperPointGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(GetAIPostOwnerComponent(mgr)->GetOwnedAIPostId()));
}

bool CCreatureSniperBehaviorGOC::CalculateHasLineOfSightAtSniperPoint(const CStateManager& mgr,
                                                                      const CSniperPointGOC& point,
                                                                      const CEntityGOC& target) const {
  const CVector3f position = Properties< SLdrCreatureSniperBehavior >().x28_ * CVector3f(0.f, 1.f, 0.f) +
                             point.EntityGOC()->Placement().mTranslation;
  return GetLineOfSightGOC(mgr)->CalculateHasLineOfSightForTarget(mgr, target, CTransform4f::Translate(position));
}

bool CCreatureSniperBehaviorGOC::HasLineOfSightAtSniperPoint(const CStateManager& mgr) const {
  if (!IsOnAssignedSniperPoint(mgr)) {
    return mHasLineOfSight;
  }
  return GetLineOfSightGOC(mgr)->GetTimeWithLineOfSight(GetTargetingComponent(mgr)->GetTargetId()) > 0.f;
}

float CCreatureSniperBehaviorGOC::GetDistanceSquaredFromSniperPoint(const CStateManager& mgr) const {
  if (const CSniperPointGOC* const point = GetSniperPoint(mgr)) {
    return (EntityGOC()->Placement().mTranslation - point->EntityGOC()->Placement().mTranslation).MagSquared();
  }
  return FLT_MAX;
}

// The nearest free one that sees the target. Those around are only looked at when none is linked.
void CCreatureSniperBehaviorGOC::ClaimBestSniperPoint(CStateManager& mgr) {
  if (!mClaimRequest.valid() || mClaimRequest->IsExpired(mgr)) {
    mClaimRequest =
        mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(GetUniqueId(), mgr, kAITT_FindCoverPoint, 0.f, 0.1f);
  }
  if (!mClaimRequest.valid() || !mClaimRequest->TryExecute(mgr)) {
    return;
  }
  const CEntityGOC* const target = GetTargetingComponent(mgr)->GetTargetEntityGOC(mgr);
  if (target == nullptr) {
    return;
  }
  rstl::vector< TUniqueId > linked;
  FindLinkedSniperPoints(mgr.GetObjectManager(), linked);
  rstl::reserved_vector< TUniqueId, 30 > points;
  if (linked.size() <= points.capacity()) {
    points.insert(points.begin(), linked.begin(), linked.end());
  }
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  const SLdrCreatureSniperBehavior& data = Properties< SLdrCreatureSniperBehavior >();
  if (points.empty() && data.x2c_) {
    const float range = data.x20_;
    TGameObjectIterator< TSniperPointList > it(
        mgr.ObjectManager().GameObjectSmallList(NGameObjectList::kSL_SniperPoints));
    while (const CSniperPointGOC* const point = it.Next()) {
      if (point->IsReallyActive() && point->GetDirectlyLinkingCreatures() < 1 && !point->GetProperties().xa0_ &&
          !((point->EntityGOC()->Placement().mTranslation - position).MagSquared() > range * range) &&
          point->GetFactions().AnyMatchingSetBits(NFaction::GetFactions(mgr.GetObjectManager(), *EntityGOC()))) {
        if (points.size() >= points.capacity()) {
          break;
        }
        points.push_back(point->GetUniqueId());
        if (points.size() == points.capacity()) {
          break;
        }
      }
    }
  }
  rstl::sort(points.begin(), points.end(), NEntityUtils::SSortByDistancePredicate(position, mgr));
  float currentDistance = FLT_MAX;
  if (const CSniperPointGOC* const current = GetSniperPoint(mgr)) {
    if (HasLineOfSightAtSniperPoint(mgr) || current->GetProperties().xa1_) {
      currentDistance = GetDistanceSquaredFromSniperPoint(mgr);
    }
  }
  const CPathFindSearch* const search = GetPathfindingComponent(mgr)->GetSearch();
  for (const TUniqueId& id : points) {
    CSniperPointGOC* const point = FindSniperPoint(mgr, id);
    if (point == nullptr || GetAIPostOwnerComponent(mgr)->GetOwnedAIPostId() == point->GetUniqueId()) {
      continue;
    }
    const float distance =
        (point->EntityGOC()->Placement().mTranslation - EntityGOC()->Placement().mTranslation).MagSquared();
    if (currentDistance < FLT_MAX && currentDistance < distance) {
      break;
    }
    if (point->GetReservedBy() != kInvalidUniqueId) {
      const CGameObjectComponent* const owner = mgr.GetObjectManager().GetComponentById(point->GetReservedBy());
      if (owner != nullptr && owner->EntityGOC() != nullptr &&
          (owner->EntityGOC()->Placement().mTranslation - EntityGOC()->Placement().mTranslation).MagSquared() <
              distance) {
        continue;
      }
    }
    if (data.x24_ > 0.f) {
      NCreatureObstruction::SObstructedPathQueryOptions options(position, point->EntityGOC()->Placement().mTranslation,
                                                                data.x24_);
      options.mFactions = NFaction::AllFactions(mgr);
      options.mIgnored.push_back(EntityGOC()->GetUniqueId());
      if (NCreatureObstruction::IsPathObstructed(mgr, options)) {
        continue;
      }
    }
    if (CalculateHasLineOfSightAtSniperPoint(mgr, *point, *target) &&
        search->PathExists(position, point->EntityGOC()->Placement().mTranslation) == 0 &&
        const_cast< CAIPostOwnerGOC* >(GetAIPostOwnerComponent(mgr))->TryReservePost(mgr, *point)) {
      break;
    }
  }
}

const CLineOfSightGOC* CCreatureSniperBehaviorGOC::GetLineOfSightGOC(const CStateManager& mgr) const {
  return CLineOfSightGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mLineOfSightId));
}

void CCreatureSniperBehaviorGOC::FindLinkedSniperPoints(const CStateManagerObject& objects,
                                                        rstl::vector< TUniqueId >& points) const {
  FindLinkedObjects_if(objects, skSL_SniperPoint, NEntityUtils::CIsActiveEntityPredicate(), points);
}

const CPathFindGOC* CCreatureSniperBehaviorGOC::GetPathfindingComponent(const CStateManager& mgr) const {
  return CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId));
}

void CCreatureSniperBehaviorGOC::UpdateLocomotionMode(CStateManager& mgr, const CFSMProperties& properties,
                                                      const float dt) {
  CCreatureNavigateBehaviorGOC* const navigate = const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
  if (navigate->Getx2f7() && !navigate->IsPathOver(mgr)) {
    if (mLocomotionTime >= Properties< SLdrCreatureSniperBehavior >().x1c_) {
      const CPathFindNavigation::ELocomotionMode mode = navigate->GetLocomotionMode();
      const float distanceSquared = GetDistanceSquaredFromSniperPoint(mgr);
      const float range = Properties< SLdrCreatureSniperBehavior >().x18_;
      if (mode == CPathFindNavigation::kLM_Directional && distanceSquared > range * range) {
        navigate->SetLocomotionMode(mgr, CPathFindNavigation::kLM_Forward);
      }
    }
    navigate->SetOrientationTarget(GetTargetingComponent(mgr)->GetTargetId());
  }
}

const CAIPostOwnerGOC* CCreatureSniperBehaviorGOC::GetAIPostOwnerComponent(const CStateManager& mgr) const {
  return CAIPostOwnerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAIPostOwnerId));
}

const CCreatureNavigateBehaviorGOC* CCreatureSniperBehaviorGOC::GetNavigateBehavior(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigateBehaviorId));
}

COMPONENT_CONSTRUCT(CCreatureSniperBehaviorGOC)
COMPONENT_SIZE(CCreatureSniperBehaviorGOC)
