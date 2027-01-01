#include "MetroidPrime/Typedefs/CreaturePositionLogic/CCreaturePositionLogic_Circle.hpp"

#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"

CCreaturePositionLogic_Circle::CCreaturePositionLogic_Circle(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreaturePositionLogic(properties)
, mOwnerId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mNavigationId(kInvalidUniqueId)
, mStatus(NCreaturePositionLogic::kPS_None)
, mDirection(kD_Positive)
, mMinDistance(GetData().mMinDistance)
, mMaxDistance(GetData().mMaxDistance)
, mDistance((mMaxDistance + mMinDistance) * 0.5f)
, mMoveTimer(0.f)
, mPauseTimer(0.f)
, mFlipDirectionTimer(0.f) {}

CCreaturePositionLogic_Circle::~CCreaturePositionLogic_Circle() {}

TYPEDEF_CLASS_SOURCE(CreaturePositionLogic_Circle, 0xefb3c0b1)
TYPEDEF_CLASS_BUILDS(CreaturePositionLogic_Circle, CreaturePositionLogic)

bool CCreaturePositionLogic_Circle::EntityLoaded(CStateManager& mgr, TUniqueId owner) {
  mOwnerId = owner;
  if (!CacheRequiredComponents(mgr)) {
    return false;
  }
  StartTimers(mgr);
  return true;
}

bool CCreaturePositionLogic_Circle::AreaEntitiesLoaded(CStateManager& mgr) { return true; }

void CCreaturePositionLogic_Circle::Update(CStateManager& mgr, float dt) {
  UpdatePositionStatus(mgr);
  UpdateWaypointPosition(mgr, dt);
  UpdateDesiredPosition(mgr, dt);
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_Circle::GetDesiredPosition() const {
  return mDesiredPosition;
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_Circle::GetWaypointPosition() const {
  return mWaypointPosition;
}

void CCreaturePositionLogic_Circle::SetDesiredPosition(CStateManager& mgr, const CVector3f& position) {
  mDesiredPosition = position;
}

float CCreaturePositionLogic_Circle::GetMinimumDistanceFromTarget(const CStateManager& mgr) const {
  return GetData().mMinDistance;
}

bool CCreaturePositionLogic_Circle::IsDesiredPositionValid(const CStateManager& mgr) const {
  return mDesiredPosition.valid() && IsPositionInRange(mgr, *mDesiredPosition) &&
         !FindPathFind(mgr)->IsThisSpotMarked(*mDesiredPosition);
}

void CCreaturePositionLogic_Circle::ResetPosition(CStateManager& mgr) { mDesiredPosition.clear(); }

void CCreaturePositionLogic_Circle::Activate(CStateManager& mgr) {
  mDesiredPosition.clear();
  if (FindOwner(mgr)->GetAnchorPointId() != kInvalidUniqueId) {
    mMinDistance = GetData().mAnchorMinDistance;
    mMaxDistance = GetData().mAnchorMaxDistance;
    mDistance = (mMaxDistance + mMinDistance) * 0.5f;
  }
}

void CCreaturePositionLogic_Circle::Deactivate(CStateManager& mgr) { mDesiredPosition.clear(); }

void CCreaturePositionLogic_Circle::SetInitialLocomotionMode(CStateManager& mgr,
                                                             CCreatureNavigateBehaviorGOC& behavior) {
  if (!mDesiredPosition.valid()) {
    return;
  }
  if (!GetData().mFaceTarget) {
    if (behavior.SupportsForwardLocomotion(mgr)) {
      behavior.SetLocomotionMode(mgr, CPathFindNavigation::kLM_Forward);
    }
  } else if (behavior.SupportsDirectionalLocomotion()) {
    behavior.SetLocomotionMode(mgr, CPathFindNavigation::kLM_Directional);
    const CEntityGOC* const reference = FindReferenceEntity(mgr);
    behavior.SetOrientationTarget(reference != nullptr ? reference->GetUniqueId() : kInvalidUniqueId);
  }
}

void CCreaturePositionLogic_Circle::UpdateLocomotionMode(CStateManager& mgr, CCreatureNavigateBehaviorGOC& behavior) {}

const SLdrLocomotionModeControl* CCreaturePositionLogic_Circle::GetLocomotionModeControl() const { return nullptr; }

const SLdrCommonPositioningData& CCreaturePositionLogic_Circle::GetCommonData() const {
  return GetData().mCommonPositioningData;
}

const CCreaturePositioningGOC* CCreaturePositionLogic_Circle::GetOwner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

CCreaturePositioningGOC* CCreaturePositionLogic_Circle::Owner(const CStateManager& mgr) const { return FindOwner(mgr); }

const CEntityGOC* CCreaturePositionLogic_Circle::GetEntityGOC(const CStateManager& mgr) const {
  return FindOwner(mgr)->EntityGOC();
}

CEntityGOC* CCreaturePositionLogic_Circle::EntityGOC(const CStateManager& mgr) const {
  return FindOwner(mgr)->EntityGOC();
}

const CPathFindGOC* CCreaturePositionLogic_Circle::GetPathFindComponent(const CStateManager& mgr) const {
  return FindPathFind(mgr);
}

const CCreatureTargetingGOC* CCreaturePositionLogic_Circle::GetTargetingComponent(const CStateManager& mgr) const {
  return FindTargeting(mgr);
}

const CCreatureNavigateBehaviorGOC*
CCreaturePositionLogic_Circle::GetNavigationComponent(const CStateManager& mgr) const {
  return FindNavigation(mgr);
}

bool CCreaturePositionLogic_Circle::CacheRequiredComponents(const CStateManager& mgr) {
  mPathFindId =
      FindOwner(mgr)->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xd0368513)); // CPathFindGOC
  bool found = mPathFindId != kInvalidUniqueId;
  mTargetingId = FindOwner(mgr)->EntityGOC()->GetFirstComponentByComponentType(
      EGOComponentType(0x2095a979)); // CCreatureTargetingGOC
  found &= mTargetingId != kInvalidUniqueId;
  mNavigationId = FindOwner(mgr)->EntityGOC()->GetFirstComponentByComponentType(
      EGOComponentType(0x228a335d)); // CCreatureNavigateBehaviorGOC
  found &= mNavigationId != kInvalidUniqueId;
  return found;
}

void CCreaturePositionLogic_Circle::ResetTimers(const CStateManager& mgr) { StartTimers(mgr); }

void CCreaturePositionLogic_Circle::UpdatePositionStatus(const CStateManager& mgr) {
  if (!GetData().mStopAtWaypoints || !mDesiredPosition.valid() || !mWaypointPosition.valid()) {
    mStatus = NCreaturePositionLogic::kPS_None;
  } else if (FindOwner(mgr)->GetTimeAtPosition() > 0.f) {
    mStatus = NCreaturePositionLogic::kPS_AtPosition;
  } else {
    const rstl::optional_object< CVector3f > waypoint = mWaypointPosition;
    if (!waypoint.valid()) {
      mStatus = NCreaturePositionLogic::kPS_None;
    } else if (IsAtWaypoint(mgr, *waypoint)) {
      mStatus = NCreaturePositionLogic::kPS_AtWaypoint;
    } else {
      mStatus = IsPositionInRange(mgr, *waypoint) ? NCreaturePositionLogic::kPS_Away : NCreaturePositionLogic::kPS_None;
    }
  }
}

void CCreaturePositionLogic_Circle::UpdateWaypointPosition(const CStateManager& mgr, float dt) {
  bool next = mStatus == NCreaturePositionLogic::kPS_AtWaypoint;
  bool flip = false;
  if (GetData().mFlipDirection) {
    mFlipDirectionTimer -= dt;
    flip = mFlipDirectionTimer <= 0.f;
  }
  if (flip) {
    StartTimers(mgr);
  } else if (GetData().mStopAtWaypoints) {
    if (mMoveTimer > 0.f) {
      mMoveTimer -= dt;
    } else if (mStatus == NCreaturePositionLogic::kPS_AtWaypoint) {
      mPauseTimer -= dt;
      next = mPauseTimer <= 0.f;
      if (next) {
        StartTimers(mgr);
      }
    } else {
      next = false;
    }
  }
  const CEntityGOC* const reference = FindReferenceEntity(mgr);
  if (reference == nullptr || (!flip && !next && mStatus != NCreaturePositionLogic::kPS_None)) {
    return;
  }
  const CVector3f& from = FindOwner(mgr)->EntityGOC()->Placement().mTranslation;
  const CVector3f& center = reference->Placement().mTranslation;
  const CVector3f away = (from - center).AsNormalizedOrZero() * mDistance;
  if (close_enough(away, CVector3f::skZeroVector, 0.0001f)) {
    return;
  }
  CVector3f position = Turned(center, away, AngleToWaypoint());
  if (flip) {
    Flip();
    position = Turned(center, away, AngleToWaypoint());
  } else if (GetData().mFlipAtObstacles) {
    CVector3f direction = position - from;
    const float distance = direction.NormalizeWithMagnitude() + GetData().mArrivalDistance;
    if (FindPathFind(mgr)
            ->GetSearch()
            ->NavMeshRayCast(from, CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()), distance,
                             distance)
            .mHit) {
      Flip();
      position = Turned(center, away, AngleToWaypoint());
    }
  }
  mWaypointPosition = position;
}

