#include "MetroidPrime/Typedefs/CameraDataInput/CTargetSpeedCameraDataInput.hpp"

#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"

CTargetSpeedCameraDataInput::CTargetSpeedCameraDataInput(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraDataInput(properties)
, mValue(0.f) {}

CTargetSpeedCameraDataInput::~CTargetSpeedCameraDataInput() {}

void CTargetSpeedCameraDataInput::Initialize(const CStateManager& mgr, const CGameCamera& camera) {}

float CTargetSpeedCameraDataInput::ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                    const SCameraState& state) {
  mValue = 0.f;
  UpdateValue(mgr, camera, state);
  return GetValue();
}

void CTargetSpeedCameraDataInput::UpdateValue(const CStateManager& mgr, const CGameCamera& camera, const SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    mValue = 0.f;
    return;
  }
  const SLdrTargetSpeedCameraDataInput& data = GetData();
  CVector3f velocity = target->GetTargetMotion().GetVelocity(
      camera.GetFlags().mIncludePlatformMotion ? NCameraTarget::kIPM_Yes : NCameraTarget::kIPM_No);
  if (!data.mHorizontal) {
    velocity.SetX(0.f);
    velocity.SetZ(0.f);
  }
  if (!data.mVertical) {
    velocity.SetY(0.f);
  }
  if (data.mAlongCamera) {
    const CVector3f direction = velocity.AsNormalizedOrZero();
    velocity = direction * CVector3f::Dot(state.mTransform.GetColumn(2), velocity);
  }
  mValue = velocity.Magnitude();}

float CTargetSpeedCameraDataInput::ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                      const SCameraState& state, float dt) {
  UpdateValue(mgr, camera, state);
  return GetValue();
}

float CTargetSpeedCameraDataInput::GetValue() const { return mValue; }

void CTargetSpeedCameraDataInput::Cleanup(const CStateManager& mgr) {}

TYPEDEF_CLASS_SOURCE(TargetSpeedCameraDataInput, 0xc1f9764f)
TYPEDEF_CLASS_BUILDS(TargetSpeedCameraDataInput, CameraDataInput)
