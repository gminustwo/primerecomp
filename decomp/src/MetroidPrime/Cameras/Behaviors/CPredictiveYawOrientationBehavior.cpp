#include "MetroidPrime/Cameras/Behaviors/CPredictiveYawOrientationBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Cameras/Behaviors/CDetectTargetInCombatCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CTargetWhiskersCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/CCameraPointOfInterestGOC.hpp"
#include "MetroidPrime/Components/CCameraPredictiveYawHintGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPredictiveYawOrientationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"
#include "libm.h"

using namespace NCameraBehaviorHelpers;

CPredictiveYawOrientationBehavior::CPredictiveYawOrientationBehavior(
    const SLdrPredictiveYawOrientationBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_PredictiveOrientation)
, mData(data)
, mYaw(LdrToConvergence(data.mYawConvergence))
, mRate(LdrToConvergence(data.mRateConvergence))
, mCombat(nullptr)
, mWhiskers(nullptr)
, mHeading(CAbsAngle::FromRadians(0.f))
, mWhiskerTime(0.f)
, mAtRest(false) {}

CPredictiveYawOrientationBehavior::~CPredictiveYawOrientationBehavior() {}

void CPredictiveYawOrientationBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  CCameraBehavior::Initialize(mgr, camera);
  mCombat = static_cast< const CDetectTargetInCombatCameraBehavior* >(
      camera.GetCameraBehaviorByType(NCameraData::kCBT_DetectTargetInCombat));
  mWhiskers = static_cast< const CTargetWhiskersCameraBehavior* >(
      camera.GetCameraBehaviorByType(NCameraData::kCBT_TargetWhiskers));
}

static inline CAbsAngle GetHeading(float x, float z) {
  return CAbsAngle::FromRadians(float(atan2(x, z)));
}

static inline CVector2f GetHeadingDirection(CAbsAngle heading) {
  const float z = cosf(heading.AsRadians());
  return CVector2f(sinf(heading.AsRadians()), z);
}

// From the target, seen from above.
static inline CVector2f GetWayToInterest(const CStateManager& mgr,
                                         const CCameraPointOfInterestGOC& interest,
                                         const ICameraTargetGOC& target) {
  const CVector3f& position = interest.EntityGOC()->Placement().mTranslation;
  const CTransform4f& xf = target.GetTransform(mgr);
  return CVector2f(position.GetX() - xf.Get(0, 3), position.GetZ() - xf.Get(2, 3));
}

void CPredictiveYawOrientationBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                              SCameraState& state) {
  mHeading = CAbsAngle::FromRadians(0.f);
  const CCameraManager* cameras = mgr.GetDisplayManager()->GetCameraManager();
  const CCameraPointOfInterestGOC* interest = cameras->GetPointOfInterest(mgr);
  if (interest != nullptr) {
    const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
    if (target != nullptr) {
      const CVector2f way = GetWayToInterest(mgr, *interest, *target);
      mHeading = GetHeading(way.GetX(), way.GetY());
    }
  } else if (const CCameraPredictiveYawHintGOC* hint = cameras->GetPredictiveYawHint(mgr)) {
    mHeading = hint->GetYaw();
  } else {
    const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
    if (target != nullptr) {
      const CVector3f desired = target->GetDesiredCameraHeading(mgr);
      mHeading = GetHeading(desired.GetX(), desired.GetZ());
    }
  }
  mYaw->ResetToValue(0.f);
  mRate->ResetToValue(0.f);
  mWhiskerTime = 0.f;
  mAtRest = true;
  UpdateOrientation(state);
}

void CPredictiveYawOrientationBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                  const CGameCamera& camera, SCameraState& state) {
  const CTransform4f& xf = from.GetState().mTransform;
  const CVector2f direction = CVector2f(xf.Get(0, 2), xf.Get(2, 2)).AsNormalizedOrZero();
  mHeading = GetHeading(direction.GetX(), direction.GetY());
  mYaw->ResetToValue(0.f);
  mRate->ResetToValue(0.f);
  mWhiskerTime = 0.f;
  mAtRest = true;
  UpdateOrientation(state);
}

