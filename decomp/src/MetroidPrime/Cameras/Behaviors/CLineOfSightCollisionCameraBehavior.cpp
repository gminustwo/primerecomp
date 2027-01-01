#include "MetroidPrime/Cameras/Behaviors/CLineOfSightCollisionCameraBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLineOfSightCollisionBehaviorData.hpp"

CLineOfSightCollisionCameraBehavior::CLineOfSightCollisionCameraBehavior(
    const SLdrLineOfSightCollisionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_LineOfSightCollision)
, mData(data)
, mFilter(CIncludeCollisionFilter(CCollisionFilterList(0x4000)),
          CExcludeCollisionFilter(CCollisionFilterList(1))) {}

CLineOfSightCollisionCameraBehavior::~CLineOfSightCollisionCameraBehavior() {}

void CLineOfSightCollisionCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                                SCameraState& state) {
  CVector3f position;
  if (TryGetLineOfSightPosition(mgr, camera, state, mData.mRadius, mFilter,
                                NCameraTarget::ELookAtType(mData.mLookAtType), mData.mOffset,
                                position)) {
    NCameraState::set_translation_adjust_for_look_at(position, state, CVector3f::skUpVector);
    state.mLineOfSightBlocked = true;
    mTimeLeft = 0.f;
  } else {
    state.mLineOfSightBlocked = false;
    mTimeLeft = mData.mDelay;
  }
}

// From the target toward the camera: whether something is in the way, and where that is.
bool CLineOfSightCollisionCameraBehavior::TryGetLineOfSightPosition(
    CStateManager& mgr, const CGameCamera& camera, const SCameraState& state, float radius,
    const ICollisionFilter& filter, NCameraTarget::ELookAtType lookAtType, const CVector3f& offset,
    CVector3f& position) {
  const CVector3f eye = state.mTransform.GetColumn(3);
  CVector3f direction = state.mTransform.GetColumn(2);
  float length = 10.f;
  if (state.mDesiredLookAtPosition.valid()) {
    const CVector3f toLookAt = *state.mDesiredLookAtPosition - eye;
    if (toLookAt.IsNormalizable()) {
      length = toLookAt.Magnitude();
    }
  }
  if (CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject) != nullptr) {
    const CVector3f toTarget =
        state.mTransform.Rotate(offset) +
        NCameraTarget::get_target_look_at(mgr, camera, state.mWatchedObject, lookAtType) - eye;
    if (toTarget.IsNormalizable()) {
      length = CMath::FastMin(length, CVector3f::Dot(direction, toTarget));
      direction = toTarget.AsNormalized();
    }
  }
  float distance = CMath::FastMax(state.mClipNear, length - state.mClipNear);
  // The game never registers its destructor.
  [[clang::no_destroy]] static const CExcludeCollisionFilter kMaterialFilter(CCollisionFilterList(4));
  const CVector3f start = eye + direction * distance;
  const bool blocked = NPhysicsCollision::GetSweptCollision_Boolean(
      *mgr.PhysicsWorld(), CSphere(start, radius), filter, kMaterialFilter,
      CUnitVector3f(-direction.GetX(), -direction.GetY(), -direction.GetZ()), distance);
  if (blocked) {
    position = start - direction * distance;
  }
  return blocked;
}

void CLineOfSightCollisionCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                    const CGameCamera& camera,
                                                    SCameraState& state) {
  Reset(mgr, camera, state);
}

void CLineOfSightCollisionCameraBehavior::Update(CStateManager& mgr, float dt,
                                                 const CGameCamera& camera, SCameraState& state) {
  CVector3f position;
  if (TryGetLineOfSightPosition(mgr, camera, state, mData.mRadius, mFilter,
                                NCameraTarget::ELookAtType(mData.mLookAtType), mData.mOffset,
                                position)) {
    mTimeLeft -= dt;
    if (mTimeLeft <= 0.f) {
      NCameraState::set_translation_adjust_for_look_at(position, state, CVector3f::skUpVector);
      mTimeLeft = 0.f;
    }
    state.mLineOfSightBlocked = true;
  } else {
    mTimeLeft = mData.mDelay;
    state.mLineOfSightBlocked = false;
  }
}
