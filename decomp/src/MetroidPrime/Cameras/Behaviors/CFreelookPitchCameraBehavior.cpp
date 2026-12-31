#include "MetroidPrime/Cameras/Behaviors/CFreelookPitchCameraBehavior.hpp"

#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/NPlayerMovementHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreelookPitchBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

CFreelookPitchCameraBehavior::CFreelookPitchCameraBehavior(
    const SLdrFreelookPitchBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_FreelookPitch)
, mData(data)
, mConvergence(LdrToConvergence(data.mConvergence))
, mPitch(data.mInitialPitch) {}

CFreelookPitchCameraBehavior::~CFreelookPitchCameraBehavior() {}

void CFreelookPitchCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                         SCameraState& state) {
  mPitch = mData.mInitialPitch;
  mConvergence->ResetToValue(mPitch);
}

void CFreelookPitchCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                             const CGameCamera& camera, SCameraState& state) {
  mPitch = mData.mInitialPitch;
  if (from.GetState().mFreelookAngles.valid()) {
    mPitch = from.GetState().mFreelookAngles->GetPitch().AsDegrees();
  }
  mConvergence->ResetToValue(mPitch);
}

void CFreelookPitchCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                          SCameraState& state) {
  const float input = NPlayerMovementHelpers::GetCameraControlVector(mgr).GetY();
  float pitch = mPitch;
  if (input > 0.f) {
    pitch = pitch + input * (mData.mMaxPitch - pitch);
  } else if (input < 0.f) {
    pitch = pitch - input * (mData.mMinPitch - pitch);
  }
  mConvergence->SetTarget(pitch);
  mConvergence->Update(dt);
  if (!state.mFreelookAngles.valid()) {
    state.mFreelookAngles = CEulerAngles(CRelAngle::FromRadians(0.f), CRelAngle::FromRadians(0.f),
                                         CRelAngle::FromRadians(0.f),
                                         CEulerAngles::kRO_PitchYawRoll);
  }
  state.mFreelookAngles->SetPitch(CRelAngle::FromDegrees(mConvergence->GetValue()));
}