void CPredictiveYawOrientationBehavior::Update(CStateManager& mgr, float dt,
                                               const CGameCamera& camera, SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    UpdateOrientation(state);
    return;
  }
  const NCameraTarget::EIncludePlatformMotion platform = GetPlatformMotion(camera);
  const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
  const CVector3f lookAt = target->GetLookAtPosition(mgr, camera);

  // Where the camera looks.
  CVector2f direction(1.f, 0.f);
  if (mData.mUseHeading) {
    direction = GetHeadingDirection(CAbsAngle::FromRadians(
        mHeading.AsRadians() + CRelAngle::FromDegrees(mYaw->GetValue()).AsRadians()));
  } else {
    const CTransform4f& xf = camera.GetPlacement().mTransform;
    direction = CVector2f(xf.Get(0, 2), xf.Get(2, 2));
    if (!direction.IsNormalizable()) {
      const CVector3f& at =
          state.mDesiredLookAtPosition.valid() ? *state.mDesiredLookAtPosition : lookAt;
      direction = CVector2f(at.GetX() - state.mTransform.Get(0, 3),
                            at.GetZ() - state.mTransform.Get(2, 3));
      if (!direction.IsNormalizable()) {
        direction = CVector2f(1.f, 0.f);
      } else {
        direction.Normalize();
      }
    } else {
      direction.Normalize();
    }
  }

  // Where it should.
  CVector2f desired = CVector2f::skZeroVector;
  const CCameraManager* cameras = mgr.GetDisplayManager()->GetCameraManager();
  const CCameraPointOfInterestGOC* interest = cameras->GetPointOfInterest(mgr);
  const CCameraPredictiveYawHintGOC* hint = nullptr;
  if (interest != nullptr) {
    desired = GetWayToInterest(mgr, *interest, *target);
    if (desired.IsNormalizable()) {
      desired.Normalize();
      mHeading = GetHeading(desired.GetX(), desired.GetY());
    } else {
      desired = GetHeadingDirection(mHeading);
    }
  } else {
    hint = cameras->GetPredictiveYawHint(mgr);
    if (hint != nullptr) {
      mHeading = hint->GetYaw();
      desired = GetHeadingDirection(mHeading);
    } else {
      const CVector3f heading = target->GetDesiredCameraHeading(mgr);
      desired = CVector2f(heading.GetX(), heading.GetZ());
      if (desired.MagSquared() > 0.f) {
        mHeading = GetHeading(desired.GetX(), desired.GetY());
      } else {
        desired = GetHeadingDirection(mHeading);
      }
    }
  }

  const CRelAngle turn = GetTurn(direction, desired);
  const float last = mYaw->GetValue();
  mYaw->SetValue(turn.AsDegrees());
  float rate = 0.f;
  if (interest != nullptr || hint != nullptr || !mAtRest ||
      __builtin_fabsf(turn.AsDegrees()) >= mData.mMinAngle) {
    const CVector3f& moved = motion.GetSurfaceDisplacement();
    const float speed =
        CVector2f(moved.GetX(), moved.GetZ()).Magnitude() * FastReciprocalF(dt);
    rate = mData.mSpeedSpline.EvaluateAt(speed, nullptr);
    if (interest != nullptr) {
      const SLdrCameraPointOfInterest& properties = interest->GetData();
      rate = CMath::Clamp(properties.mMinRate, rate, properties.mMaxRate);
    } else if (hint != nullptr) {
      const SLdrCameraPredictiveYawHint& properties = hint->GetData();
      rate = CMath::Clamp(properties.mMinRate, rate, properties.mMaxRate);
    } else {
      rate *= mData.mAngleSpline.EvaluateAt(__builtin_fabsf(mYaw->GetValue()), nullptr);
      rate *= mData.mTurnSpline.EvaluateAt(__builtin_fabsf(motion.GetLateralTurn(platform)),
                                           nullptr);
      if (mCombat != nullptr && mCombat->HasCenter()) {
        const CVector2f way(mCombat->GetCenter().GetX() - state.mTransform.Get(0, 3),
                            mCombat->GetCenter().GetZ() - state.mTransform.Get(2, 3));
        if (way.IsNormalizable()) {
          const CRelAngle combat = GetTurn(direction, way);
          const CMayaSpline& spline = CMath::FastFSel(combat.AsRadians(), 1.f, -1.f) ==
                                              CMath::FastFSel(turn.AsRadians(), 1.f, -1.f)
                                          ? mData.mCombatSameSideSpline
                                          : mData.mCombatOtherSideSpline;
          rate *= spline.GetKnotCount() != 0
                      ? spline.EvaluateAt(__builtin_fabsf(combat.AsDegrees()), nullptr)
                      : 0.f;
        }
      }
    }
    mAtRest = false;
  }

  // Away from walls beside the target, for a while.
  if (__builtin_fabsf(turn.AsRadians()) < 1e-5f || mWhiskers == nullptr) {
    mWhiskerTime = 0.f;
  } else {
    const CAbsAngle heading = CAbsAngle::FromRadians(turn.AsRadians() + mHeading.AsRadians());
    const float length = CMath::FastMin(mData.mMaxWhiskerLength, motion.GetLateralSpeed(platform));
    const CVector3f& position = camera.GetPlacement().mTranslation;
    if ((mWhiskerTime > 0.f && mWhiskerTime < mData.mWhiskerTime) ||
        mWhiskers->HasIntersection(mgr, CVector2f(position.GetX(), position.GetZ()), heading,
                                   CRelAngle::FromRadians(-turn.AsRadians()), length)) {
      mWhiskerTime = CMath::FastMin(mWhiskerTime + dt, mData.mWhiskerTime);
      rate = mData.mWhiskerRate;
    } else {
      mWhiskerTime = 0.f;
    }
  }

  if (__builtin_fabsf(rate) < 1e-5f &&
      (__builtin_fabsf(last) < 1e-5f || CMath::FastFSel(mYaw->GetValue(), 1.f, -1.f) !=
                                            CMath::FastFSel(last, 1.f, -1.f))) {
    mRate->ResetToValue(rate);
  } else {
    mRate->SetTarget(rate);
  }
  const float step = mRate->Update(dt);
  if (step > 0.f) {
    const float before = mYaw->GetValue();
    const float yaw = mYaw->Update(step * dt);
    if (!mAtRest && __builtin_fabsf(yaw) < 0.1f && __builtin_fabsf(before - yaw) < 0.1f) {
      mAtRest = true;
    }
  }
  UpdateOrientation(state);
}

void CPredictiveYawOrientationBehavior::UpdateOrientation(SCameraState& state) {
  const CRelAngle yaw = CRelAngle::FromRadians(
      mHeading.AsRadians() + CRelAngle::FromDegrees(mYaw->GetValue()).AsRadians());
  if (!state.mFreelookAngles.valid()) {
    state.mFreelookAngles = CEulerAngles::skIdentity;
  }
  state.mFreelookAngles->SetYaw(yaw);
  state.mTransform.SetRotation(CEulerAngles::ToMatrix3f(*state.mFreelookAngles));
}
