#include "MetroidPrime/CAnimCtrlState_HalfCycleLocomotion.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorHalfCycleLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveHalfCycleLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASHalfCycleLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion.hpp"

using namespace NAnimationController;

CAnimCtrlState_HalfCycleLocomotion::CStateAnimData::CStateAnimData()
: mWalkSpeed(0.f)
, mRunSpeed(0.f)
, mMinSpeed(0.f)
, mMinWalkRate(0.f)
, mMaxWalkRate(0.f)
, mMinRunRate(0.f)
, mMinStateTime(0.f) {}

CAnimCtrlState_HalfCycleLocomotion::CStateAnimData::CStateAnimData(CStateManager& mgr,
                                                                   CAnimationController& controller,
                                                                   const CFSMProperties& properties)
: mWalkSpeed(0.f)
, mRunSpeed(0.f)
, mMinSpeed(0.f)
, mMinWalkRate(0.f)
, mMaxWalkRate(0.f)
, mMinRunRate(0.f)
, mMinStateTime(0.f) {
  CChar& character = controller.GetChar();
  if (properties.IsDataType(FSM_CRC("HalfCycleLocomotion"))) {
    if (const SLdrFSMEditorHalfCycleLocomotion* data = SLdrFSMEditorHalfCycleLocomotion::GetProperties(properties)) {
      mWalkSpeed = character.GetAverageVelocity(data->mWalkLeft, &controller.GetGridParameters());
      mRunSpeed = character.GetAverageVelocity(data->mRunLeft, &controller.GetGridParameters());
      mMinSpeed = data->mMinSpeed;
      mMinWalkRate = data->mMinWalkRate;
      mMaxWalkRate = data->mMaxWalkRate;
      mMinRunRate = data->mMinRunRate;
      mMinStateTime = data->mMinStateTime;
    }
  } else if (properties.IsDataType(FSM_CRC("PASHalfCycleLocomotion"))) {
    if (const SLdrFSMEditorPASHalfCycleLocomotion* data =
            SLdrFSMEditorPASHalfCycleLocomotion::GetProperties(properties)) {
      const int walk = controller.ResolveAnimationId(mgr, data->mWalkLeft).second;
      const int run = controller.ResolveAnimationId(mgr, data->mRunLeft).second;
      mWalkSpeed = character.GetAverageVelocity(walk, &controller.GetGridParameters());
      mRunSpeed = character.GetAverageVelocity(run, &controller.GetGridParameters());
      mMinSpeed = data->mMinSpeed;
      mMinWalkRate = data->mMinWalkRate;
      mMaxWalkRate = data->mMaxWalkRate;
      mMinRunRate = data->mMinRunRate;
      mMinStateTime = data->mMinStateTime;
    }
  } else if (properties.IsDataType(FSM_CRC("MasterSlaveHalfCycleLocomotion"))) {
    if (const SLdrFSMEditorMasterSlaveHalfCycleLocomotion* data =
            SLdrFSMEditorMasterSlaveHalfCycleLocomotion::GetProperties(properties)) {
      mWalkSpeed = character.GetAverageVelocity(data->mWalkLeft, &controller.GetGridParameters());
      mRunSpeed = character.GetAverageVelocity(data->mRunLeft, &controller.GetGridParameters());
      mMinSpeed = data->mMinSpeed;
      mMinWalkRate = data->mMinWalkRate;
      mMaxWalkRate = data->mMaxWalkRate;
      mMinRunRate = data->mMinRunRate;
      mMinStateTime = data->mMinStateTime;
    }
  } else if (properties.IsDataType(FSM_CRC("PASMasterSlaveHalfCycleLocomotion"))) {
    if (const SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion* data =
            SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion::GetProperties(properties)) {
      const int walk = controller.ResolveAnimationId(mgr, data->mWalkLeft).second;
      const int run = controller.ResolveAnimationId(mgr, data->mRunLeft).second;
      mWalkSpeed = character.GetAverageVelocity(walk, &controller.GetGridParameters());
      mRunSpeed = character.GetAverageVelocity(run, &controller.GetGridParameters());
      mMinSpeed = data->mMinSpeed;
      mMinWalkRate = data->mMinWalkRate;
      mMaxWalkRate = data->mMaxWalkRate;
      mMinRunRate = data->mMinRunRate;
      mMinStateTime = data->mMinStateTime;
    }
  }
}

