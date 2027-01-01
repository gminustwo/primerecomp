#include "MetroidPrime/CAnimCtrlState_Locomotion.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTimeScaledForwardLocomotion.hpp"

using namespace NAnimationController;

CAnimCtrlState_Locomotion::CForwardLocoAnimInfo::CForwardLocoAnimInfo()
: mSpeed(0.f), mMinSpeed(0.f), mUseAlternatives(false), mNeverLoop(false) {}

CAnimCtrlState_Locomotion::CForwardLocoAnimInfo::CForwardLocoAnimInfo(CStateManager& mgr,
                                                                      CAnimationController& controller,
                                                                      const CFSMProperties& properties)
: mSpeed(0.f), mMinSpeed(0.f), mUseAlternatives(false), mNeverLoop(false) {
  CChar& character = controller.GetChar();
  if (properties.IsDataType(FSM_CRC("ForwardLocomotion"))) {
    if (const SLdrFSMEditorForwardLocomotion* data = SLdrFSMEditorForwardLocomotion::GetProperties(properties)) {
      mSpeed = character.GetAverageVelocity(data->mForward, &controller.GetGridParameters());
      mMinSpeed = data->mMinSpeed;
      mUseAlternatives = data->mUseAlternatives;
      mNeverLoop = data->mNeverLoop;
    }
  } else if (properties.IsDataType(FSM_CRC("PASForwardLocomotion"))) {
    if (const SLdrFSMEditorPASForwardLocomotion* data =
            SLdrFSMEditorPASForwardLocomotion::GetProperties(properties)) {
      const int forward = controller.ResolveAnimationId(mgr, data->mForward).second;
      mSpeed = character.GetAverageVelocity(forward, &controller.GetGridParameters());
      mMinSpeed = data->mMinSpeed;
      mUseAlternatives = data->mUseAlternatives;
      mNeverLoop = data->mNeverLoop;
    }
  } else if (properties.IsDataType(FSM_CRC("MasterSlaveForwardLocomotion"))) {
    if (const SLdrFSMEditorMasterSlaveForwardLocomotion* data =
            SLdrFSMEditorMasterSlaveForwardLocomotion::GetProperties(properties)) {
      mSpeed = character.GetAverageVelocity(data->mForward, &controller.GetGridParameters());
      mMinSpeed = data->mMinSpeed;
      mUseAlternatives = data->mUseAlternatives;
      mNeverLoop = data->mNeverLoop;
    }
  } else if (properties.IsDataType(FSM_CRC("PASMasterSlaveForwardLocomotion"))) {
    if (const SLdrFSMEditorPASMasterSlaveForwardLocomotion* data =
            SLdrFSMEditorPASMasterSlaveForwardLocomotion::GetProperties(properties)) {
      const int forward = controller.ResolveAnimationId(mgr, data->mForward).second;
      mSpeed = character.GetAverageVelocity(forward, &controller.GetGridParameters());
      mMinSpeed = data->mMinSpeed;
      mUseAlternatives = data->mUseAlternatives;
      mNeverLoop = data->mNeverLoop;
    }
  }
}

CAnimCtrlState_Locomotion::CTimeScaledLocoAnimInfo::CTimeScaledLocoAnimInfo()
: mWalkSpeed(0.f)
, mJogSpeed(0.f)
, mRunSpeed(0.f)
, mSprintSpeed(0.f)
, mMinSpeed(0.f)
, mInvWalkSpeed(1.f)
, mInvJogSpeed(1.f)
, mInvRunSpeed(1.f)
, mInvSprintSpeed(1.f)
, mMinWalkRate(0.f)
, mMaxWalkRate(0.f)
, mMinJogRate(0.f)
, mMaxJogRate(0.f)
, mMinRunRate(0.f)
, mMaxRunRate(0.f)
, mMinSprintRate(0.f)
, mMinStateTime(0.f)
, mUseAlternatives(false)
, mScaleSpeed(true)
, mHasJog(false)
, mHasRun(false)
, mNeverLoop(false) {}

