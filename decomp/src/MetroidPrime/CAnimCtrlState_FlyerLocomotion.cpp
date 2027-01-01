#include "MetroidPrime/CAnimCtrlState_FlyerLocomotion.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion.hpp"

using namespace NAnimationController;

CAnimCtrlState_FlyerLocomotion::CForwardLocoAnimInfo::CForwardLocoAnimInfo()
: mMinSpeed(0.f), mMirroring(kMM_None), mUseAlternatives(false) {}

CAnimCtrlState_FlyerLocomotion::CForwardLocoAnimInfo::CForwardLocoAnimInfo(const CFSMProperties& properties)
: mMinSpeed(0.f), mMirroring(kMM_None), mUseAlternatives(false) {
  if (properties.IsDataType(FSM_CRC("FlyerForwardLocomotion"))) {
    if (const SLdrFSMEditorFlyerForwardLocomotion* data =
            SLdrFSMEditorFlyerForwardLocomotion::GetProperties(properties)) {
      *this = CForwardLocoAnimInfo(*data);
    }
  } else if (properties.IsDataType(FSM_CRC("PASFlyerForwardLocomotion"))) {
    if (const SLdrFSMEditorPASFlyerForwardLocomotion* data =
            SLdrFSMEditorPASFlyerForwardLocomotion::GetProperties(properties)) {
      *this = CForwardLocoAnimInfo(*data);
    }
  } else if (properties.IsDataType(FSM_CRC("MasterSlaveFlyerForwardLocomotion"))) {
    if (const SLdrFSMEditorMasterSlaveFlyerForwardLocomotion* data =
            SLdrFSMEditorMasterSlaveFlyerForwardLocomotion::GetProperties(properties)) {
      *this = CForwardLocoAnimInfo(*data);
    }
  } else if (properties.IsDataType(FSM_CRC("PASMasterSlaveFlyerForwardLocomotion"))) {
    if (const SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion* data =
            SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion::GetProperties(properties)) {
      *this = CForwardLocoAnimInfo(*data);
    }
  }
}

CAnimCtrlState_FlyerLocomotion::CForwardLocoAnimInfo::CForwardLocoAnimInfo(
    const SLdrFSMEditorFlyerForwardLocomotion& properties)
: mMinSpeed(properties.mMinSpeed)
, mMirroring(EMirroringMode(properties.mMirroring))
, mUseAlternatives(properties.mUseAlternatives) {}

CAnimCtrlState_FlyerLocomotion::CForwardLocoAnimInfo::CForwardLocoAnimInfo(
    const SLdrFSMEditorPASFlyerForwardLocomotion& properties)
: mMinSpeed(properties.mMinSpeed)
, mMirroring(EMirroringMode(properties.mMirroring))
, mUseAlternatives(properties.mUseAlternatives) {}

CAnimCtrlState_FlyerLocomotion::CForwardLocoAnimInfo::CForwardLocoAnimInfo(
    const SLdrFSMEditorMasterSlaveFlyerForwardLocomotion& properties)
: mMinSpeed(properties.mMinSpeed)
, mMirroring(EMirroringMode(properties.mMirroring))
, mUseAlternatives(properties.mUseAlternatives) {}

CAnimCtrlState_FlyerLocomotion::CForwardLocoAnimInfo::CForwardLocoAnimInfo(
    const SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion& properties)
: mMinSpeed(properties.mMinSpeed)
, mMirroring(EMirroringMode(properties.mMirroring))
, mUseAlternatives(properties.mUseAlternatives) {}

CAnimCtrlState_FlyerLocomotion::CFlyerTimeScaledLocoAnimInfo::CFlyerTimeScaledLocoAnimInfo()
: mSlowSpeed(0.f)
, mMediumSpeed(0.f)
, mFastSpeed(0.f)
, mMinSpeed(0.f)
, mMinSlowRate(0.f)
, mMaxSlowRate(0.f)
, mMinMediumRate(0.f)
, mMaxMediumRate(0.f)
, mMinFastRate(0.f)
, mMinStateTime(0.f)
, mMirroring(kMM_None)
, mUseAlternatives(false) {}

