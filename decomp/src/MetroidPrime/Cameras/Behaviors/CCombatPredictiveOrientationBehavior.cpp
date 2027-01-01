#include "MetroidPrime/Cameras/Behaviors/CCombatPredictiveOrientationBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraBehaviorUtils.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCombatPredictiveOrientationBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

using namespace NCameraBehaviorHelpers;

CCombatPredictiveOrientationBehavior::CCombatPredictiveOrientationBehavior(
    const SLdrCombatPredictiveOrientationBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_CombatPredictiveOrientation)
, mData(data)
, mWatchedObject(kInvalidUniqueId)
, mOffset(0.f, 0.f, 0.f)
, mLookAt(0.f, 0.f, 0.f)
, mConvergence(nullptr)
, mCombatLookAt(data.mSigma)
, mProximity(data.mMinTargetDistance, data.mMaxTargetDistance) {
  mConvergence.reset(LdrToConvergence(data.mMotionPredictiveData->mConvergence));
}

CCombatPredictiveOrientationBehavior::~CCombatPredictiveOrientationBehavior() {}

void CCombatPredictiveOrientationBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                                 SCameraState& state) {
  UpdateWatchedObject(mgr, camera, mWatchedObject);
  const SLdrMotionPredictiveOrientationBehaviorData& data = *mData.mMotionPredictiveData;
  mConvergence->ResetToValue(0.f);
  const TUniqueId watched =
      mWatchedObject == kInvalidUniqueId ? state.mWatchedObject : mWatchedObject;
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, watched);
  if (target != nullptr) {
    mOffset = GetDesiredLookAtOffset(*target, GetPlatformMotion(camera));
    mLookAt = NCameraTarget::get_target_look_at(mgr, camera, watched,
                                                NCameraTarget::ELookAtType(data.mLookAtType));
    mCombatLookAt.ResetToValue(mLookAt);
    NCameraState::set_look_at_position(mLookAt + mOffset, state, CVector3f::skUpVector);
  }
}

void CCombatPredictiveOrientationBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                     const CGameCamera& camera,
                                                     SCameraState& state) {
  CVector3f lookAt;
  if (!GetNextLookAt(from, lookAt)) {
    Reset(mgr, camera, state);
    return;
  }
  UpdateWatchedObject(mgr, camera, mWatchedObject);
  mConvergence->ResetToValue(0.f);
  const TUniqueId watched =
      mWatchedObject == kInvalidUniqueId ? state.mWatchedObject : mWatchedObject;
  if (CGameCamera::GetWatchedObjectById(mgr, watched) != nullptr) {
    mLookAt = NCameraTarget::get_target_look_at(
        mgr, camera, watched,
        NCameraTarget::ELookAtType(mData.mMotionPredictiveData->mLookAtType));
    mCombatLookAt.ResetToValue(mLookAt);
    mOffset = lookAt - mLookAt;
    NCameraState::set_look_at_position(lookAt, state, CVector3f::skUpVector);
  }
}

// Among enemies it looks at the middle of them instead of ahead.
void CCombatPredictiveOrientationBehavior::Update(CStateManager& mgr, float dt,
                                                  const CGameCamera& camera, SCameraState& state) {
  const TUniqueId watched =
      mWatchedObject == kInvalidUniqueId ? state.mWatchedObject : mWatchedObject;
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, watched);
  if (target == nullptr) {
    return;
  }
  const NCameraTarget::EIncludePlatformMotion platform = GetPlatformMotion(camera);
  const CVector3f targetLookAt = target->GetLookAtPosition(mgr, camera);
  CVector3f position = GetPosition(state);
  if (platform == NCameraTarget::kIPM_No) {
    position = target->GetTargetMotion().GetPlatformDisplacement() + position;
  }
  rstl::vector< CVector4f > targets;
  mProximity.UpdateProximityData(mgr, targetLookAt, mData.mTargetTypes, targets);
  if (targets.size() >= mData.mTargetCount) {
    state.mTargetInCombat = true;
  }
  const SLdrMotionPredictiveOrientationBehaviorData& data = *mData.mMotionPredictiveData;
  mLookAt = NCameraTarget::get_target_look_at(mgr, camera, watched,
                                              NCameraTarget::ELookAtType(data.mLookAtType));
  const CVector3f desired =
      state.mTargetInCombat
          ? GetDesiredCombatOffset(mgr, targets, position, targetLookAt, state)
          : GetDesiredLookAtOffset(*target, platform);
  CVector3f direction = desired - mOffset;
  mConvergence->SetValue(direction.IsNormalizable() ? direction.NormalizeWithMagnitude() : 0.f);
  float left;
  if (state.mTargetInCombat) {
    left = mConvergence->Update(dt);
  } else {
    const float speed = data.mConvergenceSpeedSpline.EvaluateAt(
        target->GetTargetMotion().GetLateralSpeed(platform), nullptr);
    left = mConvergence->Update(speed * dt);
    mCombatLookAt.ResetToValue(mLookAt);
  }
  mOffset = desired - direction * left;
  state.mDesiredLookAtPosition = mOffset + mLookAt;
  NCameraState::set_translation_adjust_for_look_at(position, state, CVector3f::skUpVector);
}

CVector3f CCombatPredictiveOrientationBehavior::GetDesiredLookAtOffset(
    const ICameraTargetGOC& target, NCameraTarget::EIncludePlatformMotion platform) const {
  return GetLookAhead(*mData.mMotionPredictiveData, target, platform);
}

CVector3f CCombatPredictiveOrientationBehavior::GetDesiredCombatOffset(
    const CStateManager& mgr, rstl::vector< CVector4f >& targets, const CVector3f& cameraPosition,
    const CVector3f& lookAt, const SCameraState& state) {
  if (targets.size() < mData.mTargetCount) {
    return CVector3f::skZeroVector;
  }
  mProximity.ComputePriority(mgr, targets, 3, cameraPosition, lookAt, state);
  mCombatLookAt.SetTarget(NCameraBehaviorUtils::get_target_position_from_priorities(
      targets, lookAt, mData.mTargetCount));
  CVector3f offset = mCombatLookAt.Update() - lookAt;
  const float distance = offset.NormalizeWithMagnitude();
  return offset * CMath::FastMin(mData.mMaxOffset, distance * 0.5f);
}