// The four structures have these fields in common.
template < typename T >
static inline void CopyLimits(CAnimCtrlState_Locomotion::CTimeScaledLocoAnimInfo& info, const T& data) {
  info.mMinSpeed = data.mMinSpeed;
  info.mMinWalkRate = data.mMinWalkRate;
  info.mMaxWalkRate = data.mMaxWalkRate;
  info.mMinJogRate = data.mMinJogRate;
  info.mMaxJogRate = data.mMaxJogRate;
  info.mMinRunRate = data.mMinRunRate;
  info.mMaxRunRate = data.mMaxRunRate;
  info.mMinSprintRate = data.mMinSprintRate;
  info.mMinStateTime = data.mMinStateTime;
  info.mUseAlternatives = data.mUseAlternatives;
  info.mScaleSpeed = data.mScaleSpeed;
  info.mNeverLoop = data.mNeverLoop;
}

// Only what fits entirely counts for the optional ones.
template < typename T >
static inline void ReadParameters(CAnimCtrlState_Locomotion::CTimeScaledLocoAnimInfo& info, CStateManager& mgr,
                                  CAnimationController& controller, const T& data) {
  const CChar& character = controller.GetChar();
  const int walk = controller.ResolveAnimationId(mgr, data.mWalk).second;
  const int sprint = controller.ResolveAnimationId(mgr, data.mSprint).second;
  const CPASSearchResult bestJog = controller.ResolveAnimationId(mgr, data.mJog);
  const int jog = bestJog.first >= 100.f ? bestJog.second : -1;
  const CPASSearchResult bestRun = controller.ResolveAnimationId(mgr, data.mRun);
  const int run = bestRun.first >= 100.f ? bestRun.second : -1;
  info.mWalkSpeed = character.GetAverageVelocity(walk, &controller.GetGridParameters());
  info.mSprintSpeed = character.GetAverageVelocity(sprint, &controller.GetGridParameters());
  if (jog != -1) {
    info.mJogSpeed = character.GetAverageVelocity(jog, &controller.GetGridParameters());
    info.mHasJog = true;
  }
  if (run != -1) {
    info.mRunSpeed = character.GetAverageVelocity(run, &controller.GetGridParameters());
    info.mHasRun = true;
  }
  CopyLimits(info, data);
}

CAnimCtrlState_Locomotion::CTimeScaledLocoAnimInfo::CTimeScaledLocoAnimInfo(CStateManager& mgr,
                                                                            CAnimationController& controller,
                                                                            const CFSMProperties& properties)