// The four structures have these fields in common.
template < typename T >
static inline void CopyLimits(CAnimCtrlState_FlyerLocomotion::CFlyerTimeScaledLocoAnimInfo& info, const T& data) {
  info.mMinSpeed = data.mMinSpeed;
  info.mMinSlowRate = data.mMinSlowRate;
  info.mMaxSlowRate = data.mMaxSlowRate;
  info.mMinMediumRate = data.mMinMediumRate;
  info.mMaxMediumRate = data.mMaxMediumRate;
  info.mMinFastRate = data.mMinFastRate;
  info.mMinStateTime = data.mMinStateTime;
  info.mMirroring = EMirroringMode(data.mMirroring);
  info.mUseAlternatives = data.mUseAlternatives;
}

CAnimCtrlState_FlyerLocomotion::CFlyerTimeScaledLocoAnimInfo::CFlyerTimeScaledLocoAnimInfo(
    CStateManager& mgr, CAnimationController& controller, const CFSMProperties& properties)
: mSlowSpeed(0.f)
, mMediumSpeed(0.f)
, mFastSpeed(0.f)
, mMinSpeed(0.f)
, mMinSlowRate(0.f)
, mMaxSlowRate(0.f)
, mMinMediumRate(0.f)
, mMaxMediumRate(0.f)
, mMinFastRate(0.f)
, mMinStateTime(0.f)
, mMirroring(kMM_None)
, mUseAlternatives(false) {
  const CChar& character = controller.GetChar();
  if (properties.IsDataType(FSM_CRC("FlyerTimeScaledForwardLocomotion"))) {
    if (const SLdrFSMEditorFlyerTimeScaledForwardLocomotion* data =
            SLdrFSMEditorFlyerTimeScaledForwardLocomotion::GetProperties(properties)) {
      mSlowSpeed = character.GetAverageVelocity(data->mSlow, &controller.GetGridParameters());
      mMediumSpeed = character.GetAverageVelocity(data->mMedium, &controller.GetGridParameters());
      mFastSpeed = character.GetAverageVelocity(data->mFast, &controller.GetGridParameters());
      CopyLimits(*this, *data);
    }
  } else if (properties.IsDataType(FSM_CRC("PASFlyerTimeScaledForwardLocomotion"))) {
    if (const SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion* data =
            SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion::GetProperties(properties)) {
      const int slow = controller.ResolveAnimationId(mgr, data->mSlow).second;
      const int medium = controller.ResolveAnimationId(mgr, data->mMedium).second;
      const int fast = controller.ResolveAnimationId(mgr, data->mFast).second;
      mSlowSpeed = character.GetAverageVelocity(slow, &controller.GetGridParameters());
      mMediumSpeed = character.GetAverageVelocity(medium, &controller.GetGridParameters());
      mFastSpeed = character.GetAverageVelocity(fast, &controller.GetGridParameters());
      CopyLimits(*this, *data);
    }
  } else if (properties.IsDataType(FSM_CRC("MasterSlaveFlyerTimeScaledForwardLocomotion"))) {
    if (const SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion* data =
            SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion::GetProperties(properties)) {
      mSlowSpeed = character.GetAverageVelocity(data->mSlow, &controller.GetGridParameters());
      mMediumSpeed = character.GetAverageVelocity(data->mMedium, &controller.GetGridParameters());
      mFastSpeed = character.GetAverageVelocity(data->mFast, &controller.GetGridParameters());
      CopyLimits(*this, *data);
    }
  } else if (properties.IsDataType(FSM_CRC("PASMasterSlaveFlyerTimeScaledForwardLocomotion"))) {
    if (const SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion* data =
            SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion::GetProperties(properties)) {
      const int slow = controller.ResolveAnimationId(mgr, data->mSlow).second;
      const int medium = controller.ResolveAnimationId(mgr, data->mMedium).second;
      const int fast = controller.ResolveAnimationId(mgr, data->mFast).second;
      mSlowSpeed = character.GetAverageVelocity(slow, &controller.GetGridParameters());
      mMediumSpeed = character.GetAverageVelocity(medium, &controller.GetGridParameters());
      mFastSpeed = character.GetAverageVelocity(fast, &controller.GetGridParameters());
      CopyLimits(*this, *data);
    }
  }
}

