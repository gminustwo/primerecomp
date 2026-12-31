#include "MetroidPrime/Typedefs/CameraDataInput/CDisplacementFromCameraDataInput.hpp"

#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraDataInput.hpp"

CDisplacementFromCameraDataInput::CDisplacementFromCameraDataInput(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraDataInput(properties)
, mValue(0.f) {}

CDisplacementFromCameraDataInput::~CDisplacementFromCameraDataInput() {}

void CDisplacementFromCameraDataInput::Initialize(const CStateManager& mgr, const CGameCamera& camera) {}

float CDisplacementFromCameraDataInput::ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                    const SCameraState& state) {
  mValue = 0.f;
  UpdateValue(mgr, camera, state);
  return GetValue();
}

void CDisplacementFromCameraDataInput::UpdateValue(const CStateManager& mgr, const CGameCamera& camera, const SCameraState& state) {
  const SLdrDisplacementFromCameraDataInput& data = GetData();
  const rstl::optional_object< CVector3f > from = NCameraDataInput::get_position(
      mgr, camera, state, NCameraDataInput::EPositionType(data.mFrom));
  const rstl::optional_object< CVector3f > to = NCameraDataInput::get_position(
      mgr, camera, state, NCameraDataInput::EPositionType(data.mTo));
  if (from.valid() && to.valid()) {
    mValue = NCameraDataInput::get_displacement(
        mgr, state, *to - *from,
        NCameraDataInput::EDisplacementType(data.mCameraDataInputDisplacementType));
  }
}

float CDisplacementFromCameraDataInput::ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                      const SCameraState& state, float dt) {
  UpdateValue(mgr, camera, state);
  return GetValue();
}

float CDisplacementFromCameraDataInput::GetValue() const { return mValue; }

void CDisplacementFromCameraDataInput::Cleanup(const CStateManager& mgr) {}

TYPEDEF_CLASS_SOURCE(DisplacementFromCameraDataInput, 0xb4f0a604)
TYPEDEF_CLASS_BUILDS(DisplacementFromCameraDataInput, CameraDataInput)