: mWalkSpeed(0.f)
, mJogSpeed(0.f)
, mRunSpeed(0.f)
, mSprintSpeed(0.f)
, mMinSpeed(0.f)
, mInvWalkSpeed(1.f)
, mInvJogSpeed(1.f)
, mInvRunSpeed(1.f)
, mInvSprintSpeed(1.f)
, mMinWalkRate(0.f)
, mMaxWalkRate(0.f)
, mMinJogRate(0.f)
, mMaxJogRate(0.f)
, mMinRunRate(0.f)
, mMaxRunRate(0.f)
, mMinSprintRate(0.f)
, mMinStateTime(0.f)
, mUseAlternatives(false)
, mScaleSpeed(true)
, mHasJog(false)
, mHasRun(false)
, mNeverLoop(false) {
  const CChar& character = controller.GetChar();
  if (properties.IsDataType(FSM_CRC("TimeScaledForwardLocomotion"))) {
    if (const SLdrFSMEditorTimeScaledForwardLocomotion* data =
            SLdrFSMEditorTimeScaledForwardLocomotion::GetProperties(properties)) {
      mWalkSpeed = character.GetAverageVelocity(data->mWalk, &controller.GetGridParameters());
      mSprintSpeed = character.GetAverageVelocity(data->mSprint, &controller.GetGridParameters());
      if (data->mJog != -1) {
        mJogSpeed = character.GetAverageVelocity(data->mJog, &controller.GetGridParameters());
        mHasJog = true;
      }
      if (data->mRun != -1) {
        mRunSpeed = character.GetAverageVelocity(data->mRun, &controller.GetGridParameters());
        mHasRun = true;
      }
      CopyLimits(*this, *data);
    }
  } else if (properties.IsDataType(FSM_CRC("PASTimeScaledForwardLocomotion"))) {
    if (const SLdrFSMEditorPASTimeScaledForwardLocomotion* data =
            SLdrFSMEditorPASTimeScaledForwardLocomotion::GetProperties(properties)) {
      ReadParameters(*this, mgr, controller, *data);
    }
  } else if (properties.IsDataType(FSM_CRC("MasterSlaveTimeScaledForwardLocomotion"))) {
    if (const SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion* data =
            SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion::GetProperties(properties)) {
      mWalkSpeed = character.GetAverageVelocity(data->mWalk, &controller.GetGridParameters());
      mSprintSpeed = character.GetAverageVelocity(data->mSprint, &controller.GetGridParameters());
      if (data->mRun != -1) { // not mJog: the game's own mistake
        mJogSpeed = character.GetAverageVelocity(data->mJog, &controller.GetGridParameters());
        mHasJog = true;
      }
      if (data->mRun != -1) {
        mRunSpeed = character.GetAverageVelocity(data->mRun, &controller.GetGridParameters());
        mHasRun = true;
      }
      CopyLimits(*this, *data);
    }
  } else if (properties.IsDataType(FSM_CRC("PASMasterSlaveTimeScaledForwardLocomotion"))) {
    if (const SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion* data =
            SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion::GetProperties(properties)) {
      ReadParameters(*this, mgr, controller, *data);
    }
  }

  const float scale = controller.GetEntity().Placement().mScale.GetZ();
  mWalkSpeed *= scale;
  mJogSpeed *= scale;
  mRunSpeed *= scale;
  mSprintSpeed *= scale;
  mInvWalkSpeed = mWalkSpeed > 0.f ? FastReciprocalF(mWalkSpeed) : 1.f;
  mInvJogSpeed = mHasJog && mJogSpeed > 0.f ? FastReciprocalF(mJogSpeed) : 1.f;
  mInvRunSpeed = mHasRun && mRunSpeed > 0.f ? FastReciprocalF(mRunSpeed) : 1.f;
  mInvSprintSpeed = mSprintSpeed > 0.f ? FastReciprocalF(mSprintSpeed) : 1.f;
}

CAnimCtrlState_Locomotion::ELocoState
CAnimCtrlState_Locomotion::CTimeScaledLocoAnimInfo::FindBestLocomotionState(float speed) const {
  if (speed >= mMinSpeed || close_enough(speed, mMinSpeed)) {
    if (speed <= mMaxWalkRate * mWalkSpeed) {
      return kLS_Walk;
    }
    if (mHasJog && speed <= mMaxJogRate * mJogSpeed) {
      return kLS_Jog;
    }
    if (mHasRun && speed <= mMaxRunRate * mRunSpeed) {
      return kLS_Run;
    }
    return kLS_Sprint;
  }
  return kLS_Idle;
}

CAnimCtrlState_Locomotion::CAnimCtrlState_Locomotion()
: mSpeed(0.f)
, mStateTime(0.f)
, x8_(0)
, xc_(0)
, mState(kLS_Idle)
, mAlternatives(0)
, mLastActiveFrame(-1)
, mChooseState()
, mUpdated(false)
, mActive(false) {}

void CAnimCtrlState_Locomotion::ResetFrameVariables() { mSpeed = 0.f; }

void CAnimCtrlState_Locomotion::FullReset() {
  mSpeed = 0.f;
  mStateTime = 0.f;
  x8_ = 0;
  xc_ = 0;
  mState = kLS_Idle;
  mAlternatives = 0;
  mLastActiveFrame = -1;
  mChooseState = TChooseStateFunctor();
  mForwardInfo = CForwardLocoAnimInfo();
  mTimeScaledInfo = CTimeScaledLocoAnimInfo();
  mUpdated = false;
}

void CAnimCtrlState_Locomotion::ChooseLocomotionStateFunctorUpdate(EFSMStateMsg msg,
                                                                   const TChooseStateFunctor& functor) {
  switch (msg) {
  case kFSM_Activate:
  case kFSM_Update:
    mChooseState = functor;
    break;
  default:
    mChooseState = TChooseStateFunctor();
    break;
  }
}