CAnimCtrlState_HalfCycleLocomotion::ELocoState
CAnimCtrlState_HalfCycleLocomotion::CStateAnimData::FindBestLocomotionState(float speed) const {
  if (speed >= mMinSpeed) {
    return speed <= mMaxWalkRate * mWalkSpeed ? kLS_Walk : kLS_Run;
  }
  return kLS_Idle;
}

CAnimCtrlState_HalfCycleLocomotion::ELocoState
CAnimCtrlState_HalfCycleLocomotion::CStateAnimData::FindBestLocomotionStateWithPhaseBlendingTest(
    float speed, ELocoState state, bool blending) const {
  const ELocoState best = FindBestLocomotionState(speed);
  if (best != state &&
      ((state == kLS_Walk && best == kLS_Run) || (state == kLS_Run && best == kLS_Walk))) {
    return blending ? best : state;
  }
  return best;
}

CAnimCtrlState_HalfCycleLocomotion::CAnimCtrlState_HalfCycleLocomotion()
: mSpeed(0.f)
, mStateTime(0.f)
, mState(kLS_Idle)
, mHalfCycle(kHC_Left)
, mFirstHalfCycle(kHC_Left)
, mAllowPhaseBlending(false)
, mUpdated(false)
, mKeepState(false) {}

void CAnimCtrlState_HalfCycleLocomotion::Reset() { mSpeed = 0.f; }

void CAnimCtrlState_HalfCycleLocomotion::Update(CStateManager& mgr, CAnimationController& controller,
                                                rstl::vector< CAnimationController* >& slaves, EFSMStateMsg msg,
                                                const CFSMProperties& properties, float dt) {
  if (properties.IsDataType(FSM_CRC("HalfCycleLocomotion")) ||
      properties.IsDataType(FSM_CRC("PASHalfCycleLocomotion")) ||
      properties.IsDataType(FSM_CRC("MasterSlaveHalfCycleLocomotion")) ||
      properties.IsDataType(FSM_CRC("PASMasterSlaveHalfCycleLocomotion"))) {
    UpdateLocomotion(mgr, controller, slaves, msg, properties, dt);
  }
}

void CAnimCtrlState_HalfCycleLocomotion::UpdateLocomotion(CStateManager& mgr, CAnimationController& controller,
                                                          rstl::vector< CAnimationController* >& slaves,
                                                          EFSMStateMsg msg, const CFSMProperties& properties,
                                                          float dt) {
  switch (msg) {
  case kFSM_Activate: {
    mData = CStateAnimData(mgr, controller, properties);
    mStateTime = 0.f;
    const float speed = mSpeed;
    mState = mKeepState ? mData.FindBestLocomotionStateWithPhaseBlendingTest(speed, mState, mAllowPhaseBlending)
                        : mData.FindBestLocomotionState(speed);
    if (mState == kLS_Idle) {
      mHalfCycle = mFirstHalfCycle;
    }
    PlayAnimation(mgr, controller, slaves, properties, mData, speed);
    if (dt > 0.f) {
      controller.FaceDirection(mgr, controller.GetSteering(), dt, dt);
    }
    mUpdated = false;
    break;
  }
  case kFSM_Update:
    if (mUpdated) {
      mStateTime += dt;
      if (mStateTime >= mData.mMinStateTime) {
        const float speed = mData.mRunSpeed * controller.GetSteering().Magnitude();
        const ELocoState state =
            mData.FindBestLocomotionStateWithPhaseBlendingTest(speed, mState, mAllowPhaseBlending);
        if (state == mState) {
          controller.MultiplyPlaybackRateForTimeScaling(GetAnimPlaybackRate(mState, speed, mData));
          if ((mState == kLS_Walk || mState == kLS_Run) && controller.IsAnimOver()) {
            AdvanceHalfCycleState();
            PlayAnimation(mgr, controller, slaves, properties, mData, speed);
          }
        } else {
          mState = state;
          if (mState == kLS_Idle) {
            mHalfCycle = mFirstHalfCycle;
          }
          PlayAnimation(mgr, controller, slaves, properties, mData, speed);
        }
        if (dt > 0.f) {
          controller.FaceDirection(mgr, controller.GetSteering(), dt, dt);
        }
      }
    }
    mUpdated = true;
    break;
  default:
    break;
  }
}