CAnimCtrlState_FlyerLocomotion::EFlyerLocoState
CAnimCtrlState_FlyerLocomotion::CFlyerTimeScaledLocoAnimInfo::FindBestLocomotionState(const CTransform4f& xf,
                                                                                      const CVector3f& steering,
                                                                                      float speed) const {
  if (steering.IsNormalizable()) {
    const CVector3f up = xf.GetColumn(1);
    if (close_enough(__builtin_fabsf(CVector3f::Dot(up, steering.AsNormalized())), 1.f, 0.005f)) { // straight up or down
      return CVector3f::Dot(up, steering) < 0.f ? kFLS_Descend : kFLS_Ascend;
    }
    if (speed >= mMinSpeed) {
      if (speed <= mMaxSlowRate * mSlowSpeed) {
        return kFLS_Slow;
      }
      return speed <= mMaxMediumRate * mMediumSpeed ? kFLS_Medium : kFLS_Fast;
    }
  }
  return kFLS_Idle;
}

CAnimCtrlState_FlyerLocomotion::CAnimCtrlState_FlyerLocomotion()
: mSpeed(0.f), mStateTime(0.f), mState(kFLS_Idle), mAlternatives(0), mUpdated(false) {}

void CAnimCtrlState_FlyerLocomotion::Reset() { mSpeed = 0.f; }

const CVector3f& CAnimCtrlState_FlyerLocomotion::GetFaceDirection(const CAnimationController& controller) const {
  const CVector3f& direction = controller.GetFaceDirection();
  if (direction.GetX() == 0.f && direction.GetY() == 0.f && direction.GetZ() == 0.f) {
    return controller.GetSteering();
  }
  return direction;
}

void CAnimCtrlState_FlyerLocomotion::UpdateForwardAnimation(CStateManager& mgr, CAnimationController& controller,
    EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  rstl::vector< CAnimationController* > slaves;
  UpdateForwardLocomotion(mgr, controller, slaves, msg, properties, dt);
}

void CAnimCtrlState_FlyerLocomotion::UpdateForwardLocomotion(CStateManager& mgr, CAnimationController& controller,
                                                             rstl::vector< CAnimationController* >& slaves,
                                                             EFSMStateMsg msg, const CFSMProperties& properties,
                                                             float dt) {
  switch (msg) {
  case kFSM_Activate:
    mForwardInfo = CForwardLocoAnimInfo(properties);
    mStateTime = 0.f;
    mAlternatives = 0;
    mState = mForwardInfo.mMinSpeed < mSpeed ? kFLS_Slow : kFLS_Idle;
    PlayLocomotionAnimations(mgr, properties, controller, slaves);
    if (dt > 0.f) {
      controller.FaceDirection(mgr, GetFaceDirection(controller), dt, dt);
    }
    mUpdated = false;
    break;
  case kFSM_Update:
    if (mUpdated) {
      if (mForwardInfo.mUseAlternatives && mAlternatives > 0) {
        controller.GetChar().DisableLoopingExt(controller.GetCurrentAnim());
      }
      mStateTime += dt;
      const EFlyerLocoState state =
          mForwardInfo.mMinSpeed * mForwardInfo.mMinSpeed <= controller.GetSteering().MagSquared() ? kFLS_Slow
                                                                                                  : kFLS_Idle;
      if (mState != state || controller.IsAnimOver()) {
        mState = state;
        PlayLocomotionAnimations(mgr, properties, controller, slaves);
      }
      if (dt > 0.f) {
        controller.FaceDirection(mgr, GetFaceDirection(controller), dt, dt);
      }
    }
    mUpdated = true;
    break;
  default:
    break;
  }
}

void CAnimCtrlState_FlyerLocomotion::UpdatePASForwardAnimation(CStateManager& mgr, CAnimationController& controller,
    EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  rstl::vector< CAnimationController* > slaves;
  UpdateForwardLocomotion(mgr, controller, slaves, msg, properties, dt);
}

void CAnimCtrlState_FlyerLocomotion::UpdateMasterSlaveForwardAnimation(
    CStateManager& mgr, CAnimationController& controller, rstl::vector< CAnimationController* >& slaves,
    EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  UpdateForwardLocomotion(mgr, controller, slaves, msg, properties, dt);
}

void CAnimCtrlState_FlyerLocomotion::UpdatePASMasterSlaveForwardAnimation(
    CStateManager& mgr, CAnimationController& controller, rstl::vector< CAnimationController* >& slaves,
    EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  UpdateForwardLocomotion(mgr, controller, slaves, msg, properties, dt);
}

void CAnimCtrlState_FlyerLocomotion::UpdateTimeScaledForwardAnimation(CStateManager& mgr, CAnimationController& controller,
    EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  rstl::vector< CAnimationController* > slaves;
  UpdateTimeScaledForwardLocomotion(mgr, controller, slaves, msg, properties, dt);
}

