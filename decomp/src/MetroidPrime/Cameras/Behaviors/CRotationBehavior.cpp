#include "MetroidPrime/Cameras/Behaviors/CRotationBehavior.hpp"

#include "Kyoto/Math/CQuaternion.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRotationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"
#include "libm.h"

CRotationBehavior::CRotationBehavior(const SLdrRotationBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_Rotation)
, mData(data)
, mConvergence(LdrToConvergence(data.mConvergence)) {}

CRotationBehavior::~CRotationBehavior() {}

void CRotationBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                              SCameraState& state) {
  mConvergence->ResetToValue(0.f);
  if (state.mDesiredLookAtPosition.valid()) {
    state.mTransform =
        CTransform4f::LookAt(state.mTransform.GetColumn(3), *state.mDesiredLookAtPosition,
                             CVector3f::skUpVector, 1.9073486e-6f);
  }
}

void CRotationBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                  const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CRotationBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                               SCameraState& state) {
  CVector3f direction = state.mTransform.GetColumn(2);
  float distance = 1.f;
  if (state.mDesiredLookAtPosition.valid()) {
    const CVector3f toLookAt = *state.mDesiredLookAtPosition - state.mTransform.GetColumn(3);
    if (toLookAt.IsNormalizable()) {
      direction = toLookAt;
      distance = direction.NormalizeWithMagnitude();
    }
  }
  const CVector3f last = camera.GetState().mTransform.GetColumn(2);
  const float cosAngle = CVector3f::Dot(last, direction);
  if (!(cosAngle < 1.f)) {
    return;
  }
  // The convergence brings the angle left to zero.
  mConvergence->SetValue(CRelAngle::FromRadians(float(acos(double(cosAngle)))).AsDegrees());
  const float angle = mConvergence->Update(dt);
  if (__builtin_fabsf(angle) < 1e-5f) {
    return;
  }
  const CQuaternion turn = CQuaternion::SafeShortestRotationArcClamped(
      direction, last, CRelAngle::FromDegrees(angle));
  NCameraState::set_look_at_position(state.mTransform.GetColumn(3) +
                                         turn.Transform(direction) * distance,
                                     state, CVector3f::skUpVector);
}