void CAnimCtrlState_HalfCycleLocomotion::AdvanceHalfCycleState() {
  mHalfCycle = mHalfCycle == kHC_Left ? kHC_Right : kHC_Left;
}

void CAnimCtrlState_HalfCycleLocomotion::PlayAnimation(CStateManager& mgr, CAnimationController& controller,
                                                       rstl::vector< CAnimationController* >& slaves,
                                                       const CFSMProperties& properties, const CStateAnimData& data,
                                                       float speed) {
  const float rate = GetAnimPlaybackRate(mState, speed, data);
  {
    const CAnimationInfo info = GetAnimInfo(mState, properties, kAT_Master);
    const int anim = controller.ResolveAnimationIdFromInfo(mgr, info).second;
    controller.SetCurrentAnimation(CAnimationController::SAnimationParameters(
        CAnimPlaybackParms(anim, controller.GetGridParameters()),
        mState == kLS_Walk || mState == kLS_Run ? kLA_No : kLA_Yes, info.GetMirroring()));
  }
  controller.MultiplyPlaybackRateForTimeScaling(rate);

  const CAnimationInfo info = GetAnimInfo(mState, properties, kAT_Slave);
  const ELoopAnimation loop = mState == kLS_Walk || mState == kLS_Run ? kLA_No : kLA_Yes;
  CAnimationController::SAnimationParameters parameters(
      CAnimPlaybackParms(info.GetAnim(), controller.GetGridParameters()), loop, info.GetMirroring());
  for (rstl::vector< CAnimationController* >::iterator it = slaves.begin(); it != slaves.end(); ++it) {
    CAnimationController& slave = **it;
    if (info.GetParameters().valid()) {
      parameters.mParms = CAnimPlaybackParms(slave.ResolveAnimationId(mgr, *info.GetParameters()).second,
                                             rstl::optional_object< CVector2f >());
    }
    slave.RequestSlaveAnimation(parameters);
  }
  controller.CacheSlaveAnimation(info, loop);
  mStateTime = 0.f;
}

float CAnimCtrlState_HalfCycleLocomotion::GetAnimPlaybackRate(ELocoState state, float speed,
                                                              const CStateAnimData& data) const {
  switch (state) {
  case kLS_Walk:
    if (data.mWalkSpeed > 0.f) {
      return CMath::Clamp(data.mMinWalkRate, speed / data.mWalkSpeed, data.mMaxWalkRate);
    }
    break;
  case kLS_Run:
    if (data.mRunSpeed > 0.f) {
      const float slowest = data.mMinRunRate > 0.f
                                ? data.mMinRunRate
                                : data.mMaxWalkRate * data.mWalkSpeed / data.mRunSpeed; // as fast as it walks at most
      return CMath::FastMax(slowest, speed / data.mRunSpeed);
    }
    break;
  default:
    break;
  }
  return 1.f;
}

