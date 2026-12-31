#include "MetroidPrime/Cameras/NCameraDataInput.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSidescrollerTrackingBehavior.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"

namespace NCameraDataInput {

float get_displacement(const CStateManager& mgr, const SCameraState& state,
                       const CVector3f& offset, EDisplacementType type) {
  switch (type) {
  case kDT_Distance:
    return offset.Magnitude();
  case kDT_WorldUp:
    return CVector3f::Dot(CVector3f::skUpVector, offset);
  case kDT_WorldRight:
    return CVector3f::Dot(CVector3f::skRightVector, offset);
  case kDT_WorldForward:
    return CVector3f::Dot(CVector3f::skForwardVector, offset);
  case kDT_CameraUp:
    return CVector3f::Dot(state.mTransform.GetColumn(1), offset);
  case kDT_CameraRight:
    return CVector3f::Dot(-state.mTransform.GetColumn(0), offset);
  case kDT_CameraForward:
    return CVector3f::Dot(state.mTransform.GetColumn(2), offset);
  default:
    return 0.f;
  }
}

rstl::optional_object< CVector3f > get_position(const CStateManager& mgr,
                                                const CGameCamera& camera,
                                                const SCameraState& state, EPositionType type) {
  rstl::optional_object< CVector3f > result;
  switch (type) {
  case kPT_Origin:
    result = CVector3f(0.f, 0.f, 0.f);
    break;
  case kPT_CameraHint: {
    const CGameObjectComponent* hint =
        mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId());
    if (hint != nullptr && hint->EntityGOC() != nullptr) {
      result = hint->EntityGOC()->Placement().mTranslation;
    }
    break;
  }
  case kPT_LinkedObject: {
    const CGameObjectComponent* object = mgr.GetObjectManager().GetComponentById(
        camera.GetCameraObjectId(NCameraData::kCLO_First));
    if (object != nullptr && object->EntityGOC() != nullptr) {
      result = object->EntityGOC()->Placement().mTranslation;
    }
    break;
  }
  case kPT_LookAtTarget: {
    const CSidescrollerTrackingBehavior* tracking =
        static_cast< const CSidescrollerTrackingBehavior* >(
            camera.GetCameraBehaviorByType(NCameraData::kCBT_SidescrollerTracking));
    if (tracking != nullptr) {
      if (tracking->GetMultiplayerInfo().HasOtherTargets()) {
        result = tracking->GetMultiplayerInfo().GetBounds().GetCenterPoint();
      } else if (const ICameraTargetGOC* target =
                     CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
        result = target->GetLookAtPosition(mgr, camera);
      }
    }
    break;
  }
  }
  return result;
}

} // namespace NCameraDataInput
