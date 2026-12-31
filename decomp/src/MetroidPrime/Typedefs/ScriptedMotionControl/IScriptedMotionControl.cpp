#include "MetroidPrime/Typedefs/ScriptedMotionControl/IScriptedMotionControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionDirectionalityData.hpp"
#include "MetroidPrime/Typedefs/ScriptedMotionTimestamp/IScriptedMotionTimestamp.hpp"
#include "libm.h"

IScriptedMotionControl::IScriptedMotionControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties), mPreviousTime(0.f), mSelfDriven(false), mParentDriven(false), mDecayedDriven(false) {}

IScriptedMotionControl::~IScriptedMotionControl() {}

TYPEDEF_INTERFACE_SOURCE(ScriptedMotionControl)

using namespace NScriptedMotion;

static inline bool IsNear(float a, float b) { return __builtin_fabsf(a - b) < 0.00001f; }

void IScriptedMotionControl::Tick(IContext& context, float dt) {
  if (!IsDriven()) {
    return;
  }
  if (IsDefiniteMotion() && !mParentDriven && !mDecayedDriven) {
    mPreviousTime = mTiming.mTime;
    const float step = mTiming.mForward ? dt : -dt;
    const float duration = GetDuration();
    mTiming.mTime = CMath::Clamp(0.f, step + mPreviousTime, duration);
    dt = __builtin_fabsf(mTiming.mTime - mPreviousTime);
  }
  InternalTick(context, dt);
}

// At the end it stops, turns around or begins again.
void IScriptedMotionControl::PostUpdate(IContext& context) {
  if (mParentDriven || mDecayedDriven || !mSelfDriven || !IsDefiniteMotion()) {
    return;
  }
  const float duration = GetDuration();
  const float time = mTiming.mTime;
  const CDataEnumValue& tag = GetTag();
  const float previous = mPreviousTime;
  context.ControlMoved(tag, previous, time, duration, GetDirection());
  bool stops = true;
  if (mTiming.mPingPong) {
    if (IsNear(time, duration) && !IsNear(mPreviousTime, duration) ||
        IsNear(time, 0.f) && !IsNear(mPreviousTime, 0.f)) {
      mTiming.mForward = !mTiming.mForward;
    }
    stops = false;
  }
  if (mTiming.mLoop) {
    const bool atEnd = __builtin_fabsf(mTiming.mForward ? time - duration : time) < 0.00001f;
    mTiming.mTime = atEnd ? (mTiming.mForward ? 0.f : duration) : time;
    return;
  }
  mTiming.mTime = time;
  if (stops && (mTiming.mForward ? IsNear(time, duration) : IsNear(time, 0.f))) {
    Stop(context, SDriveTypeBundle::CreateFromDriveType(kDT_Self));
  }
}

EDirection IScriptedMotionControl::GetDirection() const {
  if (!IsDefiniteMotion()) {
    return kD_None;
  }
  return mTiming.mForward ? kD_Forward : kD_Reverse;
}

bool IScriptedMotionControl::Stop(IContext& context, const SDriveTypeBundle& drive) {
  switch (drive.mType) {
  case kDT_Self:
    if (!mSelfDriven) {
      return false;
    }
    mSelfDriven = false;
    break;
  case kDT_Parent:
    // The game has these two the other way around than Start().
    if (drive.mDecayed) {
      if (!mDecayedDriven) {
        return false;
      }
      mDecayedDriven = false;
    } else {
      if (!mParentDriven) {
        return false;
      }
      mParentDriven = false;
    }
    break;
  default:
    return false;
  }
  if (!IsDriven()) {
    context.ControlStopped(GetTag());
  }
  return true;
}

bool IScriptedMotionControl::Start(IContext& context, const SDriveTypeBundle& drive) {
  const bool wasDriven = IsDriven();
  switch (drive.mType) {
  case kDT_Self:
    if (mSelfDriven) {
      return false;
    }
    mSelfDriven = true;
    if (IsDefiniteMotion() && !mParentDriven && !mDecayedDriven) {
      const bool forward = mTiming.mForward;
      const CDataEnumValue& tag = GetTag();
      if (forward) {
        context.ControlMovesForward(tag);
      } else {
        context.ControlMovesInReverse(tag);
      }
    }
    break;
  case kDT_Parent:
    if (drive.mDecayed) {
      if (mParentDriven) {
        return false;
      }
      mParentDriven = true;
    } else {
      if (mDecayedDriven) {
        return false;
      }
      mDecayedDriven = true;
    }
    break;
  default:
    return false;
  }
  if (!wasDriven) {
    context.ControlStarted(GetTag());
  }
  return true;
}

bool IScriptedMotionControl::Reset(IContext& context, const STimingData& timing) {
  if (IsDefiniteMotion()) {
    mTiming = timing;
    if (const SLdrIScriptedMotionTimestamp* time = GetInitialTimeForOverride()) {
      mTiming.mTime = IScriptedMotionTimestamp::EvaluateTimestamp(context, GetDuration(), *time);
    }
    if (const SLdrScriptedMotionDirectionalityData* directionality = GetDirectionalityDataForOverride()) {
      mTiming.mForward = !directionality->mReverse;
      mTiming.mPingPong = directionality->mPingPong;
      mTiming.mLoop = directionality->mLoop;
    }
    SetTime(context, mTiming.mTime);
  }
  InternalReset(context);
  return true;
}

bool IScriptedMotionControl::SetTime(IContext& context, float time) {
  if (!IsDefiniteMotion()) {
    return false;
  }
  const float previous = mTiming.mTime;
  const float duration = GetDuration();
  const float now = mTiming.mLoop ? fmodf(time, duration) : CMath::Clamp(0.f, time, duration);
  mTiming.mTime = now;
  if (!IsNear(previous, now)) {
    context.ControlSetToTime(GetTag(), now);
  }
  return true;
}

bool IScriptedMotionControl::SetDirection(IContext& context, EDirection direction) {
  if (!IsDefiniteMotion()) {
    return false;
  }
  const bool wasForward = mTiming.mForward;
  bool changed = false;
  switch (direction) {
  case kD_Forward:
    if (!wasForward) {
      mTiming.mForward = true;
      context.ControlMovesForward(GetTag());
      changed = true;
    }
    break;
  case kD_Reverse:
    if (wasForward) {
      mTiming.mForward = false;
      context.ControlMovesInReverse(GetTag());
      changed = true;
    }
    break;
  default:
    return false;
  }
  if (mTiming.mForward != wasForward) {
    context.ControlChangedDirection(GetTag());
  }
  return changed;
}

bool IScriptedMotionControl::ReverseDirection(IContext& context) {
  if (!IsDefiniteMotion()) {
    return false;
  }
  const bool wasForward = mTiming.mForward;
  mTiming.mForward = !wasForward;
  const CDataEnumValue& tag = GetTag();
  if (wasForward) {
    context.ControlMovesInReverse(tag);
  } else {
    context.ControlMovesForward(tag);
  }
  context.ControlChangedDirection(GetTag());
  return true;
}
void IScriptedMotionControl::InternalTick(NScriptedMotion::IContext& context, float dt) {}

void IScriptedMotionControl::InternalReset(NScriptedMotion::IContext& context) {}
