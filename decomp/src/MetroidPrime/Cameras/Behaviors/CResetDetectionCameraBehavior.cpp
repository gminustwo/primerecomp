#include "MetroidPrime/Cameras/Behaviors/CResetDetectionCameraBehavior.hpp"

#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrResetDetectionCameraBehaviorData.hpp"

CResetDetectionCameraBehavior::CResetDetectionCameraBehavior(
    const SLdrResetDetectionCameraBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_ResetDetection)
, mData(data)
, mWatchedObject(kInvalidUniqueId) {}

CResetDetectionCameraBehavior::~CResetDetectionCameraBehavior() {}

void CResetDetectionCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                          SCameraState& state) {
  mWatchedObject = state.mWatchedObject;
}

void CResetDetectionCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                              const CGameCamera& camera, SCameraState& state) {
  mWatchedObject = state.mWatchedObject;
}

void CResetDetectionCameraBehavior::Update(CStateManager& mgr, float dt,
                                           const CGameCamera& camera, SCameraState& state) {
  if (mWatchedObject == state.mWatchedObject) {
    return;
  }
  mWatchedObject = state.mWatchedObject;
  if (!mData.mDetectNewTarget) {
    return;
  }
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  bool offScreen = false;
  if (mData.mCheckOnScreen) {
    const rstl::optional_object< CAABox > bounds = target->GetBounds(mgr);
    offScreen = bounds.valid() && !NEntityUtils::IsBoxOnScreen(mgr, *bounds);
  }
  if (!offScreen) {
    // Where the camera would be if it went on as in the last frame.
    const CVector3f& position = camera.GetPlacement().mTranslation;
    const CVector3f next =
        position + (position - camera.GetPreviousState().mTransform.GetColumn(3));
    const CVector3f offset = next - state.mTransform.GetColumn(3);
    if (!(CVector3f::Dot(offset, offset) > mData.mDistance * mData.mDistance)) {
      return;
    }
  }
  state.mNeedsReset = true;
}
