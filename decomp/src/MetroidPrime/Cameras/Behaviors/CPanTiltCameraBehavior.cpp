#include "MetroidPrime/Cameras/Behaviors/CPanTiltCameraBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPanTiltBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

static const float skNoWait = -1.f;

CPanTiltCameraBehavior::CPanTiltCameraBehavior(const SLdrPanTiltBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_PanTilt)
, mData(data)
, mPan(LdrToConvergence(data.mPanConvergence))
, mPanWait(skNoWait)
, mTilt(LdrToConvergence(data.mTiltConvergence))
, mTiltWait(skNoWait) {}

CPanTiltCameraBehavior::~CPanTiltCameraBehavior() {}

void CPanTiltCameraBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  mPan->ResetToValue(0.f);
  mTilt->ResetToValue(0.f);
}

void CPanTiltCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                   SCameraState& state) {
  mPan->ResetToValue(0.f);
  mTilt->ResetToValue(0.f);
}

void CPanTiltCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                       const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CPanTiltCameraBehavior::ProcessInput(CStateManager& mgr, const CFinalInput& input,
                                          const CGameCamera& camera) {
  if (mInput.valid() || !mData.mUseInput) {
    return;
  }
  const CCommandFrame& commands = mgr.GetCommandFrame(camera.GetPlayerIndex());
  const float pan =
      commands.GetAnalogInput(mData.mPanCommand, input, CCommandFrame::kFM_Filtered);
  const float tilt =
      commands.GetAnalogInput(mData.mTiltCommand, input, CCommandFrame::kFM_Filtered);
  mInput = CVector2f(pan, tilt);
}

static inline bool IsMoving(const ICameraTargetGOC& target) {
  const CVector3f& direction = target.GetTargetMotion().GetDirection(NCameraTarget::kIPM_No);
  return direction.GetX() != 0.f || direction.GetY() != 0.f || direction.GetZ() != 0.f;
}

// Both work alike: full speed at half the stick's way; back to the middle a while after.
static inline void UpdateAxis(CConvergence& convergence, float& wait, float input, float negative,
                              float positive, bool recenter, bool recenterWhenMoving, float delay,
                              const ICameraTargetGOC* target, float dt) {
  if (__builtin_fabsf(input) < 1e-5f && recenter) {
    if (wait == skNoWait) {
      wait = delay;
    }
    if (target != nullptr && recenterWhenMoving && IsMoving(*target)) {
      wait = 0.f;
    }
    wait -= dt;
    if (wait <= 0.f) {
      convergence.SetTarget(0.f);
      wait = 0.f;
    } else {
      convergence.SetTarget(convergence.GetValue());
    }
  } else {
    convergence.SetTarget(input * (input > 0.f ? positive : negative));
    wait = skNoWait;
  }
}

void CPanTiltCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                    SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  const CVector2f& input = mInput.valid() ? *mInput : CVector2f::skZeroVector;
  const float pan = CMath::Clamp(-1.f, input.GetX() * 2.f, 1.f);
  const float tilt = CMath::Clamp(-1.f, input.GetY() * 2.f, 1.f);
  mInput.clear();
  UpdateAxis(*mPan, mPanWait, pan, mData.mNegativePan, mData.mPositivePan, mData.mRecenterPan,
             mData.mRecenterPanWhenMoving, mData.mPanRecenterDelay, target, dt);
  UpdateAxis(*mTilt, mTiltWait, tilt, mData.mNegativeTilt, mData.mPositiveTilt,
             mData.mRecenterTilt, mData.mRecenterTiltWhenMoving, mData.mTiltRecenterDelay, target,
             dt);
  const float side = mPan->Update(dt);
  const float up = mTilt->Update(dt);
  const CVector3f lookAt = NCameraState::get_desired_lookat_position(state);
  if (mData.mRotateLookAt) {
    const CVector3f local =
        state.mTransform.TransposeRotate(lookAt - state.mTransform.GetColumn(3));
    const CEulerAngles angles = CEulerAngles::FromPitchRollYaw(
        CRelAngle::FromDegrees(-up), CRelAngle::FromRadians(0.f), CRelAngle::FromDegrees(-side),
        CEulerAngles::kRO_PitchYawRoll);
    const CVector3f turned =
        state.mTransform * CEulerAngles::ToTransform4f(angles, CVector3f::skZeroVector) * local;
    NCameraState::set_look_at_position(turned, state, CVector3f::skUpVector);
    if (state.mFreelookAngles.valid()) {
      *state.mFreelookAngles += angles;
    }
  } else {
    NCameraState::set_look_at_position(
        lookAt + (state.mTransform.GetColumn(1) * up - state.mTransform.GetColumn(0) * side),
        state, CVector3f::skUpVector);
  }
}