void CCreaturePositionLogic_Circle::UpdateDesiredPosition(const CStateManager& mgr, float dt) {
  if (mStatus != NCreaturePositionLogic::kPS_None && mStatus != NCreaturePositionLogic::kPS_AtWaypoint) {
    return;
  }
  const CEntityGOC* const reference = FindReferenceEntity(mgr);
  if (reference == nullptr) {
    return;
  }
  const CVector3f center = reference->Placement().mTranslation;
  const CVector3f away =
      (FindOwner(mgr)->EntityGOC()->Placement().mTranslation - center).AsNormalizedOrZero() * mDistance;
  if (!close_enough(away, CVector3f::skZeroVector, 0.0001f)) {
    mDesiredPosition = Turned(center, away, CRelAngle::FromRadians(3.1415927f));
  }
}

bool CCreaturePositionLogic_Circle::IsPositionInRange(const CStateManager& mgr, const CVector3f& position) const {
  const CEntityGOC* const reference = FindReferenceEntity(mgr);
  if (reference == nullptr) {
    return false;
  }
  const float distanceSquared = (reference->Placement().mTranslation - position).MagSquared();
  const float radius = FindOwner(mgr)->GetProperties().mArrivalDistance;
  const float min = mMinDistance - radius;
  const float max = mMaxDistance + radius;
  return min * min <= distanceSquared && max * max >= distanceSquared;
}

const CEntityGOC* CCreaturePositionLogic_Circle::GetReferenceEntity(const CStateManager& mgr) const {
  return FindReferenceEntity(mgr);
}

const CVector3f& CCreaturePositionLogic_Circle::GetEntityPosition(const CStateManager& mgr) const {
  return FindOwner(mgr)->EntityGOC()->Placement().mTranslation;
}

bool CCreaturePositionLogic_Circle::HasReachedWaypoint(const CStateManager& mgr, const CVector3f& waypoint) const {
  return IsAtWaypoint(mgr, waypoint);
}

CRelAngle CCreaturePositionLogic_Circle::GetAngleToWaypoint() const { return AngleToWaypoint(); }

void CCreaturePositionLogic_Circle::FlipDirection() { Flip(); }

bool CCreaturePositionLogic_Circle::GetClosestPositionOnNavMesh(const CStateManager& mgr, CVector3f& position) {
  return FindPathFind(mgr)->GetSearch()->FindClosestReachablePoint(
             FindOwner(mgr)->EntityGOC()->Placement().mTranslation, position) == kPSR_Success;
}
