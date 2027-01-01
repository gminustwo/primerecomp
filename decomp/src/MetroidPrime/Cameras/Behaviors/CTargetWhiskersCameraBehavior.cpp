#include "MetroidPrime/Cameras/Behaviors/CTargetWhiskersCameraBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetWhiskersBehaviorData.hpp"
#include "libm.h"

CTargetWhiskersCameraBehavior::CTargetWhiskersCameraBehavior(
    const SLdrTargetWhiskersBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_TargetWhiskers)
, mData(data)
, mNext(0)
, mComplete(false)
, mFilter(CIncludeCollisionFilter(CCollisionFilterList(0x4000)),
          CExcludeCollisionFilter(CCollisionFilterList(1))) {
  mWhiskers.assign(int(CMath::CeilingF(360.f / data.mAngleBetweenWhiskers)),
                   rstl::optional_object< SWhisker >());
  mLengths.assign(mWhiskers.size(), -1.f);
  mEnds.assign(mWhiskers.size(), CVector2f::skZeroVector);
}

CTargetWhiskersCameraBehavior::~CTargetWhiskersCameraBehavior() {}

void CTargetWhiskersCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                          SCameraState& state) {
  mWhiskers.assign(mWhiskers.size(), rstl::optional_object< SWhisker >());
  mLengths.assign(mLengths.size(), -1.f);
  mEnds.assign(mEnds.size(), CVector2f::skZeroVector);
  mNext = 0;
  mComplete = false;
}

void CTargetWhiskersCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                              const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

// Casts some of the whiskers, so that all have had their turn after a few frames.
void CTargetWhiskersCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                           SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  const CVector3f position =
      target->GetLookAtPositionWithFlags(mgr, ICameraTargetGOC::TLookAtPositionFlags(2));
  const float minLength = mData.mMinLength + mData.mRadius;
  const float stride = CMath::CeilingF(float(mWhiskers.size()) / mData.mFramesPerTurn);
  const int strideCount = int(stride);
  const CVector3f toLookAt = *state.mDesiredLookAtPosition - state.mTransform.GetColumn(3);
  const float distance = toLookAt.Magnitude();
  const float pitch = float(asin(double(__builtin_fabsf(toLookAt.GetY()) / distance)));
  const float length = CMath::FastMax(distance + mData.mRadius, minLength);
  CEulerAngles angles = CEulerAngles::FromPitchRollYaw(
      CRelAngle::FromRadians(CMath::FastFSel(toLookAt.GetY(), pitch, -pitch)),
      CRelAngle::FromRadians(0.f), CRelAngle::FromRadians(0.f), CEulerAngles::kRO_PitchYawRoll);
  const float step = GetStep().AsRadians();
  float yaw = step * float(mNext);
  for (int i = mNext; i < mWhiskers.size(); i += strideCount) {
    angles.SetYaw(CRelAngle::FromRadians(yaw));
    const CTransform4f xf = CEulerAngles::ToTransform4f(angles, CVector3f::skZeroVector);
    const CFixedLengthRay ray(
        position, CUnitVector3f(xf.Get(0, 2), xf.Get(1, 2), xf.Get(2, 2)), length);
    NPhysicsCollision::SRayResult result;
    NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, mFilter, result);
    const SWhisker whisker(ray, result);
    mWhiskers[i] = whisker;
    const float reach = whisker.GetLength();
    mEnds[i] = CVector2f(ray.GetDirection().GetX() * reach + ray.GetStart().GetX(),
                         ray.GetDirection().GetZ() * reach + ray.GetStart().GetZ());
    yaw += stride * step;
  }
  mNext = (mNext + 1) % strideCount;
  mComplete = mComplete || mNext == 0;
  RecalculateWhiskerLength();
}