void CAnimCtrlState_Locomotion::Update(CStateManager& mgr, CAnimationController& controller,
                                       rstl::vector< CAnimationController* >& slaves, EFSMStateMsg msg,
                                       const CFSMProperties& properties, float dt) {
  if (properties.IsDataType(FSM_CRC("ForwardLocomotion")) ||
      properties.IsDataType(FSM_CRC("PASForwardLocomotion")) ||
      properties.IsDataType(FSM_CRC("MasterSlaveForwardLocomotion")) ||
      properties.IsDataType(FSM_CRC("PASMasterSlaveForwardLocomotion"))) {
    UpdateForwardLocomotion(mgr, controller, slaves, msg, properties, dt);
  } else if (properties.IsDataType(FSM_CRC("TimeScaledForwardLocomotion")) ||
             properties.IsDataType(FSM_CRC("PASTimeScaledForwardLocomotion")) ||
             properties.IsDataType(FSM_CRC("MasterSlaveTimeScaledForwardLocomotion")) ||
             properties.IsDataType(FSM_CRC("PASMasterSlaveTimeScaledForwardLocomotion"))) {
    UpdateTimeScaledForwardLocomotion(mgr, controller, slaves, msg, properties, dt);
  }
}

void CAnimCtrlState_Locomotion::UpdateForwardLocomotion(CStateManager& mgr, CAnimationController& controller,
                                                        rstl::vector< CAnimationController* >& slaves,
                                                        EFSMStateMsg msg, const CFSMProperties& properties,
                                                        float dt) {
  switch (msg) {
  case kFSM_Activate:
    mForwardInfo = CForwardLocoAnimInfo(mgr, controller, properties);
    mStateTime = 0.f;
    mAlternatives = 0;
    if (mChooseState) {
      mState = mChooseState(mgr, mSpeed);
    } else {
      mState = mForwardInfo.mMinSpeed < mSpeed ? kLS_Walk : kLS_Idle;
    }
    PlayLocomotionAnimations(mgr, properties, controller, slaves);
    if (dt > 0.f) {
      controller.FaceDirection(mgr, GetFaceDirection(controller), dt, dt);
    }
    mUpdated = false;
    mActive = true;
    break;
  case kFSM_Update:
    if (mUpdated) {
      mLastActiveFrame = mgr.GetFrameCount();
      // The game asks the other structure for the first one.
      if ((mTimeScaledInfo.mUseAlternatives && mAlternatives > 0) || mForwardInfo.mNeverLoop) {
        controller.GetChar().DisableLoopingExt(controller.GetCurrentAnim());
      }
      mStateTime += dt;
      ELocoState state;
      if (mChooseState) {
        state = mChooseState(mgr, controller.GetSteering().Magnitude());
      } else {
        const float speedSquared = mForwardInfo.mSpeed * mForwardInfo.mSpeed * controller.GetSteering().MagSquared();
        state = mForwardInfo.mMinSpeed * mForwardInfo.mMinSpeed <= speedSquared ? kLS_Walk : kLS_Idle;
      }
      if (state != mState || controller.IsAnimOver()) {
        mState = state;
        PlayLocomotionAnimations(mgr, properties, controller, slaves);
      }
      if (dt > 0.f) {
        controller.FaceDirection(mgr, GetFaceDirection(controller), dt, dt);
      }
    }
    mUpdated = true;
    break;
  case kFSM_Deactivate:
    mActive = false;
    break;
  }
}