void CAnimCtrlState_FlyerLocomotion::UpdateTimeScaledForwardLocomotion(
    CStateManager& mgr, CAnimationController& controller, rstl::vector< CAnimationController* >& slaves,
    EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  switch (msg) {
  case kFSM_Activate: {
    mTimeScaledInfo = CFlyerTimeScaledLocoAnimInfo(mgr, controller, properties);
    mStateTime = 0.f;
    mAlternatives = 0;
    mState = mTimeScaledInfo.FindBestLocomotionState(controller.GetEntity().GetTransform(),
                                                     controller.GetSteering(), mSpeed);
    PlayTimeScaledLocomotionAnimation(mgr, controller, slaves, properties, mTimeScaledInfo, mSpeed);
    if (dt > 0.f) {
      controller.FaceDirection(mgr, GetFaceDirection(controller), dt, dt);
    }
    mUpdated = false;
    break;
  }
  case kFSM_Update:
    if (mUpdated) {
      if (mTimeScaledInfo.mUseAlternatives && mAlternatives > 0) {
        controller.GetChar().DisableLoopingExt(controller.GetCurrentAnim());
      }
      mStateTime += dt;
      const float speed = mTimeScaledInfo.mFastSpeed * controller.GetSteering().Magnitude();
      if (mStateTime >= mTimeScaledInfo.mMinStateTime || controller.IsAnimOver()) {
        const EFlyerLocoState state = mTimeScaledInfo.FindBestLocomotionState(
            controller.GetEntity().GetTransform(), controller.GetSteering(), speed);
        if (state != mState || controller.IsAnimOver()) {
          mState = state;
          PlayLocomotionAnimations(mgr, properties, controller, slaves);
        }
      }
      controller.MultiplyPlaybackRateForTimeScaling(
          GetTimeScaledLocoAnimPlaybackRate(mState, speed, mTimeScaledInfo));
      if (dt > 0.f) {
        controller.FaceDirection(mgr, GetFaceDirection(controller), dt, dt);
      }
    }
    mUpdated = true;
    break;
  default:
    break;
  }
}

void CAnimCtrlState_FlyerLocomotion::UpdatePASTimeScaledForwardAnimation(CStateManager& mgr, CAnimationController& controller,
    EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  rstl::vector< CAnimationController* > slaves;
  UpdateTimeScaledForwardLocomotion(mgr, controller, slaves, msg, properties, dt);
}

void CAnimCtrlState_FlyerLocomotion::UpdateMasterSlaveTimeScaledForwardAnimation(
    CStateManager& mgr, CAnimationController& controller, rstl::vector< CAnimationController* >& slaves,
    EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  UpdateTimeScaledForwardLocomotion(mgr, controller, slaves, msg, properties, dt);
}

void CAnimCtrlState_FlyerLocomotion::UpdatePASMasterSlaveTimeScaledForwardAnimation(
    CStateManager& mgr, CAnimationController& controller, rstl::vector< CAnimationController* >& slaves,
    EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  UpdateTimeScaledForwardLocomotion(mgr, controller, slaves, msg, properties, dt);
}

void CAnimCtrlState_FlyerLocomotion::PlayLocomotionAnimations(CStateManager& mgr, const CFSMProperties& properties,
                                                              CAnimationController& controller,
                                                              rstl::vector< CAnimationController* >& slaves) {
  {
    const CAnimationInfo info = GetLocomotionAnimationInfo(mState, properties, kAT_Master);
    const CPASSearchResult found = controller.ResolveAnimationIdFromInfo(mgr, info);
    mAlternatives = found.mOthers;
    if (mAlternatives == 0 && controller.GetChar().GetAnimMetaTypeById(found.second) == 0) {
      mAlternatives = 1;
    }
    controller.SetCurrentAnimation(CAnimationController::SAnimationParameters(
        CAnimPlaybackParms(found.second, rstl::optional_object< CVector2f >()), kLA_Yes, info.GetMirroring()));
  }

  const CAnimationInfo info = GetLocomotionAnimationInfo(mState, properties, kAT_Slave);
  CAnimationController::SAnimationParameters parameters(
      CAnimPlaybackParms(info.GetAnim(), rstl::optional_object< CVector2f >()), kLA_Yes, info.GetMirroring());
  for (rstl::vector< CAnimationController* >::iterator it = slaves.begin(); it != slaves.end(); ++it) {
    CAnimationController& slave = **it;
    if (info.GetParameters().valid()) {
      parameters.mParms = CAnimPlaybackParms(slave.ResolveAnimationId(mgr, *info.GetParameters()).second,
                                             rstl::optional_object< CVector2f >());
    }
    slave.RequestSlaveAnimation(parameters);
  }
  controller.CacheSlaveAnimation(info, parameters.mLoop);
}

