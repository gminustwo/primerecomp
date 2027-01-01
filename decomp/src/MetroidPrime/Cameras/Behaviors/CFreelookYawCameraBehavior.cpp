#include "MetroidPrime/Cameras/Behaviors/CFreelookYawCameraBehavior.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/NPlayerMovementHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreelookYawBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

CFreelookYawCameraBehavior::CFreelookYawCameraBehavior(const SLdrFreelookYawBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_FreelookYaw)
, mData(data)
, mConvergence(LdrToConvergence(data.mConvergence)) {}

CFreelookYawCameraBehavior::~CFreelookYawCameraBehavior() {}

void CFreelookYawCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                       SCameraState& state) {
  mConvergence->ResetToValue(0.f);
}

void CFreelookYawCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                           const CGameCamera& camera, SCameraState& state) {
  mConvergence->ResetToValue(0.f);
}

void CFreelookYawCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                        SCameraState& state) {
  if (CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject) == nullptr) {
    return;
  }
  const float input = NPlayerMovementHelpers::GetCameraControlVector(mgr).GetX();
  const rstl::optional_object< CEulerAngles >& last = camera.GetState().mFreelookAngles;
  if (!last.valid()) {
    return;
  }
  mConvergence->SetTarget(input *
                          mData.mSpline.EvaluateAt(last->GetPitch().AsDegrees(), nullptr));
  const float speed = mConvergence->Update(dt);
  const CAbsAngle lastYaw = CAbsAngle::FromRadians(last->GetYaw().AsRadians());
  const CAbsAngle yaw =
      CAbsAngle::FromRadians(lastYaw.AsRadians() + speed * dt * -(3.1415927f / 180.f));
  if (!state.mFreelookAngles.valid()) {
    state.mFreelookAngles = CEulerAngles(CRelAngle::FromRadians(0.f), CRelAngle::FromRadians(0.f),
                                         CRelAngle::FromRadians(0.f),
                                         CEulerAngles::kRO_PitchYawRoll);
  }
  state.mFreelookAngles->SetYaw(CRelAngle::FromRadians(yaw.AsRadians()));
  state.mTransform.SetRotation(CEulerAngles::ToMatrix3f(*state.mFreelookAngles));
}
