#include "MetroidPrime/Cameras/Behaviors/CFreelookCameraBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NPlayerMovementHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreelookBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

CFreelookCameraBehavior::CFreelookCameraBehavior(const SLdrFreelookBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_Freelook)
, mData(data)
, mLookAtOffset(CVector3f::skZeroVector)
, mDirection(CVector3f::skZeroVector)
, mDistance(0.f)
, mYawTime(0.f)
, mPitchTime(0.f)
, mYaw(CAbsAngle::FromRadians(0.f))
, mPitch(CRelAngle::FromRadians(0.f))
, mDistanceConvergence(LdrToConvergence(data.mConvergence)) {}

CFreelookCameraBehavior::~CFreelookCameraBehavior() {}

void CFreelookCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                    SCameraState& state) {
  if (mDistance <= 0.f) {
    mDistance = mData.mDistance > 0.f ? mData.mDistance : 100.f;
  }
  mDistanceConvergence->ResetToValue(mDistance);
  mLookAtOffset = CVector3f::skZeroVector;
  mDirection = CVector3f::skBackVector;
  mYaw = CAbsAngle::FromRadians(0.f);
  mPitch = CRelAngle::FromRadians(0.f);
  mYawTime = 0.f;
  mPitchTime = 0.f;
  mYawPositive = false;
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    SetTransform(target->GetLookAtPosition(mgr, camera), state);
  }
}

void CFreelookCameraBehavior::SetTransform(const CVector3f& target, SCameraState& state) {
  const CMatrix3f yaw = CMatrix3f::RotateY(CRelAngle::FromRadians(mYaw.AsRadians()));
  CVector3f lookAt = target + yaw * mLookAtOffset;
  lookAt.SetY(mData.mHeightSpline.EvaluateAt(mPitch.AsDegrees(), nullptr) + lookAt.GetY());
  const CVector3f direction = yaw * mDirection;
  const CUnitVector3f side(CVector3f::Cross(direction, CVector3f::skUpVector));
  const CVector3f turned =
      CTransform4f::RotateAxisAngle(side, mPitch).Rotate(direction).AsNormalizedOrZero();
  state.mTransform.SetTranslation(lookAt + turned * mDistance);
  NCameraState::set_look_at_position(lookAt, state, CVector3f::skUpVector);
  state.mFreelook = true;
}

// Goes on from where the last camera looked at its target.
void CFreelookCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                        const CGameCamera& camera, SCameraState& state) {
  const CCameraManager* manager = mgr.GetDisplayManager()->GetCameraManager();
  const ICameraTargetGOC* target = from.GetWatchedObject(mgr);
  if (target == nullptr && manager->IsInInterpolationCamera() &&
      manager->IsInterpolationCamera(from)) {
    target = manager->GetGameCamera(mgr).GetWatchedObject(mgr);
  }
  if (target == nullptr) {
    Reset(mgr, camera, state);
    return;
  }
  const CVector3f position = target->GetLookAtPosition(mgr, camera);
  mYaw = CAbsAngle::FromRadians(0.f);
  mYawTime = 0.f;
  CVector3f lookAt = position;
  if (from.GetState().mDesiredLookAtPosition.valid()) {
    lookAt = mData.mIgnoreLastLookAt ? position : *from.GetState().mDesiredLookAtPosition;
  }
  mLookAtOffset = lookAt - position;
  const CVector3f offset = from.GetState().mTransform.GetColumn(3) - lookAt;
  CVector3f direction = offset.IsNormalizable() ? offset : CVector3f::skForwardVector;
  mDistance = direction.NormalizeWithMagnitude();
  mDistanceConvergence->SetValue(mDistance);
  mDistanceConvergence->SetTarget(mData.mDistance >= 0.f ? mData.mDistance : mDistance);
  mDirection = direction;
  mDirection.SetY(0.f);
  if (mDirection.IsNormalizable()) {
    // The game forgets the result.
    mDirection.AsNormalized();
  } else {
    mDirection = CVector3f::skBackVector;
  }
  mPitch = CRelAngle::FromRadians(CVector3f::GetAngleDiff(mDirection, direction));
  if (!(direction.GetY() >= 0.f)) {
    mPitch = CRelAngle::FromRadians(-mPitch.AsRadians());
  }
  if (!mData.mPitchSpline.FindFirstSolution(mPitch.AsDegrees(), mPitchTime)) {
    mPitchTime = mPitch.AsDegrees() < mData.mPitchSpline.GetMinAmplitude()
                     ? mData.mPitchSpline.GetMinTime()
                     : mData.mPitchSpline.GetMaxTime();
  }
  mPitch = CRelAngle::FromDegrees(mData.mPitchSpline.EvaluateAt(mPitchTime, nullptr));
  SetTransform(position, state);
}

void CFreelookCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                     SCameraState& state) {
  mDistance = mDistanceConvergence->Update(dt);
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  CVector2f control = CVector2f::skZeroVector;
  if (control == CVector2f::skZeroVector) {
    control = NPlayerMovementHelpers::GetCameraControlVector(mgr);
  }
  if (__builtin_fabsf(control.GetX()) < 1e-5f) {
    mYawTime = 0.f;
  } else {
    const bool positive = control.GetX() > 0.f;
    if (mYawPositive == positive) {
      mYawTime = CMath::FastMin(mYawTime + dt, mData.mYawSpeedSpline.GetMaxTime());
    } else {
      mYawTime = 0.f;
      mYawPositive = positive;
    }
    const float turn = mData.mYawSpeedSpline.EvaluateAt(mYawTime, nullptr) * control.GetX() * dt;
    mYaw = CAbsAngle::FromRadians(mYaw.AsRadians() + CRelAngle::FromDegrees(-turn).AsRadians());
  }
  mPitchTime -= control.GetY() * dt;
  mPitchTime = CMath::Clamp(mData.mPitchSpline.GetMinTime(), mPitchTime,
                            mData.mPitchSpline.GetMaxTime());
  mPitch = CRelAngle::FromDegrees(mData.mPitchSpline.EvaluateAt(mPitchTime, nullptr));
  const bool isIdle = close_enough(control, svector2_Identity, 0.0001f);
  SetTransform(target->GetLookAtPosition(mgr, camera), state);
  if (isIdle && camera.GetCameraHintId() != kInvalidUniqueId) {
    CheckDeactivateLogic(mgr, camera, *target, state);
  }
}

void CFreelookCameraBehavior::CheckDeactivateLogic(CStateManager& mgr, const CGameCamera& camera,
                                                   const ICameraTargetGOC& target,
                                                   SCameraState& state) {
  if (mData.mCanDeactivate &&
      NCameraBehaviorHelpers::LooksWhereTargetGoes(mData.mFreeLookDeactivateData, state, camera,
                                                   target)) {
    state.mFreelookDone = true;
  }
}
