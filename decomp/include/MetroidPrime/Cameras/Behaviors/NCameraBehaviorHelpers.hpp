#pragma once

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSidescrollerTrackingBehavior.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraBuilder.hpp"
#include "MetroidPrime/Cameras/SCameraState.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreeLookDeactivateData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMotionPredictiveOrientationBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

// What several behaviors do alike. The game has it inlined everywhere; the names are guesses.
namespace NCameraBehaviorHelpers {

using NCameraBuilder::TBehaviors;

inline CVector3f GetPosition(const SCameraState& state) { return state.mTransform.GetColumn(3); }
inline CVector3f GetRight(const SCameraState& state) { return -state.mTransform.GetColumn(0); }
inline CVector3f GetUp(const SCameraState& state) { return state.mTransform.GetColumn(1); }
inline CVector3f GetForward(const SCameraState& state) { return state.mTransform.GetColumn(2); }

inline NCameraTarget::EIncludePlatformMotion GetPlatformMotion(const CGameCamera& camera) {
  return NCameraTarget::EIncludePlatformMotion(camera.GetFlags().mIncludePlatformMotion);
}

// From one direction to another, seen from above.
inline CRelAngle GetTurn(const CVector2f& from, const CVector2f& to) {
  const float angle = CVector2f::GetAngleDiff(from, to);
  return CRelAngle::FromRadians(CMath::FastFSel(
      from.GetX() * to.GetY() - from.GetY() * to.GetX(), angle, -angle));
}

inline float GetDepth(const SCameraState& state, const CVector3f& position) {
  return CVector3f::Dot(GetForward(state), position - GetPosition(state));
}

// Behaviors made from a property that holds the data of one.
inline void BuildBehaviors(const rstl::rc_ptr< STypedefInterfaceProperties >& data,
                           TBehaviors& behaviors) {
  NCameraBuilder::build_camera_behaviors(
      TSLdrVector< rstl::rc_ptr< SLdrICameraBehaviorData > >(
          1, reinterpret_cast< const rstl::rc_ptr< SLdrICameraBehaviorData >& >(data)),
      behaviors);
}

inline void InitializeBehaviors(TBehaviors& behaviors, CStateManager& mgr,
                                const CGameCamera& camera) {
  for (TBehaviors::iterator it = behaviors.begin(); it != behaviors.end(); ++it) {
    (*it)->Initialize(mgr, camera);
  }
}

// A motion without its parts along the axes that the data names.
template < typename Data >
inline CVector3f RestrictMotion(const Data& data, const SCameraState& state, const CVector3f& from,
                                const CVector3f& to) {
  const CVector3f moved = to - from;
  CVector3f result = to;
  if (data.mRestrictForward) {
    const CVector3f forward =
        data.mUseCameraSpace ? GetForward(state) : CVector3f::skForwardVector;
    result = result - forward * CVector3f::Dot(moved, forward);
  }
  if (data.mRestrictSide) {
    const CVector3f right = data.mUseCameraSpace ? GetRight(state) : CVector3f(-1.f, 0.f, 0.f);
    result = result - right * CVector3f::Dot(moved, right);
  }
  if (data.mRestrictUp) {
    const CVector3f up = data.mUseCameraSpace ? GetUp(state) : CVector3f::skUpVector;
    result = result - up * CVector3f::Dot(moved, up);
  }
  return result;
}

// Whether the camera looks where its target goes, seen from above, or just the other way.
inline bool LooksWhereTargetGoes(const SLdrFreeLookDeactivateData& data, const SCameraState& state,
                                 const CGameCamera& camera, const ICameraTargetGOC& target) {
  if (!(data.mAngle > 0.f)) {
    return false;
  }
  CVector3f forward = GetForward(state);
  forward = forward - CVector3f::skUpVector * CVector3f::Dot(forward, CVector3f::skUpVector);
  const NCameraTarget::EIncludePlatformMotion platform =
      camera.GetFlags().mIncludePlatformMotion ? NCameraTarget::kIPM_Yes : NCameraTarget::kIPM_No;
  const CVector3f& direction = target.GetTargetMotion().GetLateralDirection(platform);
  const CRelAngle angle = CRelAngle::FromDegrees(data.mAngle);
  return CVector3f::IsAngleBetweenLessThan(forward, direction, angle) ||
         (data.mCheckBothWays && CVector3f::IsAngleBetweenLessThan(-forward, direction, angle));
}

// ---- Looking ahead of a target.

// Whom the camera hint wants it to look at, instead of the camera's own.
inline void UpdateWatchedObject(const CStateManager& mgr, const CGameCamera& camera,
                                TUniqueId& watched) {
  const CCameraHintGOC* hint = CCameraHintGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId()));
  if (hint != nullptr) {
    watched = hint->GetComparisonObject(mgr, CCameraHintGOC::kCO_Orientation);
  }
}

