#include "MetroidPrime/Cameras/Behaviors/CCameraTargetOrientationBehavior.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraTargetOrientationBehaviorData.hpp"

CCameraTargetOrientationBehavior::CCameraTargetOrientationBehavior(
    const SLdrCameraTargetOrientationBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_CameraTargetOrientation)
, mData(data)
, mTargetId(kInvalidUniqueId) {}

CCameraTargetOrientationBehavior::~CCameraTargetOrientationBehavior() {}

void CCameraTargetOrientationBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                             SCameraState& state) {
  if (const CCameraHintGOC* hint = CCameraHintGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId()))) {
    mTargetId = hint->GetComparisonObject(mgr, CCameraHintGOC::kCO_Orientation);
  }
  UpdateOrientation(mgr, camera, state);
}

void CCameraTargetOrientationBehavior::UpdateOrientation(CStateManager& mgr,
                                                         const CGameCamera& camera,
                                                         SCameraState& state) {
  const TUniqueId id = mTargetId != kInvalidUniqueId ? mTargetId : state.mWatchedObject;
  const ICameraTargetGOC* target =
      ICameraTargetGOC::CastInterface(mgr.GetObjectManager().GetComponentById(id));
  CVector3f position = NCameraTarget::get_target_look_at(
      mgr, camera, id, NCameraTarget::ELookAtType(mData.mLookAtOrientation.mLookAtType));
  if (mData.mOffset.GetX() != 0.f || mData.mOffset.GetY() != 0.f || mData.mOffset.GetZ() != 0.f) {
    if (!mData.mLocalOffset) {
      position = position + mData.mOffset;
    } else if (target != nullptr) {
      position = position + target->GetTransform(mgr).Rotate(mData.mOffset);
    }
  }
  const CVector3f up = target != nullptr && mData.mUseTargetUp
                           ? target->GetTransform(mgr).GetColumn(1)
                           : CVector3f::skUpVector;
  NCameraState::set_look_at_position(position, state, up);
}

void CCameraTargetOrientationBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                 const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CCameraTargetOrientationBehavior::Update(CStateManager& mgr, float dt,
                                              const CGameCamera& camera, SCameraState& state) {
  UpdateOrientation(mgr, camera, state);
}
