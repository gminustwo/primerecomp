#include "MetroidPrime/Cameras/Behaviors/CMotionPredictiveOrientationBehavior.hpp"

#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMotionPredictiveOrientationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

using namespace NCameraBehaviorHelpers;

CMotionPredictiveOrientationBehavior::CMotionPredictiveOrientationBehavior(
    const SLdrMotionPredictiveOrientationBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_MotionPredictiveOrientation)
, mData(data)
, mWatchedObject(kInvalidUniqueId)
, mOffset(0.f, 0.f, 0.f)
, mLookAt(0.f, 0.f, 0.f)
, mConvergence(LdrToConvergence(data.mConvergence)) {}

CMotionPredictiveOrientationBehavior::~CMotionPredictiveOrientationBehavior() {}

void CMotionPredictiveOrientationBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                                 SCameraState& state) {
  UpdateWatchedObject(mgr, camera, mWatchedObject);
  mConvergence->ResetToValue(0.f);
  mConvergence->SetTarget(0.f);
  const TUniqueId watched =
      mWatchedObject == kInvalidUniqueId ? state.mWatchedObject : mWatchedObject;
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, watched);
  if (target != nullptr) {
    mOffset = GetDesiredLookAtOffset(*target, GetPlatformMotion(camera));
    mLookAt = NCameraTarget::get_target_look_at(mgr, camera, watched,
                                                NCameraTarget::ELookAtType(mData.mLookAtType));
    NCameraState::set_look_at_position(mLookAt + mOffset, state, CVector3f::skUpVector);
  }
}

void CMotionPredictiveOrientationBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                     const CGameCamera& camera,
                                                     SCameraState& state) {
  CVector3f lookAt;
  if (!GetNextLookAt(from, lookAt)) {
    Reset(mgr, camera, state);
    return;
  }
  UpdateWatchedObject(mgr, camera, mWatchedObject);
  mConvergence->ResetToValue(0.f);
  mConvergence->SetTarget(0.f);
  const TUniqueId watched =
      mWatchedObject == kInvalidUniqueId ? state.mWatchedObject : mWatchedObject;
  if (CGameCamera::GetWatchedObjectById(mgr, watched) != nullptr) {
    mLookAt = NCameraTarget::get_target_look_at(mgr, camera, watched,
                                                NCameraTarget::ELookAtType(mData.mLookAtType));
    mOffset = lookAt - mLookAt;
    NCameraState::set_look_at_position(lookAt, state, CVector3f::skUpVector);
  }
}

void CMotionPredictiveOrientationBehavior::Update(CStateManager& mgr, float dt,
                                                  const CGameCamera& camera, SCameraState& state) {
  const TUniqueId watched =
      mWatchedObject == kInvalidUniqueId ? state.mWatchedObject : mWatchedObject;
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, watched);
  if (target == nullptr) {
    return;
  }
  const NCameraTarget::EIncludePlatformMotion platform = GetPlatformMotion(camera);
  const CVector3f desired = GetDesiredLookAtOffset(*target, platform);
  CVector3f direction = desired - mOffset;
  mConvergence->SetValue(direction.IsNormalizable() ? direction.NormalizeWithMagnitude() : 0.f);
  const float speed = mData.mConvergenceSpeedSpline.EvaluateAt(
      target->GetTargetMotion().GetLateralSpeed(platform), nullptr);
  const float left = mConvergence->Update(speed * dt);
  mOffset = desired - direction * left;
  mLookAt = NCameraTarget::get_target_look_at(mgr, camera, watched,
                                              NCameraTarget::ELookAtType(mData.mLookAtType));
  state.mDesiredLookAtPosition = mOffset + mLookAt;
  CVector3f position = GetPosition(state);
  if (platform == NCameraTarget::kIPM_No) {
    position = target->GetTargetMotion().GetPlatformDisplacement() + position;
  }
  NCameraState::set_translation_adjust_for_look_at(position, state, CVector3f::skUpVector);
}

CVector3f CMotionPredictiveOrientationBehavior::GetDesiredLookAtOffset(
    const ICameraTargetGOC& target, NCameraTarget::EIncludePlatformMotion platform) const {
  return GetLookAhead(mData, target, platform);
}

CVector3f CMotionPredictiveOrientationBehavior::GetLastLookAtPosition() const {
  return mLookAt + mOffset;
}