void CAnimCtrlState_FlyerLocomotion::PlayTimeScaledLocomotionAnimation(
    CStateManager& mgr, CAnimationController& controller, rstl::vector< CAnimationController* >& slaves,
    const CFSMProperties& properties, const CFlyerTimeScaledLocoAnimInfo& info, float speed) {
  PlayLocomotionAnimations(mgr, properties, controller, slaves);
  controller.MultiplyPlaybackRateForTimeScaling(GetTimeScaledLocoAnimPlaybackRate(mState, speed, info));
}

float CAnimCtrlState_FlyerLocomotion::GetTimeScaledLocoAnimPlaybackRate(
    EFlyerLocoState state, float speed, const CFlyerTimeScaledLocoAnimInfo& info) const {
  // Without a lowest rate each begins where the slower one ends.
  switch (state) {
  case kFLS_Slow:
    if (info.mSlowSpeed > 0.f) {
      return CMath::Clamp(info.mMinSlowRate, speed / info.mSlowSpeed, info.mMaxSlowRate);
    }
    break;
  case kFLS_Medium:
    if (info.mMediumSpeed > 0.f) {
      const float slowest = info.mMinMediumRate > 0.f ? info.mMinMediumRate
                                                      : info.mMaxSlowRate * info.mSlowSpeed / info.mMediumSpeed;
      return CMath::Clamp(slowest, speed / info.mMediumSpeed, info.mMaxMediumRate);
    }
    break;
  case kFLS_Fast:
    if (info.mFastSpeed > 0.f) {
      const float slowest = info.mMinFastRate > 0.f ? info.mMinFastRate
                                                    : info.mMaxMediumRate * info.mMediumSpeed / info.mFastSpeed;
      return CMath::Clamp(slowest, speed / info.mFastSpeed, 1.f);
    }
    break;
  case kFLS_Ascend:
  case kFLS_Descend:
    if (info.mFastSpeed > 0.f) {
      return speed / info.mFastSpeed;
    }
    break;
  default:
    break;
  }
  return 1.f;
}

CAnimationInfo CAnimCtrlState_FlyerLocomotion::GetLocomotionAnimationInfo(EFlyerLocoState state,
                                                                          const CFSMProperties& properties,
                                                                          EAnimationTarget target) const {
  CAnimationInfo info(-1, kMM_None);
  if (properties.IsDataType(FSM_CRC("FlyerForwardLocomotion"))) {
    info = GetForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorFlyerForwardLocomotion::GetProperties(properties));
  } else if (properties.IsDataType(FSM_CRC("MasterSlaveFlyerForwardLocomotion"))) {
    info = GetMasterSlaveForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorMasterSlaveFlyerForwardLocomotion::GetProperties(properties), target);
  } else if (properties.IsDataType(FSM_CRC("PASFlyerForwardLocomotion"))) {
    info = GetForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorPASFlyerForwardLocomotion::GetProperties(properties));
  } else if (properties.IsDataType(FSM_CRC("PASMasterSlaveFlyerForwardLocomotion"))) {
    info = GetMasterSlaveForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion::GetProperties(properties), target);
  } else if (properties.IsDataType(FSM_CRC("FlyerTimeScaledForwardLocomotion"))) {
    info = GetTimeScaledForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorFlyerTimeScaledForwardLocomotion::GetProperties(properties));
  } else if (properties.IsDataType(FSM_CRC("MasterSlaveFlyerTimeScaledForwardLocomotion"))) {
    info = GetMasterSlaveTimeScaledForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion::GetProperties(properties), target);
  } else if (properties.IsDataType(FSM_CRC("PASFlyerTimeScaledForwardLocomotion"))) {
    info = GetTimeScaledForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion::GetProperties(properties));
  } else if (properties.IsDataType(FSM_CRC("PASMasterSlaveFlyerTimeScaledForwardLocomotion"))) {
    info = GetMasterSlaveTimeScaledForwardLocomotionAnimationInfo(
        state, *SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion::GetProperties(properties), target);
  }
  return info;
}

