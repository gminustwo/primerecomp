#include "MetroidPrime/Typedefs/CameraDataInput/CTargetBoundingBoxSizeCameraDataInput.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSidescrollerTrackingBehavior.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"

CTargetBoundingBoxSizeCameraDataInput::CTargetBoundingBoxSizeCameraDataInput(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraDataInput(properties)
, mValue(0.f) {}

CTargetBoundingBoxSizeCameraDataInput::~CTargetBoundingBoxSizeCameraDataInput() {}

void CTargetBoundingBoxSizeCameraDataInput::Initialize(const CStateManager& mgr, const CGameCamera& camera) {}

float CTargetBoundingBoxSizeCameraDataInput::ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                    const SCameraState& state) {
  mValue = 0.f;
  UpdateValue(mgr, camera);
  return GetValue();
}

void CTargetBoundingBoxSizeCameraDataInput::UpdateValue(const CStateManager& mgr,
                                                        const CGameCamera& camera) {
  const CSidescrollerTrackingBehavior* tracking =
      static_cast< const CSidescrollerTrackingBehavior* >(
          camera.GetCameraBehaviorByType(NCameraData::kCBT_SidescrollerTracking));
  if (tracking == nullptr || !tracking->GetMultiplayerInfo().HasOtherTargets()) {
    return;
  }
  const SLdrTargetBoundingBoxSizeCameraDataInput& data = GetData();
  const CAABox& bounds = tracking->GetMultiplayerInfo().GetBounds();
  float size = 0.f;
  if (data.mUseWidth) {
    size = CMath::FastMax(0.f, bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX());
  }
  if (data.mUseHeight) {
    float height = bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
    if (data.mScaleByAspectRatio) {
      height *= mgr.DisplayManager()->GetAspectRatio();
    }
    size = CMath::FastMax(size, height);
  }
  mValue = size;
}

float CTargetBoundingBoxSizeCameraDataInput::ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                      const SCameraState& state, float dt) {
  UpdateValue(mgr, camera);
  return GetValue();
}

float CTargetBoundingBoxSizeCameraDataInput::GetValue() const { return mValue; }

void CTargetBoundingBoxSizeCameraDataInput::Cleanup(const CStateManager& mgr) {}

TYPEDEF_CLASS_SOURCE(TargetBoundingBoxSizeCameraDataInput, 0x8633a644)
TYPEDEF_CLASS_BUILDS(TargetBoundingBoxSizeCameraDataInput, CameraDataInput)
