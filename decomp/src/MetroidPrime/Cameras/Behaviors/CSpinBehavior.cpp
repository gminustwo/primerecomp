#include "MetroidPrime/Cameras/Behaviors/CSpinBehavior.hpp"

#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpinCameraBehaviorData.hpp"

CSpinBehavior::CSpinBehavior(const SLdrSpinCameraBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_Rotation), mData(data) {}

CSpinBehavior::~CSpinBehavior() {}

void CSpinBehavior::Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) {
  if (state.mDesiredLookAtPosition.valid()) {
    state.mTransform =
        CTransform4f::LookAt(state.mTransform.GetColumn(3), *state.mDesiredLookAtPosition,
                             CVector3f::skUpVector, 1.9073486e-6f);
  }
}

void CSpinBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                              const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CSpinBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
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
  direction = CTransform4f::RotateAxisAngle(
                  CUnitVector3f(state.mTransform.GetColumn(1)),
                  CRelAngle::FromDegrees(mData.mRotationSpeed * dt))
                  .Rotate(direction);
  if (CVector3f::Dot(direction, camera.GetState().mTransform.GetColumn(2)) < 1.f) {
    NCameraState::set_look_at_position(direction * distance + state.mTransform.GetColumn(3),
                                       state, CVector3f::skUpVector);
  }
}
