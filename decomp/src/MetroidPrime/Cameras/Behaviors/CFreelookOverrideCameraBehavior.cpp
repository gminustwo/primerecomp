#include "MetroidPrime/Cameras/Behaviors/CFreelookOverrideCameraBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraBuilder.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NPlayerMovementHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreelookOverrideBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"
#include "libm.h"

CFreelookOverrideCameraBehavior::CFreelookOverrideCameraBehavior(
    const SLdrFreelookOverrideBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_FreelookOverride)
, mData(data)
, mState(NCameraData::kFS_Inactive)
, mRecentering(LdrToConvergence(data.mConvergence))
, mTargetYaw(CAbsAngle::FromRadians(0.f))
, mStateChanged(false)
, mIdleTime(0.f) {}

CFreelookOverrideCameraBehavior::~CFreelookOverrideCameraBehavior() {}

void CFreelookOverrideCameraBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  CCameraBehavior::Initialize(mgr, camera);
  NCameraBuilder::build_camera_behaviors(mData.mBehaviors, mBehaviors);
  NCameraBuilder::build_camera_behaviors(mData.mFreelookBehaviors, mFreelookBehaviors);
  for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    behavior->Initialize(mgr, camera);
  }
  for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mFreelookBehaviors) {
    behavior->Initialize(mgr, camera);
  }
}

void CFreelookOverrideCameraBehavior::ProcessInput(CStateManager& mgr, const CFinalInput& input,
                                                   const CGameCamera& camera) {
  if (mState != NCameraData::kFS_Recentering &&
      NControlMapper::GetDigitalPressedInput(NControlCommands::kC_RecenterCamera, input)) {
    SetFreelookState(NCameraData::kFS_Recentering);
  }
  if (mStateChanged) {
    return;
  }
  switch (mState) {
  case NCameraData::kFS_Inactive:
    for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
      behavior->ProcessInput(mgr, input, camera);
    }
    break;
  case NCameraData::kFS_Active:
    for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mFreelookBehaviors) {
      behavior->ProcessInput(mgr, input, camera);
    }
    break;
  default:
    break;
  }
}

void CFreelookOverrideCameraBehavior::SetFreelookState(NCameraData::EFreelookState state) {
  if (mState != state) {
    mState = state;
    mStateChanged = true;
  }
}

void CFreelookOverrideCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                            SCameraState& state) {
  mState = NCameraData::kFS_Inactive;
  state.mFreelookState = NCameraData::kFS_Inactive;
  mStateChanged = false;
  for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    behavior->Reset(mgr, camera, state);
  }
}

void CFreelookOverrideCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                const CGameCamera& camera, SCameraState& state) {
  mState = NCameraData::kFS_Inactive;
  state.mFreelookState = NCameraData::kFS_Inactive;
  mStateChanged = false;
  for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    behavior->ResetFrom(mgr, from, camera, state);
  }
}

// The yaw at which something looks along this, seen from above.
static inline CAbsAngle GetYaw(const CVector2f& direction) {
  const float angle = float(acos(double(CMath::Clamp(-1.f, direction.GetY(), 1.f))));
  return CAbsAngle::FromRadians(direction.GetX() < 0.f ? 2.f * 3.1415927f - angle : angle);
}

