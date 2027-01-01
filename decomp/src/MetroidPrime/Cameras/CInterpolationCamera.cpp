#include "MetroidPrime/Cameras/CInterpolationCamera.hpp"

#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/CInterpolationCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraBuilder.hpp"
#include "MetroidPrime/InvalidIds.hpp"

using namespace NCameraInterpolation;

CInterpolationCamera::CInterpolationCamera(SGOComponentInfo& info, const CGameCamera& from,
                                           const SCameraState& state, const CGameCamera& to,
                                           const SInterpolationData& data)
: CGameCamera(info, state, SLdrCameraFlags::MakeCopy(to.GetFlags()), kInvalidUniqueId,
              TBehaviors(1, rstl::ncrc_ptr< CCameraBehavior >()), to.GetInterpolationTo(),
              to.GetInterpolationFrom(), NPlayerState::EPlayerIndex(-1))
, mFromHintId(from.GetCameraHintId())
, mFromCameraId(from.GetUniqueId())
, mDestinationCameraId(to.GetUniqueId())
, mDestinationHintId(to.GetCameraHintId())
, mInterpolationFlags(data.mFlags)
, mEndDistanceSquared(data.mEndDistance * data.mEndDistance)
, mEndAngle(CRelAngle::FromDegrees(data.mEndAngle))
, mResult(kIR_None) {
  if (data.mBehaviors.empty()) {
    mBehaviors[0].reset(NEW CInterpolationCameraBehavior(from, to, data));
  } else {
    NCameraBuilder::build_camera_behaviors(data.mBehaviors, mBehaviors);
  }
  mAudioListenerId = to.GetAudioListenerId();
  mAudioListenerMode = to.GetAudioListenerMode();
}

CInterpolationCamera::~CInterpolationCamera() {}

TUniqueId CInterpolationCamera::GetDestinationCameraId() const { return mDestinationCameraId; }

inline const CGameCamera* CInterpolationCamera::GetDestinationCamera(const CStateManager& mgr) const {
  return CGameCamera::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mDestinationCameraId));
}

void CInterpolationCamera::EndInterpolation(EInterpolationEndReason reason) {
  mResult = reason == kIER_Finished ? kIR_Finished : kIR_Ended;
}

bool CInterpolationCamera::UpdateCompletionStatus(const CStateManager& mgr) {
  if (mResult == kIR_None) {
    const CGameCamera* to = GetDestinationCamera(mgr);
    if (to == nullptr || !to->IsReallyActive()) {
      EndInterpolation(kIER_NoDestination);
    } else if (mState.mFinished || !is_interpolation_needed(*this, *to, mInterpolationFlags)) {
      EndInterpolation(kIER_Finished);
    } else {
      const EInterpolationEndReason reason =
          CheckEarlyOutConditions(mgr, *to, GetPlacement().mTransform, mPreviousState.mTransform);
      if (reason != kIER_None) {
        EndInterpolation(reason);
      }
    }
  }
  return mResult != kIR_None;
}

CInterpolationCamera::EInterpolationEndReason
CInterpolationCamera::CheckEarlyOutConditions(const CStateManager& mgr, const CGameCamera& to,
                                              const CTransform4f& xf,
                                              const CTransform4f& previous) const {
  if ((mInterpolationFlags & kIF_EndOnCollision) != 0 &&
      (xf.GetTranslation() - previous.GetTranslation()).MagSquared() > 0.25f * 0.25f) {
    CVector3f direction = xf.GetColumn(2);
    if (direction.IsNormalizable()) {
      direction = direction.AsNormalized();
    }
    NPhysicsCollision::SRayResult result;
    if (NPhysicsCollision::RayIntersection(
            *mgr.PhysicsWorld(),
            CFixedLengthRay(xf.GetTranslation(), static_cast< const CUnitVector3f& >(direction), 0.25f),
            CPassAllCollisionFilter(), result) != 0) {
      return kIER_Collision;
    }
  }
  if ((mInterpolationFlags & kIF_EndOnDistance) != 0 &&
      (to.GetPlacement().mTranslation - GetPlacement().mTranslation).MagSquared() >
          mEndDistanceSquared) {
    return kIER_Distance;
  }
  if ((mInterpolationFlags & kIF_EndOnAngle) != 0 &&
      !CVector3f::IsAngleBetweenLessThan(to.GetPlacement().mTransform.GetColumn(2),
                                         GetPlacement().mTransform.GetColumn(2), mEndAngle)) {
    return kIER_Angle;
  }
  if ((mInterpolationFlags & kIF_EndOnFlatAngle) != 0) {
    const CTransform4f& toXf = to.GetPlacement().mTransform;
    const CTransform4f& ownXf = GetPlacement().mTransform;
    if (!CVector2f::IsAngleBetweenLessThan(
            CVector2f(toXf.GetColumn(2).GetX(), toXf.GetColumn(2).GetZ()),
            CVector2f(ownXf.GetColumn(2).GetX(), ownXf.GetColumn(2).GetZ()), mEndAngle)) {
      return kIER_Angle;
    }
  }
  return kIER_None;
}

CInterpolationCamera::EInterpolationResult CInterpolationCamera::GetInterpolationResult() const {
  return mResult;
}

bool CInterpolationCamera::ShouldEarlyOut(const CStateManager& mgr) const {
  const CGameCamera* to = GetDestinationCamera(mgr);
  if (to == nullptr || !to->IsReallyActive()) {
    return true;
  }
  return CheckEarlyOutConditions(mgr, *to, GetPlacement().mTransform, mState.mTransform) != kIER_None;
}

bool CInterpolationCamera::AllowGameTimerToRun(const CStateManager& mgr) const {
  GetDestinationCamera(mgr);
  return true;
}