template < typename T >
const CAnimationInfo CAnimCtrlState_FlyerLocomotion::GetForwardLocomotionAnimationInfo(
    EFlyerLocoState state, const T& properties) const {
  CAnimationInfo info(-1, kMM_None);
  const EMirroringMode mirroring = EMirroringMode(properties.mMirroring);
  switch (state) {
  case kFLS_Slow:
    info = CAnimationInfo(properties.mForward, mirroring);
    break;
  case kFLS_Ascend:
    info = CAnimationInfo(properties.mAscend, mirroring);
    break;
  case kFLS_Descend:
    info = CAnimationInfo(properties.mDescend, mirroring);
    break;
  case kFLS_Idle:
  default:
    info = CAnimationInfo(properties.mIdle, mirroring);
    break;
  }
  return info;
}

template < typename T >
const CAnimationInfo CAnimCtrlState_FlyerLocomotion::GetMasterSlaveForwardLocomotionAnimationInfo(
    EFlyerLocoState state, const T& properties, EAnimationTarget target) const {
  CAnimationInfo info(-1, kMM_None);
  const EMirroringMode mirroring = EMirroringMode(properties.mMirroring);
  switch (state) {
  case kFLS_Slow:
    info = CAnimationInfo(target == kAT_Master ? properties.mForward : properties.mSlaveForward, mirroring);
    break;
  case kFLS_Ascend:
    info = CAnimationInfo(target == kAT_Master ? properties.mAscend : properties.mSlaveAscend, mirroring);
    break;
  case kFLS_Descend:
    info = CAnimationInfo(target == kAT_Master ? properties.mDescend : properties.mSlaveDescend, mirroring);
    break;
  case kFLS_Idle:
  default:
    info = CAnimationInfo(target == kAT_Master ? properties.mIdle : properties.mSlaveIdle, mirroring);
    break;
  }
  return info;
}

template < typename T >
const CAnimationInfo CAnimCtrlState_FlyerLocomotion::GetTimeScaledForwardLocomotionAnimationInfo(
    EFlyerLocoState state, const T& properties) const {
  CAnimationInfo info(-1, kMM_None);
  const EMirroringMode mirroring = EMirroringMode(properties.mMirroring);
  switch (state) {
  case kFLS_Idle:
    info = CAnimationInfo(properties.mIdle, mirroring);
    break;
  case kFLS_Slow:
    info = CAnimationInfo(properties.mSlow, mirroring);
    break;
  case kFLS_Medium:
    info = CAnimationInfo(properties.mMedium, mirroring);
    break;
  case kFLS_Fast:
    info = CAnimationInfo(properties.mFast, mirroring);
    break;
  case kFLS_Ascend:
    info = CAnimationInfo(properties.mAscend, mirroring);
    break;
  case kFLS_Descend:
    info = CAnimationInfo(properties.mDescend, mirroring);
    break;
  default:
    break;
  }
  return info;
}

template < typename T >
const CAnimationInfo CAnimCtrlState_FlyerLocomotion::GetMasterSlaveTimeScaledForwardLocomotionAnimationInfo(
    EFlyerLocoState state, const T& properties, EAnimationTarget target) const {
  CAnimationInfo info(-1, kMM_None);
  const EMirroringMode mirroring = EMirroringMode(properties.mMirroring);
  switch (state) {
  case kFLS_Idle:
    info = CAnimationInfo(target == kAT_Master ? properties.mIdle : properties.mSlaveIdle, mirroring);
    break;
  case kFLS_Slow:
    info = CAnimationInfo(target == kAT_Master ? properties.mSlow : properties.mSlaveSlow, mirroring);
    break;
  case kFLS_Medium:
    info = CAnimationInfo(target == kAT_Master ? properties.mMedium : properties.mSlaveMedium, mirroring);
    break;
  case kFLS_Fast:
    info = CAnimationInfo(target == kAT_Master ? properties.mFast : properties.mSlaveFast, mirroring);
    break;
  case kFLS_Ascend:
    info = CAnimationInfo(target == kAT_Master ? properties.mAscend : properties.mSlaveAscend, mirroring);
    break;
  case kFLS_Descend:
    info = CAnimationInfo(target == kAT_Master ? properties.mDescend : properties.mSlaveDescend, mirroring);
    break;
  default:
    break;
  }
  return info;
}