// How far from the target, for its speed and turn.
inline CVector3f GetLookAhead(const SLdrMotionPredictiveOrientationBehaviorData& data,
                              const ICameraTargetGOC& target,
                              NCameraTarget::EIncludePlatformMotion platform) {
  const NCameraTarget::CTargetMotion& motion = target.GetTargetMotion();
  CVector3f offset = NCameraTarget::get_look_at_offset_at_speed(data.mLookAtOffset,
                                                                motion.GetLateralSpeed(platform));
  if (data.mUseMotionDirection) {
    const CVector3f direction = target.GetTargetMotion().GetLateralDirection(platform);
    offset = CTransform4f::FromColumns(-CVector3f::Cross(direction, CVector3f::skUpVector),
                                       CVector3f::skUpVector, direction, CVector3f::skZeroVector)
                 .Rotate(offset);
  }
  return offset *
         data.mTurnSpline.EvaluateAt(__builtin_fabsf(motion.GetLateralTurn(platform)), nullptr);
}

// Where the camera before this one looks now, if it moves on as it did.
inline bool GetNextLookAt(const CGameCamera& from, CVector3f& lookAt) {
  const SCameraState& state = from.GetState();
  const SCameraState& last = from.GetPreviousState();
  if (!state.mFreelook || !state.mDesiredLookAtPosition.valid() ||
      !last.mDesiredLookAtPosition.valid()) {
    return false;
  }
  lookAt = *state.mDesiredLookAtPosition +
           (*state.mDesiredLookAtPosition - *last.mDesiredLookAtPosition);
  return true;
}

// ---- Leading: a curve gives where on the screen the target is, from 0 to 1, for a time that goes
// on as the target moves.

// Its amplitudes, from the start to the end, become the range that has a time.
inline void SetScreenRange(const CMayaSpline& spline) {
  const float first = spline.EvaluateAt(spline.GetMinTime(), nullptr);
  const float last = spline.EvaluateAt(spline.GetMaxTime(), nullptr);
  const_cast< CMayaSpline& >(spline).SetAmplitudeRange(last, first);
}

// How far from the middle of the screen, which is this high or wide, the target is.
inline float GetScreenOffset(const CMayaSpline& spline, float time, float size) {
  return size * 0.5f * ((spline.EvaluateAt(time, nullptr) - 0.5f) * 2.f);
}

inline void SetTimeForScreenPosition(const CMayaSpline& spline, float position, float& time) {
  float solution = 0.f;
  if (spline.FindFirstSolution(position, solution)) {
    time = solution;
  } else if (position < spline.GetMinAmplitude()) {
    time = spline.GetMaxTime();
  } else if (position > spline.GetMaxAmplitude()) {
    time = spline.GetMinTime();
  }
}

// Whether the target mostly moves along the other axis: less than the angle's part along this one.
inline bool IsNeutral(const CVector3f& moved, float along, float angle) {
  const float cosine = CMath::FastCosR(CRelAngle::FromDegrees(angle).AsRadians());
  return !(along * along >= cosine * cosine * moved.MagSquared());
}

// Toward the neutral position, as fast as the target moves.
inline void ReturnToNeutral(const CMayaSpline& spline, float position, float time,
                            const CVector3f& moved, float& change) {
  float solution = 0.f;
  if (spline.FindFirstSolution(position, solution)) {
    const float left = solution - time;
    const float speed = moved.Magnitude();
    const float most = __builtin_fabsf(left);
    change = CMath::Clamp(-most, left >= 0.f ? speed : -speed, most);
  }
}

// With others to frame, as far as the frame needs it.
inline void FollowOthers(const CMayaSpline& spline, float offset, float lastOffset, float& change) {
  if (__builtin_fabsf(offset - lastOffset) < 1e-5f) {
    return;
  }
  const float moved = offset - lastOffset;
  if (__builtin_fabsf(offset) < __builtin_fabsf(lastOffset)) {
    const float range = __builtin_fabsf(spline.GetMaxTime() - spline.GetMinTime());
    change = __builtin_fabsf(offset) <= range ? change + moved : 0.f;
  } else {
    change = moved;
  }
}

inline void AdvanceTime(const CMayaSpline& spline, float change, float& time) {
  time = CMath::Clamp(spline.GetMinTime(), change + time, spline.GetMaxTime());
}

} // namespace NCameraBehaviorHelpers