void CAnimCtrlState_Locomotion::UpdateTimeScaledForwardLocomotion(CStateManager& mgr,
                                                                  CAnimationController& controller,
                                                                  rstl::vector< CAnimationController* >& slaves,
                                                                  EFSMStateMsg msg, const CFSMProperties& properties,
                                                                  float dt) {
  switch (msg) {
  case kFSM_Activate:
    mTimeScaledInfo = CTimeScaledLocoAnimInfo(mgr, controller, properties);
    mStateTime = 0.f;
    mAlternatives = 0;
    mState = GetLocomotionStateForSpeed(mgr, mSpeed);
    PlayLocomotionAnimations(mgr, properties, controller, slaves);
    controller.SetLocomotionPlaybackRate(GetTimeScaledLocoAnimPlaybackRate(mState, mSpeed, mTimeScaledInfo));
    if (dt > 0.f) {
      controller.FaceDirection(mgr, GetFaceDirection(controller), dt, dt);
    }
    mUpdated = false;
    mActive = true;
    break;
  case kFSM_Update:
    if (mUpdated) {
      mLastActiveFrame = mgr.GetFrameCount();
      if ((mTimeScaledInfo.mUseAlternatives && mAlternatives > 0) || mTimeScaledInfo.mNeverLoop) {
        controller.GetChar().DisableLoopingExt(controller.GetCurrentAnim());
      }
      mStateTime += dt;
      const float speed = mTimeScaledInfo.mScaleSpeed
                              ? mTimeScaledInfo.mSprintSpeed * controller.GetSteering().Magnitude()
                              : controller.GetSteering().Magnitude();
      const ELocoState state = GetLocomotionStateForSpeed(mgr, speed);
      if ((state != mState || controller.IsAnimOver()) &&
          (mStateTime >= mTimeScaledInfo.mMinStateTime || state == kLS_Idle || mState == kLS_Idle ||
           controller.IsAnimOver())) {
        mState = state;
        PlayLocomotionAnimations(mgr, properties, controller, slaves);
      }
      controller.SetLocomotionPlaybackRate(GetTimeScaledLocoAnimPlaybackRate(mState, speed, mTimeScaledInfo));
      if (dt > 0.f) {
        controller.FaceDirection(mgr, GetFaceDirection(controller), dt, dt);
      }
    }
    mUpdated = true;
    break;
  case kFSM_Deactivate:
    mActive = false;
    break;
  }
}

int CAnimCtrlState_Locomotion::GetNumFramesSinceActive(const CStateManager& mgr) const {
  return mLastActiveFrame == -1 ? -1 : mgr.GetFrameCount() - mLastActiveFrame;
}

CAnimCtrlState_Locomotion::ELocoState
CAnimCtrlState_Locomotion::GetLocomotionStateForSpeed(const CStateManager& mgr, float speed) const {
  if (mChooseState) {
    return mChooseState(mgr, speed);
  }
  return mTimeScaledInfo.FindBestLocomotionState(speed);
}

float CAnimCtrlState_Locomotion::GetMaxNonScaledSpeed() const {
  if (mTimeScaledInfo.mSprintSpeed > 0.f) {
    return mTimeScaledInfo.mSprintSpeed;
  }
  if (mTimeScaledInfo.mRunSpeed > 0.f) {
    return mTimeScaledInfo.mRunSpeed;
  }
  if (mTimeScaledInfo.mJogSpeed > 0.f) {
    return mTimeScaledInfo.mJogSpeed;
  }
  return mTimeScaledInfo.mWalkSpeed;
}

bool CAnimCtrlState_Locomotion::PlayLocomotionAnimations(CStateManager& mgr, const CFSMProperties& properties,
                                                         CAnimationController& controller,
                                                         rstl::vector< CAnimationController* >& slaves) {
  const CVector2f grid = controller.GetGridParameters();
  bool changed = false;
  {
    const CAnimationInfo info = GetLocomotionAnimationInfo(mState, properties, kAT_Master);
    const CPASSearchResult found = controller.ResolveAnimationIdFromInfo(mgr, info);
    const int anim = found.second;
    mAlternatives = found.mOthers;
    if (mAlternatives == 0 && controller.GetChar().GetAnimMetaTypeById(anim) == 0) {
      mAlternatives = 1;
    }
    CAnimPlaybackParms parms(anim, grid);
    parms.Set1a(true);
    const CAnimationController::SAnimationParameters parameters(parms, kLA_Yes, info.GetMirroring());
    if (controller.GetCurrentAnim() == anim) {
      CChar& character = controller.GetChar();
      character.EnableLoopingExt(anim);
      character.SetGridParameters(anim, grid);
    } else {
      controller.SetCurrentAnimation(parameters);
      changed = true;
    }
  }

  const CAnimationInfo info = GetLocomotionAnimationInfo(mState, properties, kAT_Slave);
  CAnimationController::SAnimationParameters parameters(CAnimPlaybackParms(info.GetAnim(), grid), kLA_Yes,
                                                        info.GetMirroring());
  for (rstl::vector< CAnimationController* >::iterator it = slaves.begin(); it != slaves.end(); ++it) {
    if (info.GetParameters().valid()) { // the others get none
      CAnimationController& slave = **it;
      const int anim = slave.ResolveAnimationId(mgr, *info.GetParameters()).second;
      parameters.mParms = CAnimPlaybackParms(anim, rstl::optional_object< CVector2f >());
      parameters.mParms.Set1a(true);
      if (!changed && slave.GetCurrentAnim() == anim) {
        CChar& character = slave.GetChar();
        character.EnableLoopingExt(anim);
        character.SetGridParameters(anim, grid);
      } else {
        slave.RequestSlaveAnimation(parameters);
      }
    }
  }
  controller.CacheSlaveAnimation(info, parameters.mLoop);
  return changed;
}

