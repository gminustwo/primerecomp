#include "MetroidPrime/Typedefs/CameraDataInput/CConvergeCameraDataInput.hpp"

#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

CConvergeCameraDataInput::CConvergeCameraDataInput(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraDataInput(properties)
, mInput(ICameraDataInput::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICameraDataInput >& >(GetData().mInput)))
, mConvergence(LdrToConvergence(GetData().mConvergence)) {}

CConvergeCameraDataInput::~CConvergeCameraDataInput() {}

void CConvergeCameraDataInput::Initialize(const CStateManager& mgr, const CGameCamera& camera) {
  if (mInput.get() != nullptr) {
    mInput->Initialize(mgr, camera);
  }
}

float CConvergeCameraDataInput::ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                    const SCameraState& state) {
  mConvergence->ResetToValue(mInput.get() != nullptr ? mInput->ResetValue(mgr, camera, state)
                                                     : 0.f);
  return GetValue();
}

float CConvergeCameraDataInput::ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                      const SCameraState& state, float dt) {
  mConvergence->SetTarget(
      mInput.get() != nullptr ? mInput->ComputeValue(mgr, camera, state, dt) : 0.f);
  mConvergence->Update(dt);
  return GetValue();
}

float CConvergeCameraDataInput::GetValue() const { return mConvergence->GetValue(); }

void CConvergeCameraDataInput::Cleanup(const CStateManager& mgr) {
  if (mInput.get() != nullptr) {
    mInput->Cleanup(mgr);
  }
}

TYPEDEF_CLASS_SOURCE(ConvergeCameraDataInput, 0xb1503217)
TYPEDEF_CLASS_BUILDS(ConvergeCameraDataInput, CameraDataInput)
