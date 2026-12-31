#include "MetroidPrime/Typedefs/CameraDataInput/CAccumulatedTimeCameraDataInput.hpp"

CAccumulatedTimeCameraDataInput::CAccumulatedTimeCameraDataInput(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraDataInput(properties)
, mTime(0.f) {}

CAccumulatedTimeCameraDataInput::~CAccumulatedTimeCameraDataInput() {}

void CAccumulatedTimeCameraDataInput::Initialize(const CStateManager& mgr, const CGameCamera& camera) {}

float CAccumulatedTimeCameraDataInput::ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                    const SCameraState& state) {
  mTime = 0.f;
  return 0.f;
}

float CAccumulatedTimeCameraDataInput::GetValue() const { return mTime; }

float CAccumulatedTimeCameraDataInput::ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                      const SCameraState& state, float dt) {
  mTime += dt;
  const SLdrAccumulatedTimeCameraDataInput& data = GetData();
  if (data.mMaxTime > 0.f && mTime > data.mMaxTime) {
    mTime = data.mLoop ? mTime - data.mMaxTime : data.mMaxTime;
  }
  return mTime;
}

void CAccumulatedTimeCameraDataInput::Cleanup(const CStateManager& mgr) {}

TYPEDEF_CLASS_SOURCE(AccumulatedTimeCameraDataInput, 0x2783fb7f)
TYPEDEF_CLASS_BUILDS(AccumulatedTimeCameraDataInput, CameraDataInput)
