#include "MetroidPrime/Cameras/Behaviors/CChaseCameraBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChaseBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"
#include "libm.h"

CChaseCameraBehavior::CChaseCameraBehavior(const SLdrChaseBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_Chase)
, mData(data)
, mRunTime(0.f)
, mHeadingConvergence(LdrToConvergence(data.mHeadingConvergence))
, mDesiredDistance(LdrToConvergence(data.mDesiredDistanceConvergence))
, mDistance(LdrToConvergence(data.mDistanceConvergence))
, mHeight(LdrToConvergence(data.mHeightConvergence))
, mLastLookAtPosition(CVector3f::skZeroVector)
, mHeading(CVector3f::skZeroVector)
, mRecenter(false)
, mHasCombatOffset(data.mExtraCombatDistance > 0.f && data.mCombatHeight > 0.f) {}

CChaseCameraBehavior::~CChaseCameraBehavior() {}

void CChaseCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                 SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  mRunTime = 0.f;
  mLastLookAtPosition =
      target->GetLookAtPositionWithFlags(mgr, ICameraTargetGOC::TLookAtPositionFlags(1));
  if (mRecenter || RecenteredByInput(mgr, camera)) {
    camera.GetArea()->QueueScriptMsg(CScriptMsg::Create(
        CCameraHintGOC::GetPlayResetSoundAction(), camera.GetUniqueId(), camera.GetCameraHintId(),
        rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
  }
  mRecenter = false;
  mDesiredDistance->ResetToValue(mData.mDistance);
  mDistance->ResetToValue(mData.mDistance);
  mHeight->ResetToValue(mData.mHeight);
  mHeadingConvergence->ResetToValue(0.f);
  const CTransform4f& xf = target->GetTransform(mgr);
  CVector3f heading(xf.Get(0, 2), 0.f, xf.Get(2, 2));
  if (heading.IsNormalizable()) {
    heading.Normalize();
  } else {
    heading = CVector3f::skForwardVector;
  }
  NCameraState::set_translation_adjust_for_look_at(
      FindDesiredPosition(mgr, camera, *target, state, mData.mDistance, mData.mHeight, heading),
      state, CVector3f::skUpVector);
  mHeading = heading;
}

bool CChaseCameraBehavior::RecenteredByInput(CStateManager& mgr, const CGameCamera& camera) const {
  const int player = camera.GetPlayerIndex();
  return player != -1 &&
         mgr.GetCommandFrame(player).GetDigitalPressedInput(
             NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_None),
             mgr.GetFinalInput(player), CCommandFrame::kFM_Filtered);
}

// Behind the target, as seen along the heading.
CVector3f CChaseCameraBehavior::FindDesiredPosition(const CStateManager& mgr,
                                                    const CGameCamera& camera,
                                                    const ICameraTargetGOC& target,
                                                    const SCameraState& state, float distance,
                                                    float height, const CVector3f& heading) const {
  const CVector3f targetPosition =
      target.GetLookAtPositionWithFlags(mgr, ICameraTargetGOC::TLookAtPositionFlags(1));
  const CVector3f lookAt =
      state.mDesiredLookAtPosition.valid() ? *state.mDesiredLookAtPosition : targetPosition;
  CVector3f forward = heading;
  if (!heading.IsNormalizable()) {
    forward = camera.GetState().mTransform.GetColumn(2);
  }
  const CTransform4f xf = CTransform4f::LookAt(CVector3f::skZeroVector, forward,
                                               CVector3f::skUpVector, 1.9073486e-6f);
  const float depth = CVector3f::Dot(lookAt - targetPosition, heading) + distance;
  return lookAt + xf.GetRotation() * CVector3f(0.f, height, -depth);
}

void CChaseCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                     const CGameCamera& camera, SCameraState& state) {
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    mRunTime = 0.f;
    mRecenter = false;
    mLastLookAtPosition =
        target->GetLookAtPositionWithFlags(mgr, ICameraTargetGOC::TLookAtPositionFlags(1));
    mDesiredDistance->ResetToValue(mData.mDistance);
    mHeadingConvergence->ResetToValue(0.f);
    const CTransform4f& fromTransform = from.GetPlacement().mTransform;
    CVector3f heading(fromTransform.Get(0, 2), 0.f, fromTransform.Get(2, 2));
    if (heading.IsNormalizable()) {
      heading.Normalize();
    } else {
      const CTransform4f& xf = target->GetTransform(mgr);
      heading = CVector3f(xf.Get(0, 2), 0.f, xf.Get(2, 2));
      if (heading.IsNormalizable()) {
        heading.Normalize();
      } else {
        heading = CVector3f::skForwardVector;
      }
    }
    mHeading = heading;
    float distance;
    if (from.GetState().mFreelook) {
      const CVector3f position = NCameraState::get_desired_position(from.GetState());
      const CVector3f toTarget =
          target->GetLookAtPositionWithFlags(mgr, ICameraTargetGOC::TLookAtPositionFlags(1)) -
          position;
      distance = CMath::Clamp(mData.mDistance, CVector3f::Dot(toTarget, heading),
                              mData.mMaxDistance);
      const float height = CVector3f::Dot(toTarget, CVector3f::skUpVector);
      mHeight->SetTarget(mData.mHeight);
      mHeight->SetValue(-height);
    } else {
      distance = mData.mDistance;
      mHeight->ResetToValue(mData.mHeight);
    }
    mDesiredDistance->ResetToValue(distance);
    NCameraState::set_translation_adjust_for_look_at(
        FindDesiredPosition(mgr, camera, *target, state, distance, mHeight->GetValue(), heading),
        state, CVector3f::skUpVector);
  }
  mRecenter = RecenteredByInput(mgr, camera);
}

void CChaseCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                  SCameraState& state) {
  if (mRecenter) {
    state.mNeedsReset = true;
    return;
  }
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  const NCameraTarget::EIncludePlatformMotion platform =
      NCameraTarget::EIncludePlatformMotion(camera.GetFlags().mIncludePlatformMotion);
  const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
  const CVector3f targetPosition =
      target->GetLookAtPositionWithFlags(mgr, ICameraTargetGOC::TLookAtPositionFlags(1));
  const CVector3f lookAt =
      state.mDesiredLookAtPosition.valid() ? *state.mDesiredLookAtPosition : targetPosition;
  CVector3f current(state.mTransform.Get(0, 2), 0.f, state.mTransform.Get(2, 2));
  if (current.IsNormalizable()) {
    current.Normalize();
  } else {
    current = CVector3f(lookAt.GetX() - state.mTransform.Get(0, 3), 0.f,
                        lookAt.GetZ() - state.mTransform.Get(2, 3));
    if (current.IsNormalizable()) {
      current.Normalize();
    } else {
      current = CVector3f::skForwardVector;
    }
  }
  CVector3f heading = current;
  CVector3f goal = current;
  const CVector3f& direction = motion.GetLateralDirection(platform);
  if (!(direction == CVector3f(0.f, 0.f, 0.f))) {
    goal = direction;
  }
  UpdateHeading(current, goal, *target, dt, heading, platform);

  float distance = mData.mDistance;
  float rate = 1.f;
  if (heading.IsNormalizable()) {
    heading.Normalize();
    if (CVector3f::GetAngleDiff(heading, motion.GetLastLateralDirection(platform)) >=
        CAbsAngle::FromDegrees(mData.mRunAngle).AsRadians()) {
      mRunTime = CMath::FastMin(mRunTime + dt, mData.mRunDelay);
      if (mRunTime >= mData.mRunDelay) {
        const float t =
            mData.mDistanceSpline.EvaluateAt(motion.GetLateralSpeed(platform), nullptr);
        const float wanted = mData.mDistance + t * (mData.mMaxDistance - mData.mDistance);
        distance = CMath::FastMax(mDesiredDistance->GetValue(), wanted);
        rate = mData.mRunRate;
      }
    } else {
      mRunTime = 0.f;
    }
  }
  float height = mData.mHeight;
  if (mHasCombatOffset && state.mTargetInCombat) {
    const float combatDistance = mData.mExtraCombatDistance + mData.mCombatDistance;
    distance = combatDistance > distance ? combatDistance : distance;
    height += mData.mCombatHeight;
  }
  mDesiredDistance->SetTarget(distance);
  mHeight->SetTarget(height);
  distance = mDesiredDistance->Update(rate * dt);
  mDistance->SetValue(
      CVector3f::Dot(mLastLookAtPosition - camera.GetPlacement().mTranslation, mHeading));
  mDistance->SetTarget(distance);
  mLastLookAtPosition = targetPosition;
  mHeading = heading;
  const float depth =
      mDistance->Update(dt) + CVector3f::Dot(lookAt - targetPosition, heading);
  CVector3f position = lookAt - heading * depth;
  if (state.mLineOfSightBlocked) {
    mHeight->SetValue(state.mTransform.Get(1, 3) - targetPosition.GetY());
  } else {
    mHeight->Update(dt);
  }
  position.SetY(targetPosition.GetY() + mHeight->GetValue());
  NCameraState::set_translation_adjust_for_look_at(position, state, CVector3f::skUpVector);
  UpdatePositionForLineOfSight(*target, NCameraState::get_desired_position(camera.GetState()),
                               position, state);
}

// Turns toward where the target goes.
void CChaseCameraBehavior::UpdateHeading(const CVector3f& from, const CVector3f& to,
                                         const ICameraTargetGOC& target, float dt,
                                         CVector3f& heading,
                                         NCameraTarget::EIncludePlatformMotion platform) {
  const float cosine = CMath::Clamp(-1.f, CVector3f::Dot(from, to), 1.f);
  heading = to;
  if (cosine < CGameCamera::skParallelCosine) {
    const NCameraTarget::CTargetMotion& motion = target.GetTargetMotion();
    const CRelAngle angle = CRelAngle::FromRadians(float(acos(double(cosine))));
    mHeadingConvergence->SetValue(angle.AsDegrees());
    const float rate =
        mData.mHeadingSpeedSpline.EvaluateAt(motion.GetLateralSpeed(platform), nullptr) *
        mData.mHeadingAngleSpline.EvaluateAt(__builtin_fabsf(angle.AsDegrees()), nullptr) *
        mData.mHeadingTurnSpline.EvaluateAt(__builtin_fabsf(motion.GetLateralTurn(platform)),
                                            nullptr);
    const CRelAngle left = CRelAngle::FromDegrees(mHeadingConvergence->Update(rate * dt));
    if (left.AsRadians() > CRelAngle::FromDegrees(mData.mMinHeadingAngle).AsRadians()) {
      heading = CQuaternion::SafeShortestRotationArcClamped(
                    from, to, CRelAngle::FromRadians(angle.AsRadians() - left.AsRadians()))
                    .Transform(from);
    }
  } else {
    mHeadingConvergence->ResetToValue(0.f);
  }
}

void CChaseCameraBehavior::UpdatePositionForLineOfSight(const ICameraTargetGOC& target,
                                                        const CVector3f& from, const CVector3f& to,
                                                        SCameraState& state) {}

void CChaseCameraBehavior::ProcessInput(CStateManager& mgr, const CFinalInput& input,
                                        const CGameCamera& camera) {
  if (mgr.GetCommandFrame(camera.GetPlayerIndex())
          .GetDigitalPressedInput(
              NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_None), input,
              CCommandFrame::kFM_Filtered)) {
    mRecenter = true;
  }
}
