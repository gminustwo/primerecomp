#include "MetroidPrime/CTargetTracking.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NProjectile.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "rstl/new.hpp"

const CTargetTracking::TTracking CTargetTracking::skTrackAllTargetData(0xff);
const CTargetTracking::TTracking CTargetTracking::skTrackPostionAndAveragePosition((1 << kTT_Position) |
                                                                                   (1 << kTT_AveragePosition));
const CTargetTracking::TTracking CTargetTracking::skTrackVelocityAndAverageVelocity((1 << kTT_Velocity) |
                                                                                    (1 << kTT_AverageVelocity));

namespace {
template < typename Buffer >
inline rstl::optional_object< CVector3f > Average(const Buffer& items) {
  if (items.empty()) {
    return rstl::optional_object< CVector3f >();
  }
  typename Buffer::const_iterator it = items.begin();
  const typename Buffer::const_iterator end = items.end();
  const float scale = 1.f / float(end - it);
  CVector3f sum = *it;
  for (++it; it != end; ++it) {
    sum = sum + *it;
  }
  return sum * scale;
}
} // namespace

CTargetTracking::CTargetTracking(TTracking tracking)
: mTargetId(kInvalidUniqueId), mTargetArea(-1), mIsTargetInSearchArea(true), mTracking(tracking) {
  if (mTracking.Has(kTT_AveragePosition)) {
    mPositions.reset(NEW THistory());
  }
  if (mTracking.Has(kTT_AverageVelocity)) {
    mVelocities.reset(NEW THistory());
  }
}

void CTargetTracking::Update(const CStateManager& mgr, TUniqueId target, const CPathFindSearch& search) {
  if (mTargetId != target) {
    if (mTargetId != kInvalidUniqueId && target == kInvalidUniqueId) {
      Clear();
    }
    mTargetId = target;
  }
  if (target != kInvalidUniqueId && mTracking.GetBits() != 0) {
    UpdateTargetValues(mgr, search);
  }
}

void CTargetTracking::Reset() {
  mTargetId = kInvalidUniqueId;
  Clear();
}

void CTargetTracking::UpdateTargetValues(const CStateManager& mgr, const CPathFindSearch& search) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mTargetId);
  const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
  if (entity == nullptr) {
    mTargetId = kInvalidUniqueId;
    Clear();
    return;
  }
  if ((mTracking.GetBits() & skTrackPostionAndAveragePosition.GetBits()) != 0) {
    mTransform = entity->Placement().mTransform;
  }
  if (mTracking.Has(kTT_PositionOnNavMesh)) {
    CVector3f position = entity->Placement().mTranslation;
    mNavMeshPosition.clear();
    if (search.FindClosestReachablePoint(entity->Placement().mTranslation, position) == kPSR_Success) {
      mNavMeshPosition = position;
    }
  }
  if (mTracking.Has(kTT_Area) && search.GetAreaIndex() != -1) {
    mTargetArea = -1;
    mIsTargetInSearchArea = false;
    if (const CPFArea* area = search.CPFAreaFromPointWR(GetTargetPosition(), CPathFindSearch::kAS_Closest)) {
      mTargetArea = area->GetIndex();
      mIsTargetInSearchArea = mTargetArea == search.GetAreaIndex();
    }
  }
  if (mTracking.Has(kTT_AveragePosition)) {
    mPositions->push_front(mTransform->GetColumn(3));
  }
  if ((mTracking.GetBits() & skTrackVelocityAndAverageVelocity.GetBits()) != 0) {
    mVelocity = NProjectile::GetTargetVelocity(mgr, *entity);
  }
  if (mTracking.Has(kTT_AverageVelocity)) {
    mVelocities->push_front(*mVelocity);
  }
}

const CTransform4f& CTargetTracking::GetTargetTransform() const {
  return mTransform.valid() ? *mTransform : CTransform4f::skIdentity;
}

CVector3f CTargetTracking::GetTargetPosition() const {
  return mTransform.valid() ? mTransform->GetColumn(3) : CVector3f::skZeroVector;
}

CVector3f CTargetTracking::GetTargetPositionOnNavmesh() const {
  return mNavMeshPosition.valid() ? *mNavMeshPosition : GetTargetPosition();
}

const CVector3f& CTargetTracking::GetTargetVelocity() const {
  return mVelocity.valid() ? *mVelocity : CVector3f::skZeroVector;
}

CVector3f CTargetTracking::CalculateAverageTargetVelocity() const {
  const rstl::optional_object< CVector3f > average = Average(*mVelocities);
  return average.valid() ? *average : CVector3f::skZeroVector;
}

CVector3f CTargetTracking::CalculateAverageTargetPosition() const {
  const rstl::optional_object< CVector3f > average = Average(*mPositions);
  return average.valid() ? *average : CVector3f::skZeroVector;
}
