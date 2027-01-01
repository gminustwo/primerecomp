#include "MetroidPrime/Cameras/Behaviors/CFOVInputCameraBehavior.hpp"

#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFOVInputBehaviorData.hpp"

CFOVInputCameraBehavior::CFOVInputCameraBehavior(const SLdrFOVInputBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_FOVInput)
, mData(data)
, mInput(ICameraDataInput::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICameraDataInput >& >(data.mInput))) {}

CFOVInputCameraBehavior::~CFOVInputCameraBehavior() {}

void CFOVInputCameraBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  CCameraBehavior::Initialize(mgr, camera);
  if (mData.mInput.get() != nullptr) {
    mInput->Initialize(mgr, camera);
  }
}

void CFOVInputCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                    SCameraState& state) {
  if (mInput.get() != nullptr) {
    mInput->ResetValue(mgr, camera, state);
    ComputeFOV(mgr, camera, state);
  }
}

void CFOVInputCameraBehavior::ComputeFOV(CStateManager& mgr, const CGameCamera& camera,
                                         SCameraState& state) const {
  if (mInput.get() != nullptr) {
    state.mVerticalFov =
        CAbsAngle::FromDegrees(mData.mSpline.EvaluateAt(mInput->GetValue(), nullptr));
  }
}

void CFOVInputCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                        const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CFOVInputCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                     SCameraState& state) {
  if (mInput.get() != nullptr) {
    mInput->ComputeValue(mgr, camera, state, dt);
    ComputeFOV(mgr, camera, state);
  }
}

void CFOVInputCameraBehavior::Cleanup(CStateManager& mgr, const CGameCamera& camera) {
  if (mInput.get() != nullptr) {
    mInput->Cleanup(mgr);
  }
}
