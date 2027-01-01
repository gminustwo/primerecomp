#include "MetroidPrime/Cameras/Behaviors/CVerticalLeadPositionBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSidescrollerTrackingBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVerticalLeadPositionBehaviorData.hpp"

using namespace NCameraBehaviorHelpers;

CVerticalLeadPositionBehavior::CVerticalLeadPositionBehavior(
    const SLdrVerticalLeadPositionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_VerticalLeadPosition)
, mData(data)
, mTime(0.f)
, mWasOnGround(false)
, mTracking(nullptr) {
  SetScreenRange(mData.mSpline);
}

CVerticalLeadPositionBehavior::~CVerticalLeadPositionBehavior() {}

void CVerticalLeadPositionBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  if (const CCameraBehavior* tracking =
          camera.GetCameraBehaviorByType(NCameraData::kCBT_SidescrollerTracking)) {
    mTracking = static_cast< const CSidescrollerTrackingBehavior* >(tracking);
  }
}

void CVerticalLeadPositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                          SCameraState& state) {
  mTime = 0.f;
  mWasOnGround = false;
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
    mWasOnGround = motion.IsOnGround();
    mTargetHeight = mData.mFollowGround ? motion.GetLowestHeight() : motion.GetPosition().GetY();
  }
  SetPosition(mgr, state);
}

// Up or down, until the target is where the curve has it on the screen.
void CVerticalLeadPositionBehavior::SetPosition(const CStateManager& mgr, SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
  const CVector3f position(motion.GetPosition().GetX(), mTargetHeight, motion.GetPosition().GetZ());
  const CVector3f up = GetUp(state);
  const float offset = GetScreenOffset(mData.mSpline, mTime,
                                       NCameraData::get_verticalscreensize_at_distance(
                                           state.mVerticalFov, GetDepth(state, position)));
  const CVector3f current = GetPosition(state);
  const CVector3f desired = position - up * offset;
  state.mTransform.SetTranslation(current + up * CVector3f::Dot(up, desired - current));
}

void CVerticalLeadPositionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                              const CGameCamera& camera, SCameraState& state) {
  mTime = 0.f;
  mWasOnGround = false;
  AdjustOffsetForNewTarget(mgr, from.GetState(), state.mWatchedObject);
  SetPosition(mgr, state);
}

// The time that keeps the camera where it is.
void CVerticalLeadPositionBehavior::AdjustOffsetForNewTarget(const CStateManager& mgr,
                                                             const SCameraState& state,
                                                             TUniqueId id) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, id);
  if (target == nullptr) {
    return;
  }
  const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
  mWasOnGround = motion.IsOnGround();
  mTargetHeight = mData.mFollowGround ? motion.GetLowestHeight() : motion.GetPosition().GetY();
  const CVector3f up = GetUp(state);
  const CVector3f forward = GetForward(state);
  CVector3f position = motion.GetPosition() - motion.GetDisplacement(NCameraTarget::kIPM_Yes);
  position.SetY(CMath::FastMin(motion.GetLowestHeight(), position.GetY()));
  const CVector3f offset = NCameraState::get_desired_position(state) - position;
  const float size = NCameraData::get_verticalscreensize_at_distance(
      state.mVerticalFov, CVector3f::Dot(forward, offset));
  SetTimeForScreenPosition(mData.mSpline, CVector3f::Dot(up, offset) / size + 0.5f, mTime);
}

void CVerticalLeadPositionBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                           SCameraState& state) {
  UpdateScreenPositionFactor(mgr, state);
  SetPosition(mgr, state);
}

// The time goes on with the target's way up, without what carries it: that of its ground, or its
// own where that does not count.
void CVerticalLeadPositionBehavior::UpdateScreenPositionFactor(CStateManager& mgr,
                                                               const SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  bool isNewTarget = false;
  if (mTracking != nullptr && mTracking->HasWatchedObjectChanged()) {
    AdjustOffsetForNewTarget(mgr, state, state.mWatchedObject);
    isNewTarget = true;
  }
  const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
  const CVector3f& displacement = motion.GetDisplacement(NCameraTarget::kIPM_Yes);
  const float moved =
      CVector3f::Dot(GetUp(state), displacement - motion.GetPlatformDisplacement());
  const bool isOnGround = motion.IsOnGround() && (!mData.mSkipLandingFrame || mWasOnGround);
  float change = moved;
  bool followsOthers = true;
  if (mData.mFollowGround) {
    if (isOnGround) {
      change = motion.GetGroundHeightChange();
    } else {
      followsOthers = false;
      if (moved > 0.f ? !mData.mFollowRise
                      : motion.GetGroundHeight() <= motion.GetPosition().GetY()) {
        change = 0.f;
      }
    }
    mWasOnGround = motion.IsOnGround();
    mTargetHeight = motion.GetLowestHeight();
  } else {
    mTargetHeight = motion.GetPosition().GetY();
  }
  if (mData.mReturnToNeutral && (!mData.mFollowGround || isOnGround) &&
      IsNeutral(displacement, moved, mData.mNeutralAngle)) {
    ReturnToNeutral(mData.mSpline, mData.mNeutralPosition, mTime, displacement, change);
  }
  if (mTracking != nullptr && followsOthers && !isNewTarget &&
      mTracking->GetMultiplayerInfo().HasOtherTargets()) {
    FollowOthers(mData.mSpline, mTracking->GetMultiplayerInfo().GetHeightOffset(),
                 mTracking->GetMultiplayerInfo().GetLastHeightOffset(), change);
  }
  AdvanceTime(mData.mSpline, change, mTime);
}
