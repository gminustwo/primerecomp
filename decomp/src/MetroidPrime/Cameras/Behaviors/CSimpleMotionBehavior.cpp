#include "MetroidPrime/Cameras/Behaviors/CSimpleMotionBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSimpleMotionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

static inline rstl::ncrc_ptr< CCameraBehavior >
FindBehavior(const CGameCamera::TBehaviors& behaviors, NCameraData::ECameraBehaviorType type) {
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : behaviors) {
    if (behavior->GetType() == type) {
      return behavior;
    }
  }
  return rstl::ncrc_ptr< CCameraBehavior >();
}

rstl::ncrc_ptr< CCameraBehavior > get_motion_behavior(const CGameCamera& camera) {
  return FindBehavior(camera.GetBehaviors(), NCameraData::kCBT_SimpleMotion);
}

CSimpleMotionBehavior::CSimpleMotionBehavior(const SLdrSimpleMotionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_SimpleMotion)
, mData(data)
, mMotion(LdrToConvergence(data.mMotionConvergence))
, mVertical(data.mSeparateVertical ? LdrToConvergence(data.mVerticalConvergence) : nullptr) {
  if (mVertical.get() != nullptr) {
    mVerticalFactor.reset(LdrToConvergence(data.mVerticalFactorConvergence));
  }
}

CSimpleMotionBehavior::~CSimpleMotionBehavior() {}

void CSimpleMotionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                  SCameraState& state) {
  if (mMotion.get() != nullptr) {
    mMotion->ResetToValue(0.f);
  }
  if (mVertical.get() != nullptr) {
    mVertical->ResetToValue(0.f);
  }
  if (mVerticalFactor.get() != nullptr) {
    mVerticalFactor->ResetToValue(1.f);
  }
  NCameraState::set_desired_position(state.mTransform.GetColumn(3), state);
}

void CSimpleMotionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                      const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
  const rstl::ncrc_ptr< CCameraBehavior > behavior =
      FindBehavior(from.GetBehaviors(), NCameraData::kCBT_SimpleMotion);
  if (behavior.get() != nullptr) {
    const CSimpleMotionBehavior* other = static_cast< const CSimpleMotionBehavior* >(behavior.get());
    if (mMotion.get() != nullptr && other->mMotion.get() != nullptr) {
      mMotion->ResetFrom(other->mMotion.get());
    }
    if (mVertical.get() != nullptr && other->mVertical.get() != nullptr) {
      mVertical->ResetFrom(other->mVertical.get());
    }
    if (mVerticalFactor.get() != nullptr && other->mVerticalFactor.get() != nullptr) {
      mVerticalFactor->ResetFrom(other->mVerticalFactor.get());
    }
  }
}

void CSimpleMotionBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                   SCameraState& state) {
  if (mMotion.get() == nullptr && mVertical.get() == nullptr) {
    return;
  }
  const CVector3f last = camera.GetState().mTransform.GetColumn(3);
  CVector3f position = state.mTransform.GetColumn(3);
  NCameraState::set_desired_position(position, state);
  if (mMotion.get() != nullptr) {
    CVector3f direction = last - position;
    if (mVertical.get() != nullptr) {
      direction.SetY(0.f);
    }
    const float distance = direction.IsNormalizable() ? direction.NormalizeWithMagnitude() : 0.f;
    mMotion->SetValue(distance);
    const float left = mMotion->Update(dt);
    if (distance > 0.f) {
      position = direction * left + position;
    }
  }
  if (mVertical.get() != nullptr) {
    const float height = last.GetY() - position.GetY();
    mVertical->SetValue(height);
    const float factor = UpdateVerticalMotionFactor(mgr, dt, state.mWatchedObject, height);
    const float left = mVertical->Update(factor * dt);
    if (!(__builtin_fabsf(left) < 1e-5f)) {
      position.SetY(left + position.GetY());
    }
  }
  state.mTransform.SetTranslation(position);
}

// How much faster the camera goes up and down for how fast the target moves.
float CSimpleMotionBehavior::UpdateVerticalMotionFactor(const CStateManager& mgr, float dt,
                                                        TUniqueId target, float height) {
  if (mVerticalFactor.get() == nullptr) {
    return 1.f;
  }
  if (__builtin_fabsf(height) < 0.001f) {
    mVerticalFactor->ResetToValue(1.f);
    return 1.f;
  }
  const ICameraTargetGOC* watched = CGameCamera::GetWatchedObjectById(mgr, target);
  if (watched == nullptr) {
    return 1.f;
  }
  CVector3f moved = watched->GetTargetMotion().GetDisplacement(NCameraTarget::kIPM_Yes);
  float highest = mData.mMaxVerticalFactor;
  if (height * moved.GetY() >= 0.f) {
    moved.SetY(0.f);
  } else if (moved.GetY() < 0.f && mData.mFallingVerticalFactor > 0.f) {
    highest = mData.mFallingVerticalFactor;
  }
  const float t = CMath::Clamp(0.f,
                               moved.Magnitude() * FastReciprocalF(dt) *
                                   FastReciprocalF(mData.mVerticalFactorSpeed),
                               1.f);
  mVerticalFactor->SetTarget(mData.mMinVerticalFactor +
                             (highest - mData.mMinVerticalFactor) * t);
  return mVerticalFactor->Update(dt);
}
