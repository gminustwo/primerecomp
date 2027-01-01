#include "MetroidPrime/Cameras/Behaviors/CHorizontalLeadPositionBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSidescrollerTrackingBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHorizontalLeadPositionBehaviorData.hpp"

using namespace NCameraBehaviorHelpers;

CHorizontalLeadPositionBehavior::CHorizontalLeadPositionBehavior(
    const SLdrHorizontalLeadPositionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_HorizontalLeadPosition)
, mData(data)
, mTime(0.f)
, x1c_(false)
, mTracking(nullptr) {
  SetScreenRange(mData.mSpline);
}

CHorizontalLeadPositionBehavior::~CHorizontalLeadPositionBehavior() {}

void CHorizontalLeadPositionBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  if (const CCameraBehavior* tracking =
          camera.GetCameraBehaviorByType(NCameraData::kCBT_SidescrollerTracking)) {
    mTracking = static_cast< const CSidescrollerTrackingBehavior* >(tracking);
  }
}

void CHorizontalLeadPositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                            SCameraState& state) {
  mTime = 0.f;
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    x1c_ = false;
    SetPosition(mgr, state, target->GetLookAtPosition(mgr, camera));
  }
}

// To the side, until the position is where the curve has it on the screen.
void CHorizontalLeadPositionBehavior::SetPosition(const CStateManager& mgr, SCameraState& state,
                                                  const CVector3f& position) {
  const CVector3f right = GetRight(state);
  const float offset =
      GetScreenOffset(mData.mSpline, mTime,
                      NCameraData::get_horizontalscreensize_at_distance(
                          mgr, state.mVerticalFov, GetDepth(state, position)));
  const CVector3f current = GetPosition(state);
  const CVector3f desired = position - right * offset;
  state.mTransform.SetTranslation(current + right * CVector3f::Dot(right, desired - current));
}

void CHorizontalLeadPositionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                const CGameCamera& camera, SCameraState& state) {
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
    const CVector3f position =
        motion.GetPosition() - motion.GetDisplacement(NCameraTarget::kIPM_Yes);
    AdjustOffsetForNewTarget(mgr, from.GetState(), position);
    SetPosition(mgr, state, position);
    x1c_ = false;
  }
}

// The time that keeps the camera where it is.
void CHorizontalLeadPositionBehavior::AdjustOffsetForNewTarget(const CStateManager& mgr,
                                                               const SCameraState& state,
                                                               const CVector3f& position) {
  const CVector3f right = GetRight(state);
  const CVector3f forward = GetForward(state);
  const CVector3f offset = position - NCameraState::get_desired_position(state);
  const float size = NCameraData::get_horizontalscreensize_at_distance(
      mgr, state.mVerticalFov, CVector3f::Dot(forward, offset));
  SetTimeForScreenPosition(mData.mSpline, CVector3f::Dot(right, offset) / size + 0.5f, mTime);
}

void CHorizontalLeadPositionBehavior::Update(CStateManager& mgr, float dt,
                                             const CGameCamera& camera, SCameraState& state) {
  UpdateRightFacingFactor(mgr, state);
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    SetPosition(mgr, state, target->GetLookAtPosition(mgr, camera));
  }
}

// The time goes on with the target's way to the right and back with its way to the left, each only
// while it faces there.
void CHorizontalLeadPositionBehavior::UpdateRightFacingFactor(CStateManager& mgr,
                                                              const SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
  x1c_ = false;
  bool isNewTarget = false;
  if (mTracking != nullptr && mTracking->HasWatchedObjectChanged()) {
    AdjustOffsetForNewTarget(
        mgr, state, motion.GetPosition() - motion.GetDisplacement(NCameraTarget::kIPM_Yes));
    isNewTarget = true;
  }
  const CVector3f right = GetRight(state);
  const float facing = CVector3f::Dot(right, target->GetTransform(mgr).GetColumn(2));
  const CVector3f& displacement = motion.GetDisplacement(NCameraTarget::kIPM_Yes);
  const float moved = CVector3f::Dot(right, displacement);
  float change = facing >= 0.f ? CMath::FastMax(0.f, moved) : CMath::FastMin(0.f, moved);
  if (mData.mReturnToNeutral && (!mData.mReturnOnlyOnGround || motion.IsOnGround()) &&
      IsNeutral(displacement, moved, mData.mNeutralAngle)) {
    ReturnToNeutral(mData.mSpline, mData.mNeutralPosition, mTime, displacement, change);
  }
  if (mTracking != nullptr && !isNewTarget && mTracking->GetMultiplayerInfo().HasOtherTargets()) {
    FollowOthers(mData.mSpline, mTracking->GetMultiplayerInfo().GetSideOffset(),
                 mTracking->GetMultiplayerInfo().GetLastSideOffset(), change);
  }
  AdvanceTime(mData.mSpline, change, mTime);
}
