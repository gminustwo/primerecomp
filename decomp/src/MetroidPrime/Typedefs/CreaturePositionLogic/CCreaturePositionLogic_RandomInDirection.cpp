#include "MetroidPrime/Typedefs/CreaturePositionLogic/CCreaturePositionLogic_RandomInDirection.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"

// How far it may be to the side, and what divides the way around the target: 16 parts, 8 on each side.
static const float skInFrontCosine = CMath::FastCosR(0.7853982f);
static const float skDivisionCosines[8] = {
    CMath::FastCosR(0.0f),       CMath::FastCosR(0.3926991f), CMath::FastCosR(0.7853982f), CMath::FastCosR(1.1780973f),
    CMath::FastCosR(1.5707964f), CMath::FastCosR(1.9634955f), CMath::FastCosR(2.3561946f), CMath::FastCosR(2.7488937f),
};

inline bool CCreaturePositionLogic_RandomInDirection::IsInFront(const CVector3f& position) const {
  const CTransform4f xf = mTracking.GetTargetTransform();
  const CVector3f direction = xf.Rotate(GetData().mDirection);
  return CVector3f::Dot(direction, (position - xf.GetColumn(3)).AsNormalized()) > skInFrontCosine;
}

CCreaturePositionLogic_RandomInDirection::CCreaturePositionLogic_RandomInDirection(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreaturePositionLogic(properties)
, mTracking(CTargetTracking::TTracking(1 << CTargetTracking::kTT_Position))
, mOwnerId(kInvalidUniqueId)
, mLineOfSightId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mUpdateTimer(0.f)
, mOrientationTimer(0.f)
, mDivision(0)
, mDesiredDivision(0)
, mStatus(NCreaturePositionLogic::kPS_None) {
  if (GetData().mNeedsNavMeshLineOfSight) {
    mTracking.Track(CTargetTracking::kTT_PositionOnNavMesh);
  }
}

CCreaturePositionLogic_RandomInDirection::~CCreaturePositionLogic_RandomInDirection() {}

TYPEDEF_CLASS_SOURCE(CreaturePositionLogic_RandomInDirection, 0x9a5f8c2d)
TYPEDEF_CLASS_BUILDS(CreaturePositionLogic_RandomInDirection, CreaturePositionLogic)

bool CCreaturePositionLogic_RandomInDirection::EntityLoaded(CStateManager& mgr, TUniqueId owner) {
  mOwnerId = owner;
  return CacheComponents(mgr);
}

bool CCreaturePositionLogic_RandomInDirection::AreaEntitiesLoaded(CStateManager& mgr) { return true; }

void CCreaturePositionLogic_RandomInDirection::Update(CStateManager& mgr, float dt) {
  if (FindSearch(mgr).GetXC85()) {
    mTracking.Track(CTargetTracking::kTT_Area);
  }
  mTracking.Update(mgr, FindOwner(mgr)->GetTargetId(mgr), FindSearch(mgr));
  mOrientationTimer -= dt;
  mUpdateTimer -= dt;
  if (mUpdateTimer <= 0.f) {
    mUpdateTimer = 1.f;
    UpdatePositionStatus(mgr);
    FollowTarget(mgr);
  } else {
    switch (mStatus) {
    case NCreaturePositionLogic::kPS_None:
    case NCreaturePositionLogic::kPS_Unknown2:
    case NCreaturePositionLogic::kPS_AtWaypoint:
      mUpdateTimer = 1.f;
      FollowTarget(mgr);
      UpdatePositionStatus(mgr);
      break;
    default:
      break;
    }
  }
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_RandomInDirection::GetDesiredPosition() const {
  return mDesiredPosition;
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_RandomInDirection::GetWaypointPosition() const {
  return mDesiredPosition;
}

void CCreaturePositionLogic_RandomInDirection::SetDesiredPosition(CStateManager& mgr, const CVector3f& position) {
  Set(mgr, position);
}

float CCreaturePositionLogic_RandomInDirection::GetMinimumDistanceFromTarget(const CStateManager& mgr) const {
  return GetData().mMinDistance;
}

bool CCreaturePositionLogic_RandomInDirection::IsDesiredPositionValid(const CStateManager& mgr) const {
  return mDesiredPosition.valid() && IsInRange(*mDesiredPosition) && PositionHasLOSToTarget(mgr, *mDesiredPosition) &&
         (!GetData().mNeedsNavMeshLineOfSight || PositionHasNavMeshLOSToTarget(mgr, *mDesiredPosition)) &&
         !FindPathFind(mgr)->IsThisSpotMarked(*mDesiredPosition);
}

void CCreaturePositionLogic_RandomInDirection::ResetPosition(CStateManager& mgr) { Restart(mgr); }

void CCreaturePositionLogic_RandomInDirection::Activate(CStateManager& mgr) { Restart(mgr); }

void CCreaturePositionLogic_RandomInDirection::Deactivate(CStateManager& mgr) { Restart(mgr); }

void CCreaturePositionLogic_RandomInDirection::SetInitialLocomotionMode(CStateManager& mgr,
                                                                        CCreatureNavigateBehaviorGOC& behavior) {
  behavior.SetLocomotionMode(mgr, GetData().mDirectionalLocomotion || !behavior.SupportsForwardLocomotion(mgr)
                                      ? CPathFindNavigation::kLM_Directional
                                      : CPathFindNavigation::kLM_Forward);
  behavior.SetOrientationTarget(mTracking.GetTargetId());
  if (!GetData().mDirectionalLocomotion) {
    behavior.SetDirectionalLocoTurnToFaceTargetThreshold(
        CRelAngle::FromDegrees(GetData().mLocomotionModeControl.mTurnToFaceTargetThreshold));
  }
  mOrientationTimer = 0.25f;
}

void CCreaturePositionLogic_RandomInDirection::UpdateLocomotionMode(CStateManager& mgr,
                                                                    CCreatureNavigateBehaviorGOC& behavior) {
  if (!(mOrientationTimer > 0.f)) {
    mOrientationTimer = 0.25f;
    behavior.SetOrientationTarget(mTracking.GetTargetId());
  }
}

const SLdrLocomotionModeControl* CCreaturePositionLogic_RandomInDirection::GetLocomotionModeControl() const {
  return !GetData().mDirectionalLocomotion ? &GetData().mLocomotionModeControl : nullptr;
}

const SLdrCommonPositioningData& CCreaturePositionLogic_RandomInDirection::GetCommonData() const {
  return GetData().mCommonPositioningData;
}

const CCreaturePositioningGOC* CCreaturePositionLogic_RandomInDirection::GetOwner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

CCreaturePositioningGOC* CCreaturePositionLogic_RandomInDirection::Owner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

const CEntityGOC* CCreaturePositionLogic_RandomInDirection::GetEntityGOC(const CStateManager& mgr) const {
  return FindOwner(mgr)->EntityGOC();
}

CEntityGOC* CCreaturePositionLogic_RandomInDirection::EntityGOC(const CStateManager& mgr) const {
  return FindOwner(mgr)->EntityGOC();
}

const CPathFindGOC* CCreaturePositionLogic_RandomInDirection::GetPathFindComponent(const CStateManager& mgr) const {
  return FindPathFind(mgr);
}

const CLineOfSightGOC*
CCreaturePositionLogic_RandomInDirection::GetLineOfSightComponent(const CStateManager& mgr) const {
  return FindLineOfSight(mgr);
}

bool CCreaturePositionLogic_RandomInDirection::CacheRequiredComponents(const CStateManager& mgr) {
  return CacheComponents(mgr);
}

void CCreaturePositionLogic_RandomInDirection::ClearDesiredPositionInternal(const CStateManager& mgr) { Clear(mgr); }

void CCreaturePositionLogic_RandomInDirection::SetDesiredPositionInternal(CStateManager& mgr,
                                                                          const CVector3f& position) {
  Set(mgr, position);
}

void CCreaturePositionLogic_RandomInDirection::UpdatePositionStatus(const CStateManager& mgr) {
  if (!mDesiredPosition.valid() || (GetData().mStayInDirection && !IsInFront(*mDesiredPosition)) ||
      IsTargetOutOfReach(FindSearch(mgr))) {
    mStatus = NCreaturePositionLogic::kPS_None;
  } else if (!(FindOwner(mgr)->GetTimeAtPosition() > 0.f)) {
    mStatus = NCreaturePositionLogic::kPS_Away;
  } else {
    const float time = FindLineOfSight(mgr)->GetTimeWithoutLineOfSight(mTracking.GetTargetId());
    mStatus = time > 0.f && time > GetData().mMaxTimeWithoutLineOfSight ? NCreaturePositionLogic::kPS_NoLineOfSight
                                                                        : NCreaturePositionLogic::kPS_AtPosition;
  }
}

void CCreaturePositionLogic_RandomInDirection::UpdateDesiredPosition(CStateManager& mgr, float dt) {
  FollowTarget(mgr);
}

bool CCreaturePositionLogic_RandomInDirection::IsPositionInFrontTarget(const CVector3f& position) const {
  return IsInFront(position);
}

int CCreaturePositionLogic_RandomInDirection::CalculateDivision(const CVector3f& position) const {
  const CTransform4f xf = mTracking.GetTargetTransform();
  const CVector3f direction = xf.Rotate(GetData().mDirection);
  const CVector3f toPosition = (position - xf.GetColumn(3)).AsNormalized();
  const float cosine = CVector3f::Dot(direction, toPosition);
  int division = 0;
  while (division < 7 && !(cosine < skDivisionCosines[division] && cosine > skDivisionCosines[division + 1])) {
    ++division;
  }
  // On the other side.
  if (CVector3f::Dot(toPosition, CTransform4f::RotateY(CRelAngle::FromRadians(1.5707964f)) * direction) < 0.f) {
    division = 15 - division;
  }
  return division;
}

void CCreaturePositionLogic_RandomInDirection::FindDesiredPosition(CStateManager& mgr) {
  CVector3f position(0.f, 0.f, 0.f);
  if (RandomPositionInFrontOfTarget(mgr, position)) {
    Set(mgr, position);
    mDesiredDivision = CalculateDivision(*mDesiredPosition);
  } else {
    Clear(mgr);
  }
}

bool CCreaturePositionLogic_RandomInDirection::RandomPositionInFrontOfTarget(const CStateManager& mgr,
                                                                             CVector3f& position) {
  const CTransform4f xf = mTracking.GetTargetTransform();
  const CVector3f direction = xf.Rotate(GetData().mDirection);
  int tries = 10;
  for (; tries > 0; --tries) {
    // Farther to the sides after a few, then behind it.
    const float range = tries < 8 ? 1.5707964f : 0.7853982f;
    const CRelAngle angle =
        CRelAngle::FromRadians(FindOwner(mgr)->EntityGOC()->GetArea()->Random().RangeF(-range, range));
    const float distance =
        FindOwner(mgr)->EntityGOC()->GetArea()->Random().RangeF(GetData().mMinDistance, GetData().mMaxDistance);
    CVector3f offset = CTransform4f::RotateY(angle) * direction;
    if (tries < 4) {
      offset = -offset;
    }
    position = mTracking.GetTargetPosition() + offset * distance;
    if (GetClosestPositionOnNavMesh(mgr, position) && IsPositionValid(mgr, position)) {
      break;
    }
  }
  return tries > 0;
}

bool CCreaturePositionLogic_RandomInDirection::GetClosestPositionOnNavMesh(const CStateManager& mgr,
                                                                           CVector3f& position) {
  CPathFindSearch& search = FindSearch(mgr);
  const int area = search.GetAreaIndex();
  CVector3f from = FindOwner(mgr)->EntityGOC()->Placement().mTranslation;
  if (IsTargetOutOfReach(search)) {
    from = mTracking.GetTargetTransform().GetColumn(3);
    search.SetArea(mTracking.GetTargetArea());
  }
  const CPathFindSearch::EResult result = search.FindClosestReachablePoint(from, position);
  search.SetArea(area);
  return result == kPSR_Success;
}

bool CCreaturePositionLogic_RandomInDirection::IsPositionValid(const CStateManager& mgr,
                                                               const CVector3f& position) const {
  const CCreaturePositioningGOC* const owner = FindOwner(mgr);
  return !owner->IsPositionReserved(mgr, position,
                                    GetData().mReservePosition ? GetData().mReservedRadius
                                                               : owner->GetProperties().mCollisionRadius) &&
         PositionHasLOSToTarget(mgr, position) &&
         (!GetData().mNeedsNavMeshLineOfSight || PositionHasNavMeshLOSToTarget(mgr, position)) &&
         !FindPathFind(mgr)->IsThisSpotMarked(position);
}

int CCreaturePositionLogic_RandomInDirection::GetNextDivisionTowardsGoal(int from, int goal) const {
  if (goal == from) {
    return goal;
  }
  // The shorter way around.
  return (goal - from + 16) % 16 < 8 ? (from + 17) % 16 : (from + 15) % 16;
}

bool CCreaturePositionLogic_RandomInDirection::IsPositionInRange(const CVector3f& position) const {
  return IsInRange(position);
}

bool CCreaturePositionLogic_RandomInDirection::PositionHasLOSToTarget(const CStateManager& mgr,
                                                                      const CVector3f& position) const {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mTracking.GetTargetId());
  const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
  if (entity == nullptr) {
    return false;
  }
  const CVector3f target = position + GetData().mLineOfSightOffset;
  CTransform4f from = FindOwner(mgr)->EntityGOC()->Placement().mTransform;
  from.SetTranslation(target);
  return FindLineOfSight(mgr)->CalculateHasLineOfSightForTarget(mgr, *entity, from);
}

bool CCreaturePositionLogic_RandomInDirection::PositionHasNavMeshLOSToTarget(const CStateManager& mgr,
                                                                             const CVector3f& position) const {
  const CVector3f toTarget = mTracking.GetTargetPositionOnNavmesh() - position;
  const float distance = toTarget.Magnitude();
  const CUnitVector3f direction(toTarget / distance);
  CPathFindSearch& search = FindSearch(mgr);
  const int area = search.GetAreaIndex();
  if (IsTargetOutOfReach(search)) {
    search.SetArea(mTracking.GetTargetArea());
  }
  const bool blocked = FindSearch(mgr).NavMeshRayCast(position, direction, distance, distance).mHit;
  search.SetArea(area);
  return !blocked;
}

bool CCreaturePositionLogic_RandomInDirection::CanPathToPosition(const CStateManager& mgr,
                                                                 const CVector3f& position) const {
  return FindSearch(mgr).PathExists(position, FindOwner(mgr)->EntityGOC()->Placement().mTranslation) ==
         kPSR_Success;
}