// No whisker may be much longer than those next to it.
void CTargetWhiskersCameraBehavior::RecalculateWhiskerLength() {
  if (!mComplete) {
    return;
  }
  for (int i = 0; i < mWhiskers.size(); ++i) {
    mLengths[i] = CMath::FastMax(mData.mRadius, mWhiskers[i]->GetLength() - mData.mRadius);
  }
  const float most = GetStep().AsDegrees() * mData.mMaxLengthChange;
  int i = 0;
  int last = 0;
  do {
    const int next = (i + 1) % mLengths.size();
    const float limit = most + mLengths[next];
    if (mLengths[i] > limit) {
      mLengths[i] = limit - 1.1920929e-7f;
      for (int j = i + mLengths.size(); j > i; --j) {
        const float lastLimit = most + mLengths[j % mLengths.size()];
        float& previous = mLengths[(j - 1) % mLengths.size()];
        if (!(previous > lastLimit)) {
          break;
        }
        previous = lastLimit - 1.1920929e-7f;
      }
      last = i;
    } else {
      mLengths[next] = CMath::FastMin(mLengths[next], most + mLengths[i]);
    }
    i = (i + 1) % mLengths.size();
  } while (i != last);
}

// In front of what is between the target and there.
rstl::optional_object< CVector3f >
CTargetWhiskersCameraBehavior::GetAdjustedPositionForPositionAndTarget(const CStateManager& mgr,
                                                                       const CVector3f& position,
                                                                       TUniqueId target) const {
  if (const ICameraTargetGOC* object = CGameCamera::GetWatchedObjectById(mgr, target)) {
    const CFixedLengthRay toPosition(
        object->GetLookAtPositionWithFlags(mgr, ICameraTargetGOC::TLookAtPositionFlags(2)),
        position);
    const CFixedLengthRay ray(toPosition.GetStart(), toPosition.GetDirection(),
                              toPosition.GetLength() + mData.mRadius);
    NPhysicsCollision::SRayResult result;
    if (NPhysicsCollision::RayIntersection(*const_cast< CStateManager& >(mgr).PhysicsWorld(), ray,
                                           mFilter, result) != 0) {
      return toPosition.GetDirection() * (result.mDistance - mData.mRadius) +
             toPosition.GetStart();
    }
  }
  return rstl::optional_object< CVector3f >();
}

// Between the ends of the two whiskers around that angle.
rstl::optional_object< CVector3f >
CTargetWhiskersCameraBehavior::GetPositionForAngle(CAbsAngle angle) const {
  const float place = angle.AsRadians() / GetStep().AsRadians();
  const int first = int(__builtin_floorf(place)) % mWhiskers.size();
  if (mWhiskers[first].valid()) {
    const int second = (first + 1) % mWhiskers.size();
    if (mWhiskers[second].valid()) {
      const float t = place - float(int(place));
      return mWhiskers[first]->GetEnd(mData.mRadius) * (1.f - t) +
             mWhiskers[second]->GetEnd(mData.mRadius) * t;
    }
  }
  return rstl::optional_object< CVector3f >();
}

// Seen from above: whether a turn around the target would cross what the whiskers have met.
bool CTargetWhiskersCameraBehavior::HasIntersection(CStateManager& mgr, const CVector2f& position,
                                                    CAbsAngle angle, CRelAngle turn,
                                                    float distance) const {
  if (!mComplete) {
    return false;
  }
  const float step = GetStep().AsRadians();
  const int count = mWhiskers.size();
  const int first =
      int(CAbsAngle::FromRadians(angle.AsRadians() + turn.AsRadians()).AsRadians() / step + 0.5f) %
      count;
  const int last = int((angle.AsRadians() + 3.1415927f) / step + 0.5f) % count;
  const SWhisker& whisker = *mWhiskers[first];
  const float hit = whisker.mResult.mDistance;
  const float reach = hit <= 0.f ? distance : CMath::FastMin(distance, hit);
  const CVector2f way(
      whisker.mRay.GetStart().GetX() + whisker.mRay.GetDirection().GetX() * reach - position.GetX(),
      whisker.mRay.GetStart().GetZ() + whisker.mRay.GetDirection().GetZ() * reach -
          position.GetY());
  if (!way.IsNormalizable() || first == last) {
    return false;
  }
  const int direction = turn.AsRadians() >= 0.f ? 1 : -1;
  const float side = CMath::FastFSel(turn.AsRadians(), 1.f, -1.f);
  for (int i = (count + direction + first) % count; i != last; i = (count + direction + i) % count) {
    const CVector2f toEnd(mEnds[i].GetX() - position.GetX(), mEnds[i].GetY() - position.GetY());
    if (CVector2f::Dot(toEnd, way) > 0.f &&
        CMath::FastFSel(toEnd.GetX() * way.GetY() - toEnd.GetY() * way.GetX(), 1.f, -1.f) !=
            side) {
      return true;
    }
  }
  return false;
}
