#include "MetroidPrime/Cameras/Behaviors/CPredictivePitchOrientationBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/CCameraPredictivePitchHintGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPredictivePitchOrientationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"
#include "libm.h"

using namespace NCameraBehaviorHelpers;

CPredictivePitchOrientationBehavior::CPredictivePitchOrientationBehavior(
    const SLdrPredictivePitchOrientationBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_PredictiveOrientation)
, mData(data)
, mRate(LdrToConvergence(data.mRateConvergence))
, mPitch(LdrToConvergence(data.mPitchConvergence)) {}

CPredictivePitchOrientationBehavior::~CPredictivePitchOrientationBehavior() {}

void CPredictivePitchOrientationBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                                SCameraState& state) {
  mPitch->ResetToValue(GetDesiredPitch(mgr, camera, state).AsDegrees());
  mRate->ResetToValue(1.f);
  UpdateOrientation(state);
}

void CPredictivePitchOrientationBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                    const CGameCamera& camera,
                                                    SCameraState& state) {
  Reset(mgr, camera, state);
}

void CPredictivePitchOrientationBehavior::Update(CStateManager& mgr, float dt,
                                                 const CGameCamera& camera, SCameraState& state) {
  const CCameraPredictivePitchHintGOC* hint =
      mgr.GetDisplayManager()->GetCameraManager()->GetPredictivePitchHint(mgr);
  const CRelAngle pitch =
      hint != nullptr
          ? CRelAngle::FromDegrees(hint->GetData().mPitch)
          : GetDesiredPitch(mgr, camera, state);
  mPitch->SetTarget(pitch.AsDegrees());
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target != nullptr) {
    const NCameraTarget::EIncludePlatformMotion platform = GetPlatformMotion(camera);
    const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
    float rate =
        mData.mSpeedSpline.EvaluateAt(motion.GetVelocity(platform).Magnitude(), nullptr);
    rate *= mData.mTurnSpline.EvaluateAt(__builtin_fabsf(motion.GetLateralTurn(platform)), nullptr);
    if (hint != nullptr) {
      const SLdrCameraPredictivePitchHint& properties = hint->GetData();
      rate = CMath::Clamp(properties.mMinRate, rate, properties.mMaxRate);
    }
    mRate->SetTarget(rate);
  }
  mRate->Update(dt);
  mPitch->Update(mRate->GetValue() * dt);
  UpdateOrientation(state);
}

// From the slope of the ground, how the camera looks at it, and how the target rises or falls.
CRelAngle CPredictivePitchOrientationBehavior::GetDesiredPitch(const CStateManager& mgr,
                                                               const CGameCamera& camera,
                                                               const SCameraState& state) const {
  const float last = mPitch->GetTarget();
  const CCameraManager* cameras = mgr.GetDisplayManager()->GetCameraManager();
  const CCameraPredictivePitchHintGOC* hint = cameras->GetPredictivePitchHint(mgr);
  if (hint != nullptr) {
    return CRelAngle::FromDegrees(hint->GetData().mPitch);
  }
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return CRelAngle::FromDegrees(last);
  }

  const CVector3f normal = target->GetSurfaceNormal(mgr);
  const CVector3f forward = GetForward(state);
  const CVector3f along =
      (forward - normal * CVector3f::Dot(normal, forward)).AsNormalizedOrZero();
  const float slope = along.GetZ() == 0.f && along.GetX() == 0.f && along.GetY() == 0.f
                          ? 0.f
                          : CRelAngle::FromRadians(float(asin(along.GetY()))).AsDegrees();
  float pitch =
      CRelAngle::FromDegrees(mData.mSurfaceSpline.EvaluateAt(slope, nullptr)).AsRadians();

  const CVector3f desired = target->GetDesiredCameraHeading(mgr);
  const CVector3f heading =
      CVector3f(desired.GetX(), 0.f, desired.GetZ()).AsNormalizedOrZero();
  const CVector3f direction =
      CVector3f(state.mTransform.Get(0, 2), 0.f, state.mTransform.Get(2, 2)).AsNormalizedOrZero();
  const CRelAngle turn = GetTurn(CVector2f(direction.GetX(), direction.GetZ()),
                                 CVector2f(heading.GetX(), heading.GetZ()));
  pitch += CRelAngle::FromDegrees(mData.mHeadingSpline.EvaluateAt(turn.AsDegrees(), nullptr))
               .AsRadians();

  const CVector3f velocity = target->GetTargetMotion().GetVelocity(NCameraTarget::kIPM_No);
  const float climb = float(atan2(
      velocity.GetY(), CVector3f(velocity.GetX(), 0.f, velocity.GetZ()).Magnitude()));
  pitch += CRelAngle::FromDegrees(mData.mMotionSpline.EvaluateAt(
                                      CRelAngle::FromRadians(-climb).AsDegrees(), nullptr))
               .AsRadians();

  if (state.mTargetInCombat) {
    return CRelAngle::FromRadians(pitch + CRelAngle::FromDegrees(mData.mCombatPitch).AsRadians());
  }
  if (!(__builtin_fabsf(mData.mSecondaryTargetPitch) < 1e-5f)) {
    const float maxDistance = mData.mMaxSecondaryTargetDistance;
    for (const TUniqueId& id : cameras->GetCameraTargetList()) {
      const ICameraTargetGOC* other =
          ICameraTargetGOC::CastInterface(mgr.GetObjectManager().GetComponentById(id));
      if (other == nullptr || !other->IsReallyActive() ||
          other->GetTargetPriority(mgr) != ICameraTargetGOC::kTP_Secondary) {
        continue;
      }
      // The game takes the same target twice, so this is always near.
      const CVector3f offset =
          other->GetTransform(mgr).GetColumn(3) - other->GetTransform(mgr).GetColumn(3);
      if (offset.MagSquared() <= maxDistance * maxDistance) {
        return CRelAngle::FromRadians(
            pitch + CRelAngle::FromDegrees(mData.mSecondaryTargetPitch).AsRadians());
      }
    }
  }
  return CRelAngle::FromRadians(pitch);
}

void CPredictivePitchOrientationBehavior::UpdateOrientation(SCameraState& state) {
  const CRelAngle pitch = CRelAngle::FromDegrees(mPitch->GetValue());
  if (!state.mFreelookAngles.valid()) {
    if (!mData.mKeepOrientation) {
      state.mTransform.MakeUpright();
      state.mTransform.RotateLocalX(pitch);
      return;
    }
    state.mFreelookAngles = CEulerAngles::skIdentity;
  }
  state.mFreelookAngles->SetPitch(pitch);
  state.mTransform.SetRotation(CEulerAngles::ToMatrix3f(*state.mFreelookAngles));
}
