#include "MetroidPrime/Typedefs/CreaturePositionLogic/CCreaturePositionLogic_MoveToTarget.hpp"

#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"

CCreaturePositionLogic_MoveToTarget::CCreaturePositionLogic_MoveToTarget(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreaturePositionLogic(properties)
, mTracking(CTargetTracking::TTracking(1 << CTargetTracking::kTT_Position))
, mOwnerId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mStatus(NCreaturePositionLogic::kPS_None) {
  if (GetData().mNeedsNavMeshLineOfSight) {
    mTracking.Track(CTargetTracking::kTT_PositionOnNavMesh);
  }
}

CCreaturePositionLogic_MoveToTarget::~CCreaturePositionLogic_MoveToTarget() {}

TYPEDEF_CLASS_SOURCE(CreaturePositionLogic_MoveToTarget, 0x2eb3cb6c)
TYPEDEF_CLASS_BUILDS(CreaturePositionLogic_MoveToTarget, CreaturePositionLogic)

bool CCreaturePositionLogic_MoveToTarget::EntityLoaded(CStateManager& mgr, TUniqueId owner) {
  mOwnerId = owner;
  return CacheComponents(mgr);
}

bool CCreaturePositionLogic_MoveToTarget::AreaEntitiesLoaded(CStateManager& mgr) { return true; }

void CCreaturePositionLogic_MoveToTarget::Update(CStateManager& mgr, float dt) {
  const CCreaturePositioningGOC* const owner = FindOwner(mgr);
  const TUniqueId target = owner->GetTargetId(mgr);
  mTracking.Update(mgr, target, *owner->GetPathFindGOC(mgr)->GetSearch());
  UpdateStatus(mgr);
  FollowTarget(mgr);
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_MoveToTarget::GetDesiredPosition() const {
  return mDesiredPosition;
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_MoveToTarget::GetWaypointPosition() const {
  return mDesiredPosition;
}

void CCreaturePositionLogic_MoveToTarget::SetDesiredPosition(CStateManager& mgr, const CVector3f& position) {
  Set(mgr, position);
}

float CCreaturePositionLogic_MoveToTarget::GetMinimumDistanceFromTarget(const CStateManager& mgr) const { return 0.f; }

bool CCreaturePositionLogic_MoveToTarget::IsDesiredPositionValid(const CStateManager& mgr) const {
  return mDesiredPosition.valid() &&
         (!GetData().mNeedsNavMeshLineOfSight || PositionHasNavMeshLOSToTarget(mgr, *mDesiredPosition));
}

void CCreaturePositionLogic_MoveToTarget::ResetPosition(CStateManager& mgr) { mDesiredPosition.clear(); }

void CCreaturePositionLogic_MoveToTarget::Activate(CStateManager& mgr) {
  mDesiredPosition.clear();
  if (FindSearch(mgr).GetXC85()) {
    mTracking.Track(CTargetTracking::kTT_Area);
  }
}

void CCreaturePositionLogic_MoveToTarget::Deactivate(CStateManager& mgr) { mDesiredPosition.clear(); }

void CCreaturePositionLogic_MoveToTarget::SetInitialLocomotionMode(CStateManager& mgr,
                                                                   CCreatureNavigateBehaviorGOC& behavior) {
  NCreaturePositionLogic::SetInitialLocomotionMode(mgr, behavior);
  behavior.SetOrientationTarget(mTracking.GetTargetId());
}

void CCreaturePositionLogic_MoveToTarget::UpdateLocomotionMode(CStateManager& mgr,
                                                               CCreatureNavigateBehaviorGOC& behavior) {
  behavior.SetOrientationTarget(mTracking.GetTargetId());
}

const SLdrLocomotionModeControl* CCreaturePositionLogic_MoveToTarget::GetLocomotionModeControl() const {
  return GetData().mUseLocomotionModeControl ? &GetData().mLocomotionModeControl : nullptr;
}

const SLdrCommonPositioningData& CCreaturePositionLogic_MoveToTarget::GetCommonData() const {
  return GetData().mCommonPositioningData;
}

const CCreaturePositioningGOC* CCreaturePositionLogic_MoveToTarget::GetOwner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

CCreaturePositioningGOC* CCreaturePositionLogic_MoveToTarget::Owner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

const CEntityGOC* CCreaturePositionLogic_MoveToTarget::GetEntityGOC(const CStateManager& mgr) const {
  return FindOwner(mgr)->EntityGOC();
}

const CPathFindGOC* CCreaturePositionLogic_MoveToTarget::GetPathFindComponent(const CStateManager& mgr) const {
  return FindPathFind(mgr);
}

bool CCreaturePositionLogic_MoveToTarget::CacheRequiredComponents(const CStateManager& mgr) {
  return CacheComponents(mgr);
}

void CCreaturePositionLogic_MoveToTarget::UpdatePositionStatus(const CStateManager& mgr) { UpdateStatus(mgr); }

void CCreaturePositionLogic_MoveToTarget::UpdateDesiredPosition(CStateManager& mgr) { FollowTarget(mgr); }

void CCreaturePositionLogic_MoveToTarget::FindOrUpdateDesiredPosition(CStateManager& mgr) {
  if (mTracking.GetTargetId() == kInvalidUniqueId) {
    Clear(mgr);
    return;
  }
  const CVector3f target = mTracking.GetTargetPosition();
  const CVector3f& from = FindOwner(mgr)->EntityGOC()->Placement().mTranslation;
  const CVector3f away = CVector3f(from.GetX() - target.GetX(), 0.f, from.GetZ() - target.GetZ()).AsNormalizedOrZero();
  // On this side of it, then on the next ones.
  CVector3f position = target + away * GetData().mDistance;
  if (!IsValid(mgr, position)) {
    position = target + CVector3f(-away.GetZ(), away.GetY(), away.GetX()) * GetData().mDistance;
    if (!IsValid(mgr, position)) {
      position = target + CVector3f(-away.GetX(), away.GetY(), -away.GetZ()) * GetData().mDistance;
      if (!IsValid(mgr, position)) {
        position = target + CVector3f(away.GetZ(), away.GetY(), -away.GetX()) * GetData().mDistance;
        if (!IsValid(mgr, position)) {
          Clear(mgr);
          return;
        }
      }
    }
  }
  Set(mgr, position);
}

bool CCreaturePositionLogic_MoveToTarget::IsPositionValid(const CStateManager& mgr, const CVector3f& position) const {
  return IsValid(mgr, position);
}

void CCreaturePositionLogic_MoveToTarget::ClearDesiredPosition(const CStateManager& mgr) { Clear(mgr); }

bool CCreaturePositionLogic_MoveToTarget::PositionHasNavMeshLOSToTarget(const CStateManager& mgr,
                                                                        const CVector3f& position) const {
  CVector3f direction = mTracking.GetTargetPositionOnNavmesh() - position;
  const float distance = direction.NormalizeWithMagnitude();
  const CPathFindSearch& search = FindSearch(mgr);
  const int area = IsTargetOutOfReach(search) ? mTracking.GetTargetArea() : -1;
  return !search
              .NavMeshRayCast(position, CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()), distance,
                              area, 0.f)
              .mHit;
}
