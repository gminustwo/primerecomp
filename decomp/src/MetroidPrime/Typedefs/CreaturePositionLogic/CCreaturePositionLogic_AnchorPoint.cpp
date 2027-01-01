#include "MetroidPrime/Typedefs/CreaturePositionLogic/CCreaturePositionLogic_AnchorPoint.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"

CCreaturePositionLogic_AnchorPoint::CCreaturePositionLogic_AnchorPoint(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreaturePositionLogic(properties)
, mBox(CTransform4f::skIdentity, CVector3f::skOneVector)
, mTracking(CTargetTracking::TTracking(0))
, mOwnerId(kInvalidUniqueId)
, mLineOfSightId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, xfc_(kInvalidUniqueId)
, mUpdateTimer(0.f)
, mStatus(NCreaturePositionLogic::kPS_None) {}

CCreaturePositionLogic_AnchorPoint::~CCreaturePositionLogic_AnchorPoint() {}

TYPEDEF_CLASS_SOURCE(CreaturePositionLogic_AnchorPoint, 0xb9331e95)
TYPEDEF_CLASS_BUILDS(CreaturePositionLogic_AnchorPoint, CreaturePositionLogic)

bool CCreaturePositionLogic_AnchorPoint::EntityLoaded(CStateManager& mgr, TUniqueId owner) {
  mOwnerId = owner;
  return CacheComponents(mgr);
}

bool CCreaturePositionLogic_AnchorPoint::AreaEntitiesLoaded(CStateManager& mgr) { return true; }

void CCreaturePositionLogic_AnchorPoint::Update(CStateManager& mgr, float dt) {
  const CCreaturePositioningGOC* const owner = FindOwner(mgr);
  const TUniqueId target = owner->GetTargetId(mgr);
  mTracking.Update(mgr, target, *owner->GetPathFindGOC(mgr)->GetSearch());
  const COBBox box = FindAnchorPoint(mgr)->GetOBBox();
  if (!(box.GetTransform() == mBox.GetTransform())) {
    mBox = box;
    if (mPositionInBox.valid() && GetData().mMoveWithAnchor) {
      CVector3f position = mBox.GetTransform() * *mPositionInBox;
      if (FindClosestPosition(mgr, position) && IsValid(mgr, position)) {
        mDesiredPosition = position;
      } else {
        mDesiredPosition.clear();
        mPositionInBox.clear();
      }
    }
  }
  mUpdateTimer -= dt;
  if (mUpdateTimer <= 0.f) {
    mUpdateTimer = 1.f;
    UpdatePositionStatus(mgr);
    FindIfNeeded(mgr);
  }
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_AnchorPoint::GetDesiredPosition() const {
  return mDesiredPosition;
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_AnchorPoint::GetWaypointPosition() const {
  return mDesiredPosition;
}

void CCreaturePositionLogic_AnchorPoint::SetDesiredPosition(CStateManager& mgr, const CVector3f& position) {
  mDesiredPosition = position;
}

float CCreaturePositionLogic_AnchorPoint::GetMinimumDistanceFromTarget(const CStateManager& mgr) const { return 0.f; }

bool CCreaturePositionLogic_AnchorPoint::IsDesiredPositionValid(const CStateManager& mgr) const {
  return mDesiredPosition.valid() && mBox.PointInside(*mDesiredPosition) &&
         PositionHasLOSToTarget(mgr, *mDesiredPosition);
}

void CCreaturePositionLogic_AnchorPoint::ResetPosition(CStateManager& mgr) { Clear(); }

void CCreaturePositionLogic_AnchorPoint::Activate(CStateManager& mgr) { Clear(); }

void CCreaturePositionLogic_AnchorPoint::Deactivate(CStateManager& mgr) { Clear(); }

void CCreaturePositionLogic_AnchorPoint::SetInitialLocomotionMode(CStateManager& mgr,
                                                                  CCreatureNavigateBehaviorGOC& behavior) {
  NCreaturePositionLogic::SetInitialLocomotionMode(mgr, behavior);
  behavior.SetOrientationTarget(mTracking.GetTargetId());
}

void CCreaturePositionLogic_AnchorPoint::UpdateLocomotionMode(CStateManager& mgr,
                                                              CCreatureNavigateBehaviorGOC& behavior) {
  behavior.SetOrientationTarget(mTracking.GetTargetId());
}

const SLdrLocomotionModeControl* CCreaturePositionLogic_AnchorPoint::GetLocomotionModeControl() const {
  return nullptr;
}

const SLdrCommonPositioningData& CCreaturePositionLogic_AnchorPoint::GetCommonData() const {
  return GetData().mCommonPositioningData;
}

const CCreaturePositioningGOC* CCreaturePositionLogic_AnchorPoint::GetOwner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

CCreaturePositioningGOC* CCreaturePositionLogic_AnchorPoint::Owner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

const CEntityGOC* CCreaturePositionLogic_AnchorPoint::GetEntityGOC(const CStateManager& mgr) const {
  return FindOwner(mgr)->EntityGOC();
}

CEntityGOC* CCreaturePositionLogic_AnchorPoint::EntityGOC(const CStateManager& mgr) const {
  return FindOwner(mgr)->EntityGOC();
}

const CPathFindGOC* CCreaturePositionLogic_AnchorPoint::GetPathFindComponent(const CStateManager& mgr) const {
  return FindPathFind(mgr);
}

const CLineOfSightGOC* CCreaturePositionLogic_AnchorPoint::GetLineOfSightComponent(const CStateManager& mgr) const {
  return FindLineOfSight(mgr);
}

bool CCreaturePositionLogic_AnchorPoint::CacheRequiredComponents(const CStateManager& mgr) {
  return CacheComponents(mgr);
}

const CAnchorPointGOC* CCreaturePositionLogic_AnchorPoint::GetAnchorPointGOC(const CStateManager& mgr) const {
  return FindAnchorPoint(mgr);
}

bool CCreaturePositionLogic_AnchorPoint::GetClosestPositionOnNavMesh(const CStateManager& mgr, CVector3f& position) {
  return FindClosestPosition(mgr, position);
}

bool CCreaturePositionLogic_AnchorPoint::IsPositionValid(const CStateManager& mgr, const CVector3f& position) const {
  return IsValid(mgr, position);
}

void CCreaturePositionLogic_AnchorPoint::UpdatePositionStatus(const CStateManager& mgr) {
  if (!mDesiredPosition.valid()) {
    mStatus = NCreaturePositionLogic::kPS_None;
  } else if (!(FindOwner(mgr)->GetTimeAtPosition() > 0.f)) {
    mStatus = NCreaturePositionLogic::kPS_Away;
  } else {
    mStatus = NCreaturePositionLogic::kPS_AtPosition;
    if (mTracking.GetTargetId() != kInvalidUniqueId) {
      const float time = FindLineOfSight(mgr)->GetTimeWithoutLineOfSight(mTracking.GetTargetId());
      if (time > 0.f && GetData().mMaxTimeWithoutLineOfSight >= 0.f && time > GetData().mMaxTimeWithoutLineOfSight) {
        mStatus = NCreaturePositionLogic::kPS_NoLineOfSight;
      }
    }
  }
}

void CCreaturePositionLogic_AnchorPoint::UpdateDesiredPosition(const CStateManager& mgr) { FindIfNeeded(mgr); }

void CCreaturePositionLogic_AnchorPoint::FindDesiredPosition(const CStateManager& mgr) {
  mDesiredPosition.clear();
  const COBBox box = mBox;
  for (int tries = 5; tries > 0; --tries) {
    mPositionInBox.clear();
    mPositionInBox = CVector3f::ByElementMultiply(
        box.GetSize(), FindOwner(mgr)->EntityGOC()->GetArea()->Random().GetVector3f() * 2.f - CVector3f::skOneVector);
    CVector3f position = box.GetTransform() * *mPositionInBox;
    if (FindClosestPosition(mgr, position) && IsValid(mgr, position)) {
      mDesiredPosition = position;
      break;
    }
  }
}

bool CCreaturePositionLogic_AnchorPoint::PositionHasLOSToTarget(const CStateManager& mgr,
                                                                const CVector3f& position) const {
  if (mTracking.GetTargetId() == kInvalidUniqueId) {
    return true;
  }
  const CEntityGOC* const entity = mgr.GetObjectManager().GetComponentById(mTracking.GetTargetId())->EntityGOC();
  const CVector3f target = position + GetData().mLineOfSightOffset;
  CTransform4f from = FindOwner(mgr)->EntityGOC()->Placement().mTransform;
  from.SetTranslation(target);
  return FindLineOfSight(mgr)->CalculateHasLineOfSightForTarget(mgr, *entity, from);
}