const CVector3f& CAnimCtrlState_Locomotion::GetFaceDirection(const CAnimationController& controller) const {
  const CVector3f& direction = controller.GetFaceDirection();
  if (direction.GetX() == 0.f && direction.GetY() == 0.f && direction.GetZ() == 0.f) {
    return controller.GetSteering();
  }
  return direction;
}

float CAnimCtrlState_Locomotion::GetTimeScaledLocoAnimPlaybackRate(ELocoState state, float speed,
                                                                   const CTimeScaledLocoAnimInfo& info) const {
  // Without a lowest rate each begins where the slower one ends.
  switch (state) {
  case kLS_Walk:
    if (info.mWalkSpeed > 0.f) {
      return CMath::Clamp(info.mMinWalkRate, info.mInvWalkSpeed * speed, info.mMaxWalkRate);
    }
    break;
  case kLS_Jog:
    if (info.mJogSpeed > 0.f) {
      const float rate = info.mInvJogSpeed * speed;
      const float slowest = info.mMinJogRate > 0.f
                                ? info.mMinJogRate
                                : info.mInvJogSpeed * (info.mMaxWalkRate * info.mWalkSpeed);
      return CMath::Clamp(slowest, rate, info.mMaxJogRate);
    }
    break;
  case kLS_Run:
    if (info.mRunSpeed > 0.f) {
      const float rate = info.mInvRunSpeed * speed;
      const float slower =
          info.mHasJog ? info.mMaxJogRate * info.mJogSpeed : info.mMaxWalkRate * info.mWalkSpeed;
      const float slowest = info.mMinRunRate > 0.f ? info.mMinRunRate : info.mInvRunSpeed * slower;
      return CMath::Clamp(slowest, rate, info.mMaxRunRate);
    }
    break;
  case kLS_Sprint:
    if (info.mSprintSpeed > 0.f) {
      const float rate = info.mInvSprintSpeed * speed;
      const float slower = info.mHasRun   ? info.mMaxRunRate * info.mRunSpeed
                           : info.mHasJog ? info.mMaxJogRate * info.mJogSpeed
                                          : info.mMaxWalkRate * info.mWalkSpeed;
      const float slowest = info.mMinSprintRate > 0.f ? info.mMinSprintRate : info.mInvSprintSpeed * slower;
      return CMath::Clamp(slowest, rate, 10.f);
    }
    break;
  default:
    break;
  }
  return 1.f;
}