CAnimationInfo CAnimCtrlState_HalfCycleLocomotion::GetAnimInfo(ELocoState state, const CFSMProperties& properties,
                                                               EAnimationTarget target) const {
  if (properties.IsDataType(FSM_CRC("HalfCycleLocomotion"))) {
    return GetAnimInfo(state, *SLdrFSMEditorHalfCycleLocomotion::GetProperties(properties));
  }
  if (properties.IsDataType(FSM_CRC("PASHalfCycleLocomotion"))) {
    return GetAnimInfoFromParms(state, *SLdrFSMEditorPASHalfCycleLocomotion::GetProperties(properties));
  }
  if (properties.IsDataType(FSM_CRC("MasterSlaveHalfCycleLocomotion"))) {
    return GetMasterSlaveAnimInfo(state, *SLdrFSMEditorMasterSlaveHalfCycleLocomotion::GetProperties(properties),
                                  target);
  }
  if (properties.IsDataType(FSM_CRC("PASMasterSlaveHalfCycleLocomotion"))) {
    return GetMasterSlaveAnimInfoFromParms(
        state, *SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion::GetProperties(properties), target);
  }
  return CAnimationInfo(-1, kMM_None);
}

CAnimationInfo
CAnimCtrlState_HalfCycleLocomotion::GetAnimInfo(ELocoState state,
                                                const SLdrFSMEditorHalfCycleLocomotion& properties) const {
  const int anims[3][2] = {{properties.mIdleLeft, properties.mIdleRight},
                           {properties.mWalkLeft, properties.mWalkRight},
                           {properties.mRunLeft, properties.mRunRight}};
  return CAnimationInfo(anims[state][mHalfCycle], EMirroringMode(properties.mMirroring));
}

CAnimationInfo CAnimCtrlState_HalfCycleLocomotion::GetAnimInfoFromParms(
    ELocoState state, const SLdrFSMEditorPASHalfCycleLocomotion& properties) const {
  const CFSMParameterData* const anims[3][2] = {{&properties.mIdleLeft, &properties.mIdleRight},
                                                {&properties.mWalkLeft, &properties.mWalkRight},
                                                {&properties.mRunLeft, &properties.mRunRight}};
  return CAnimationInfo(*anims[state][mHalfCycle], EMirroringMode(properties.mMirroring));
}

CAnimationInfo CAnimCtrlState_HalfCycleLocomotion::GetMasterSlaveAnimInfo(
    ELocoState state, const SLdrFSMEditorMasterSlaveHalfCycleLocomotion& properties, EAnimationTarget target) const {
  const int masters[3][2] = {{properties.mIdleLeft, properties.mIdleRight},
                             {properties.mWalkLeft, properties.mWalkRight},
                             {properties.mRunLeft, properties.mRunRight}};
  const int slaves[3][2] = {{properties.mSlaveIdleLeft, properties.mSlaveIdleRight},
                            {properties.mSlaveWalkLeft, properties.mSlaveWalkRight},
                            {properties.mSlaveRunLeft, properties.mSlaveRunRight}};
  return CAnimationInfo((target == kAT_Master ? masters : slaves)[state][mHalfCycle],
                        EMirroringMode(properties.mMirroring));
}

CAnimationInfo CAnimCtrlState_HalfCycleLocomotion::GetMasterSlaveAnimInfoFromParms(
    ELocoState state, const SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion& properties,
    EAnimationTarget target) const {
  const CFSMParameterData* const masters[3][2] = {{&properties.mIdleLeft, &properties.mIdleRight},
                                                  {&properties.mWalkLeft, &properties.mWalkRight},
                                                  {&properties.mRunLeft, &properties.mRunRight}};
  const CFSMParameterData* const slaves[3][2] = {{&properties.mSlaveIdleLeft, &properties.mSlaveIdleRight},
                                                 {&properties.mSlaveWalkLeft, &properties.mSlaveWalkRight},
                                                 {&properties.mSlaveRunLeft, &properties.mSlaveRunRight}};
  return CAnimationInfo(*(target == kAT_Master ? masters : slaves)[state][mHalfCycle],
                        EMirroringMode(properties.mMirroring));
}