void CFreelookOverrideCameraBehavior::Update(CStateManager& mgr, float dt,
                                             const CGameCamera& camera, SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  bool isIdle = true;
  if (target != nullptr) {
    const CVector2f control = NPlayerMovementHelpers::GetCameraControlVector(mgr);
    if (__builtin_fabsf(CVector2f::Dot(control, control)) < 1e-5f) {
      mIdleTime += dt;
      if (__builtin_fabsf(mData.mRecenterDelay) < 1e-5f ||
          (mData.mRecenterDelay > 0.f && mIdleTime >= mData.mRecenterDelay)) {
        SetFreelookState(NCameraData::kFS_Inactive);
      }
    } else {
      isIdle = false;
      mIdleTime = 0.f;
      if (mState == NCameraData::kFS_Inactive) {
        SetFreelookState(NCameraData::kFS_Active);
      }
    }
  }

  if (mStateChanged) {
    mStateChanged = false;
    switch (mState) {
    case NCameraData::kFS_Inactive:
      for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
        behavior->ResetFrom(mgr, camera, camera, state);
      }
      break;
    case NCameraData::kFS_Active:
      for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mFreelookBehaviors) {
        behavior->ResetFrom(mgr, camera, camera, state);
      }
      break;
    case NCameraData::kFS_Recentering:
      mRecentering->Reset();
      mRecentering->SetTarget(0.f);
      if (target != nullptr) {
        const SCameraState& last = camera.GetState();
        CVector2f direction(last.mTransform.Get(0, 2), last.mTransform.Get(2, 2));
        bool hasDirection = direction.IsNormalizable();
        if (!hasDirection) {
          const CVector3f lookAt = last.mDesiredLookAtPosition.valid()
                                       ? *last.mDesiredLookAtPosition
                                       : target->GetLookAtPosition(mgr, camera);
          direction = CVector2f(lookAt.GetX() - last.mTransform.Get(0, 3),
                                lookAt.GetZ() - last.mTransform.Get(2, 3));
          hasDirection = direction.IsNormalizable();
        }
        if (hasDirection) {
          direction.Normalize();
        } else {
          direction = CVector2f(1.f, 0.f);
        }
        const CTransform4f& xf = target->GetTransform(mgr);
        const CVector2f heading = CVector2f(xf.Get(0, 2), xf.Get(2, 2)).AsNormalizedOrZero();
        mTargetYaw = GetYaw(heading);
        float angle = CVector2f::GetAngleDiff(direction, heading);
        if (!(direction.GetX() * heading.GetY() - direction.GetY() * heading.GetX() >= 0.f)) {
          angle = -angle;
        }
        mRecentering->SetValue(CRelAngle::FromRadians(angle).AsDegrees());
      }
      break;
    }
  }

  switch (mState) {
  case NCameraData::kFS_Inactive:
    for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
      behavior->Update(mgr, dt, camera, state);
    }
    break;
  case NCameraData::kFS_Active:
    for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mFreelookBehaviors) {
      behavior->Update(mgr, dt, camera, state);
    }
    if (target != nullptr && isIdle && mData.mFreeLookDeactivateData.mAngle > 0.f) {
      if (NCameraBehaviorHelpers::LooksWhereTargetGoes(mData.mFreeLookDeactivateData, state,
                                                       camera, *target)) {
        SetFreelookState(NCameraData::kFS_Inactive);
      }
      if (target->ShouldBreakoutOfFreelook(mgr)) {
        SetFreelookState(NCameraData::kFS_Inactive);
      }
    }
    break;
  case NCameraData::kFS_Recentering:
    UpdateRecentering(dt, state);
    break;
  }
  state.mFreelookState = mState;
}

void CFreelookOverrideCameraBehavior::UpdateRecentering(float dt, SCameraState& state) {
  const float angle = mRecentering->Update(dt);
  if (__builtin_fabsf(angle) < 0.01f) {
    SetFreelookState(NCameraData::kFS_Inactive);
  }
  const float yaw = CRelAngle::FromDegrees(angle).AsRadians() + mTargetYaw.AsRadians();
  if (!state.mFreelookAngles.valid()) {
    state.mFreelookAngles = CEulerAngles::skIdentity;
  }
  state.mFreelookAngles->SetYaw(CRelAngle::FromRadians(yaw));
  state.mTransform.SetRotation(CEulerAngles::ToMatrix3f(*state.mFreelookAngles));
}

void CFreelookOverrideCameraBehavior::Cleanup(CStateManager& mgr, const CGameCamera& camera) {
  for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mBehaviors) {
    behavior->Cleanup(mgr, camera);
  }
  for (rstl::ncrc_ptr< CCameraBehavior >& behavior : mFreelookBehaviors) {
    behavior->Cleanup(mgr, camera);
  }
}
