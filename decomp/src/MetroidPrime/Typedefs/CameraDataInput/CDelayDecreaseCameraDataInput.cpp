#include "MetroidPrime/Typedefs/CameraDataInput/CDelayDecreaseCameraDataInput.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

CDelayDecreaseCameraDataInput::CDelayDecreaseCameraDataInput(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraDataInput(properties)
, mInput(ICameraDataInput::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICameraDataInput >& >(GetData().mInput)))
, mConvergence(LdrToConvergence(GetData().mConvergence))
, mDelayTimer(0.f)
, mValue(0.f) {}

CDelayDecreaseCameraDataInput::~CDelayDecreaseCameraDataInput() {}

void CDelayDecreaseCameraDataInput::Initialize(const CStateManager& mgr, const CGameCamera& camera) {
  if (mInput.get() != nullptr) {
    mInput->Initialize(mgr, camera);
  }
}

float CDelayDecreaseCameraDataInput::ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                    const SCameraState& state) {
  mValue = mInput.get() != nullptr ? mInput->ResetValue(mgr, camera, state) : 0.f;
  mConvergence->ResetToValue(mValue);
  return GetValue();
}

float CDelayDecreaseCameraDataInput::ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                      const SCameraState& state, float dt) {
  if (mInput.get() == nullptr) {
    mValue = 0.f;
    return GetValue();
  }
  const float last = mInput->GetValue();
  const float input = mInput->ComputeValue(mgr, camera, state, dt);
  const SLdrDelayDecreaseCameraDataInput& data = GetData();
  if (mValue <= input) {
    mDelayTimer = data.mDelay;
    mConvergence->ResetToValue(input);
    mValue = input;
  } else if (last < input && data.mResetDelayOnIncrease) {
    mDelayTimer = data.mDelay;
    mConvergence->ResetToValue(mValue);
  } else {
    mDelayTimer = CMath::FastMax(0.f, mDelayTimer - dt);
    if (!(mDelayTimer > 0.f)) {
      mConvergence->SetTarget(input);
      mValue = mConvergence->Update(dt);
    }
  }
  return GetValue();
}

void CDelayDecreaseCameraDataInput::Cleanup(const CStateManager& mgr) {
  if (mInput.get() != nullptr) {
    mInput->Cleanup(mgr);
  }
}

float CDelayDecreaseCameraDataInput::GetValue() const { return mValue; }

TYPEDEF_CLASS_SOURCE(DelayDecreaseCameraDataInput, 0xeb849ee6)
TYPEDEF_CLASS_BUILDS(DelayDecreaseCameraDataInput, CameraDataInput)
