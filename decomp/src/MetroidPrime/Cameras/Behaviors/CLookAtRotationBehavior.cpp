#include "MetroidPrime/Cameras/Behaviors/CLookAtRotationBehavior.hpp"

#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLookAtRotationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

CLookAtRotationBehavior::CLookAtRotationBehavior(const SLdrLookAtRotationBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_LookAtRotation)
, mData(data)
, mConvergence(LdrToConvergence(data.mConvergence)) {}

CLookAtRotationBehavior::~CLookAtRotationBehavior() {}

void CLookAtRotationBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                    SCameraState& state) {
  mConvergence->ResetToValue(0.f);
  if (state.mDesiredLookAtPosition.valid()) {
    state.mTransform =
        CTransform4f::LookAt(state.mTransform.GetColumn(3), *state.mDesiredLookAtPosition,
                             CVector3f::skUpVector, 1.9073486e-6f);
  }
}

void CLookAtRotationBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                        const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CLookAtRotationBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                     SCameraState& state) {
  const CVector3f last = camera.GetDesiredLookAtPosition();
  const CVector3f desired = NCameraState::get_desired_lookat_position(state);
  CVector3f direction = desired - last;
  const float distance = direction.IsNormalizable() ? direction.NormalizeWithMagnitude() : 0.f;
  mConvergence->SetValue(distance);
  const float left = mConvergence->Update(dt);
  NCameraState::set_look_at_position(desired - direction * left, state, CVector3f::skUpVector);
}