CAnimationInfo CAnimCtrlState_Locomotion::GetLocomotionAnimationInfo(ELocoState state,
                                                                     const CFSMProperties& properties,
                                                                     EAnimationTarget target) const {
  if (properties.IsDataType(FSM_CRC("ForwardLocomotion"))) {
    const SLdrFSMEditorForwardLocomotion& data = *SLdrFSMEditorForwardLocomotion::GetProperties(properties);
    return CAnimationInfo(state == kLS_Idle ? data.mIdle : data.mForward, EMirroringMode(data.mMirroring));
  }
  if (properties.IsDataType(FSM_CRC("MasterSlaveForwardLocomotion"))) {
    const SLdrFSMEditorMasterSlaveForwardLocomotion& data =
        *SLdrFSMEditorMasterSlaveForwardLocomotion::GetProperties(properties);
    if (state == kLS_Idle) {
      return CAnimationInfo(target == kAT_Master ? data.mIdle : data.mSlaveIdle, EMirroringMode(data.mMirroring));
    }
    return CAnimationInfo(target == kAT_Master ? data.mForward : data.mSlaveForward,
                          EMirroringMode(data.mMirroring));
  }
  if (properties.IsDataType(FSM_CRC("PASForwardLocomotion"))) {
    const SLdrFSMEditorPASForwardLocomotion& data = *SLdrFSMEditorPASForwardLocomotion::GetProperties(properties);
    return CAnimationInfo(state == kLS_Idle ? data.mIdle : data.mForward, EMirroringMode(data.mMirroring));
  }
  if (properties.IsDataType(FSM_CRC("PASMasterSlaveForwardLocomotion"))) {
    const SLdrFSMEditorPASMasterSlaveForwardLocomotion& data =
        *SLdrFSMEditorPASMasterSlaveForwardLocomotion::GetProperties(properties);
    if (state == kLS_Idle) {
      return CAnimationInfo(target == kAT_Master ? data.mIdle : data.mSlaveIdle, EMirroringMode(data.mMirroring));
    }
    return CAnimationInfo(target == kAT_Master ? data.mForward : data.mSlaveForward,
                          EMirroringMode(data.mMirroring));
  }
  if (properties.IsDataType(FSM_CRC("TimeScaledForwardLocomotion"))) {
    return GetTimeScaledForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorTimeScaledForwardLocomotion::GetProperties(properties));
  }
  if (properties.IsDataType(FSM_CRC("MasterSlaveTimeScaledForwardLocomotion"))) {
    return GetMasterSlaveTimeScaledForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion::GetProperties(properties), target);
  }
  if (properties.IsDataType(FSM_CRC("PASTimeScaledForwardLocomotion"))) {
    return GetTimeScaledForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorPASTimeScaledForwardLocomotion::GetProperties(properties));
  }
  if (properties.IsDataType(FSM_CRC("PASMasterSlaveTimeScaledForwardLocomotion"))) {
    return GetMasterSlaveTimeScaledForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion::GetProperties(properties), target);
  }
  return CAnimationInfo(-1, kMM_None);
}

template < typename T >
CAnimationInfo CAnimCtrlState_Locomotion::GetTimeScaledForwardLocomotionAnimationInfo(ELocoState state,
                                                                                      const T& properties) const {
  const EMirroringMode mirroring = EMirroringMode(properties.mMirroring);
  CAnimationInfo info(properties.mIdle, mirroring);
  switch (state) {
  case kLS_Idle:
    info = CAnimationInfo(properties.mIdle, mirroring);
    break;
  case kLS_Walk:
    info = CAnimationInfo(properties.mWalk, mirroring);
    break;
  case kLS_Jog:
    info = CAnimationInfo(properties.mJog, mirroring);
    break;
  case kLS_Run:
    info = CAnimationInfo(properties.mRun, mirroring);
    break;
  case kLS_Sprint:
    info = CAnimationInfo(properties.mSprint, mirroring);
    break;
  }
  return info;
}

template < typename T >
CAnimationInfo CAnimCtrlState_Locomotion::GetMasterSlaveTimeScaledForwardLocomotionAnimationInfo(
    ELocoState state, const T& properties, EAnimationTarget target) const {
  const EMirroringMode mirroring = EMirroringMode(properties.mMirroring);
  CAnimationInfo info(properties.mIdle, mirroring);
  switch (state) {
  case kLS_Idle:
    info = CAnimationInfo(target == kAT_Master ? properties.mIdle : properties.mSlaveIdle, mirroring);
    break;
  case kLS_Walk:
    info = CAnimationInfo(target == kAT_Master ? properties.mWalk : properties.mSlaveWalk, mirroring);
    break;
  case kLS_Jog:
    info = CAnimationInfo(target == kAT_Master ? properties.mJog : properties.mSlaveJog, mirroring);
    break;
  case kLS_Run:
    info = CAnimationInfo(target == kAT_Master ? properties.mRun : properties.mSlaveRun, mirroring);
    break;
  case kLS_Sprint:
    info = CAnimationInfo(target == kAT_Master ? properties.mSprint : properties.mSlaveSprint, mirroring);
    break;
  }
  return info;
}
