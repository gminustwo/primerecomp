#include "MetroidPrime/Cameras/Behaviors/CFirstPersonAimCameraBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/NPlayerMovementHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFirstPersonAimBehaviorData.hpp"
#include "libm.h"

using namespace NCameraBehaviorHelpers;

static constexpr CVector2f kUp(0.f, 1.f);

CFirstPersonAimCameraBehavior::CFirstPersonAimCameraBehavior(
    const SLdrFirstPersonAimBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_FirstPersonAim)
, mData(data)
, mBoostTime(0.f)
, mMaxBoostCosine(cosf(data.mMaxBoostAngle))
, x20_(0.f)
, mLastControl(CVector2f::skZeroVector)
, mBase(CTransform4f::skIdentity)
, mYaw(CRelAngle::FromRadians(0.f))
, mPitch(CRelAngle::FromRadians(0.f))
, mIgnorePitch(false) {}

CFirstPersonAimCameraBehavior::~CFirstPersonAimCameraBehavior() {}

// Upright, looking along a direction without its height.
static inline CTransform4f GetBase(const CVector3f& flat) {
  return CTransform4f::FromColumns(-CVector3f::Cross(flat, CVector3f::skUpVector),
                                   CVector3f::skUpVector, flat, CVector3f::skZeroVector);
}

void CFirstPersonAimCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                          SCameraState& state) {
  mBoostTime = 0.f;
  x20_ = 0.f;
  mLastControl = CVector2f::skZeroVector;
  mBase = CTransform4f::skIdentity;
  mYaw = CRelAngle::FromRadians(0.f);
  mPitch = CRelAngle::FromRadians(0.f);
  if (mData.mResetPitch) {
    mPitch = CRelAngle::FromDegrees(mData.mInitialPitch);
  }
  mIgnorePitch = false;
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target != nullptr) {
    const CVector3f heading = target->GetDesiredCameraHeading(mgr);
    CVector3f flat(heading.GetX(), 0.f, heading.GetZ());
    flat.NormalizeOrZero();
    mBase = GetBase(flat);
    SetTransform(target->GetLookAtPosition(mgr, camera), state);
  }
}

void CFirstPersonAimCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                              const CGameCamera& camera, SCameraState& state) {
  const CCameraManager* cameras = mgr.GetDisplayManager()->GetCameraManager();
  const ICameraTargetGOC* target = from.GetWatchedObject(mgr);
  if (target == nullptr && cameras->IsInInterpolationCamera() &&
      cameras->IsInterpolationCamera(from)) {
    target = cameras->GetGameCamera(mgr).GetWatchedObject(mgr);
  }
  if (target == nullptr) {
    if (CCinematicCamera::CastToConstPtr(&from) == nullptr) {
      Reset(mgr, camera, state);
    }
    return;
  }

  const CVector3f position = target->GetLookAtPosition(mgr, camera);
  mYaw = CRelAngle::FromRadians(0.f);
  const CVector3f forward = GetForward(from.GetState());
  CVector3f flat(forward.GetX(), 0.f, forward.GetZ());
  flat.NormalizeOrZero();
  mBase = GetBase(flat);
  if (mData.mResetPitch &&
      from.GetCameraBehaviorByType(NCameraData::kCBT_FirstPersonAim) == nullptr) {
    mPitch = CRelAngle::FromDegrees(mData.mInitialPitch);
  } else {
    const float angle = CVector3f::GetAngleDiff(forward, flat);
    mPitch = CRelAngle::FromRadians(CMath::FastFSel(forward.GetY(), angle, -angle));
  }
  SetTransform(position, state);
  mBoostTime = 0.f;
  x20_ = 0.f;
  mLastControl = CVector2f::skZeroVector;
  mIgnorePitch = false;
  if (mData.mIgnoreHeldPitch && CVector2f::IsAngleBetweenLessThanUsingCos(
                                    kUp, GetCameraControl(mgr), 0.7071f)) {
    mIgnorePitch = true;
  }
}

CVector2f CFirstPersonAimCameraBehavior::GetCameraControl(const CStateManager& mgr) const {
  return NPlayerMovementHelpers::GetCameraControlVector(mgr);
}

void CFirstPersonAimCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                           SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  CVector2f control = GetCameraControl(mgr);
  if (mData.mIgnoreHeldPitch) {
    if (close_enough(control, svector2_Identity, 0.0001f) ||
        !CVector2f::IsAngleBetweenLessThanUsingCos(control, kUp, 0.1736f)) {
      mIgnorePitch = false;
    } else if (mIgnorePitch) {
      control.SetY(0.f);
    }
  }
  float magnitude = control.Magnitude();
  if (!(__builtin_fabsf(magnitude) < 1e-5f)) {
    control /= magnitude;
    magnitude = mData.mStickSpline.EvaluateAt(magnitude, nullptr);
    control *= magnitude;
  }
  if (mData.mUseBoost) {
    if (magnitude > 0.975f &&
        CVector2f::IsAngleBetweenLessThanUsingCos(control, mLastControl, mMaxBoostCosine)) {
      mBoostTime += dt;
    } else {
      mBoostTime = 0.f;
    }
  }
  if (!(__builtin_fabsf(magnitude) < 1e-5f)) {
    x20_ = 0.f;
    const float yaw = control.GetX() * (mData.mYawSpeed + mData.mYawBoostSpline.EvaluateAt(
                                                              mBoostTime, nullptr));
    const float pitch = control.GetY() * (mData.mPitchSpeed + mData.mPitchBoostSpline.EvaluateAt(
                                                                  mBoostTime, nullptr));
    if (!(__builtin_fabsf(yaw) < 1e-5f)) {
      mYaw = CRelAngle::FromRadians(
          CAbsAngle::FromRadians(mYaw.AsRadians() + CRelAngle::FromDegrees(-(yaw * dt)).AsRadians())
              .AsRadians());
    }
    if (!(__builtin_fabsf(pitch) < 1e-5f)) {
      mPitch = CRelAngle::FromRadians(mPitch.AsRadians() -
                                      CRelAngle::FromDegrees(pitch * dt).AsRadians());
      mPitch = CRelAngle::FromDegrees(
          CMath::Clamp(mData.mMinPitch, mPitch.AsDegrees(), mData.mMaxPitch));
    }
  } else if (mData.x1ab_) {
    x20_ = 0.f;
  }
  SetTransform(target->GetLookAtPosition(mgr, camera), state);
  mLastControl = control;
}

void CFirstPersonAimCameraBehavior::SetTransform(const CVector3f& position, SCameraState& state) {
  CTransform4f xf = mBase;
  xf.RotateLocalY(mYaw);
  xf.RotateLocalX(mPitch);
  xf.SetTranslation(position);
  state.mTransform = xf;
}
