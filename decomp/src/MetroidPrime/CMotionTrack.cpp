#include "MetroidPrime/CMotionTrack.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Typedefs/ScriptedMotionTimestamp/IScriptedMotionTimestamp.hpp"

namespace NScriptedMotion {
// Tells about the direction when the track had none before or another one.
static inline void TellDirection(IContext& context, const CMotionTrack& track,
                                 const rstl::optional_object< EDirection >& before) {
  const rstl::optional_object< EDirection > now = track.GetDirection();
  if (!now.valid() || (before.valid() && *before == *now)) {
    return;
  }
  switch (*now) {
  case kD_None:
    context.TrackMovesBothWays(track.GetTag());
    break;
  case kD_Forward:
    context.TrackMovesForward(track.GetTag());
    if (before.valid() && *before == kD_Reverse) {
      context.TrackChangedDirection(track.GetTag());
    }
    break;
  case kD_Reverse:
    context.TrackMovesInReverse(track.GetTag());
    if (before.valid() && *before == kD_Forward) {
      context.TrackChangedDirection(track.GetTag());
    }
    break;
  }
}

CMotionTrack::CMotionTrack(const SLdrScriptedMotionTrack& data)
: mPreviousTime(0.f), mParentDriven(false), mDecayedDriven(false) {
  SLdrScriptedMotionTrack::DeepCopyTo(data, mData);
  RefreshControls();
}

CMotionTrack::~CMotionTrack() {}

void CMotionTrack::RefreshFromScriptData(rstl::auto_ptr< CMotionTrack >& track, const SLdrScriptedMotionTrack& data) {
  if (track.get() == nullptr) {
    track = rstl::auto_ptr< CMotionTrack >(NEW CMotionTrack(data));
    return;
  }
  SLdrScriptedMotionTrack::DeepCopyTo(data, track->mData);
  track->RefreshControls();
}

void CMotionTrack::RefreshControls() {
  mControls.resize(mData.x20_.size());
  for (ulong i = 0; i < mControls.size(); ++i) {
    IScriptedMotionControl::RefreshFromScriptData(mControls[i], mData.x20_[i]);
  }
}

void CMotionTrack::Tick(IContext& context, float dt) {
  mPreviousTime = GetCurrentTime();
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    control->Tick(context, dt);
  }
}

// That of the longest control that moves.
float CMotionTrack::GetCurrentTime() const {
  float longest = 0.f;
  float time = 0.f;
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->IsDefiniteMotion() && control->IsMoving() && control->GetDuration() > longest) {
      longest = control->GetDuration();
      time = control->GetTime();
    }
  }
  return time;
}

void CMotionTrack::UpdateAndApplyMotion(IContext& context, CMovedObject& object) {
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    control->UpdateAndApplyMotion(context, object);
  }
}

void CMotionTrack::PostUpdate(IContext& context) {
  const float time = GetCurrentTime();
  if (IsSelfDriven()) {
    const float previous = mPreviousTime;
    const float duration = GetEffectiveDuration();
    context.TrackMoved(GetTag(), previous, time, duration, GetDirection());
  }
  const bool wasMoving = IsMoving();
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    control->PostUpdate(context);
  }
  if (wasMoving && !IsMoving()) {
    context.TrackStopped(GetTag());
  }
}

bool CMotionTrack::IsSelfDriven() const {
  if (mParentDriven || mDecayedDriven) {
    return false;
  }
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->IsOnlySelfDriven()) {
      return true;
    }
  }
  return false;
}

float CMotionTrack::GetEffectiveDuration() const {
  float duration = 0.f;
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->IsDefiniteMotion() && control->IsMoving()) {
      duration = CMath::FastMax(duration, control->GetDuration());
    }
  }
  return duration;
}

float CMotionTrack::GetAbsoluteDuration() const {
  float duration = 0.f;
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->IsDefiniteMotion()) {
      duration = CMath::FastMax(duration, control->GetDuration());
    }
  }
  return duration;
}

rstl::optional_object< EDirection > CMotionTrack::GetDirection() const {
  rstl::optional_object< EDirection > direction;
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->IsDefiniteMotion() && control->IsMoving()) {
      CombineDirections(direction, control->GetDirection());
    }
  }
  return direction;
}

bool CMotionTrack::IsMoving() const {
  if (mParentDriven || mDecayedDriven) {
    return true;
  }
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->IsMoving()) {
      return true;
    }
  }
  return false;
}

bool CMotionTrack::TrackStart(IContext& context, const SDriveTypeBundle& drive) {
  const rstl::optional_object< EDirection > before = GetDirection();
  const bool wasMoving = IsMoving();
  const SDriveTypeBundle& decayed = DecayDriveTypeBundle(drive);
  bool started = false;
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    started |= control->Start(context, decayed);
  }
  if (!wasMoving && IsMoving()) {
    context.TrackStarted(GetTag());
  }
  switch (drive.mType) {
  case kDT_Self:
    TellDirection(context, *this, before);
    break;
  case kDT_Parent:
    if (drive.mDecayed) {
      mDecayedDriven = true;
    } else {
      mParentDriven = true;
    }
    break;
  }
  return started;
}

bool CMotionTrack::TrackStop(IContext& context, const SDriveTypeBundle& drive) {
  const bool wasMoving = IsMoving();
  const SDriveTypeBundle& decayed = DecayDriveTypeBundle(drive);
  bool stopped = false;
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    stopped |= control->Stop(context, decayed);
  }
  if (wasMoving && !IsMoving()) {
    context.TrackStopped(GetTag());
  }
  if (drive.mType == kDT_Parent) {
    if (drive.mDecayed) {
      mDecayedDriven = false;
    } else {
      mParentDriven = false;
    }
  }
  return stopped;
}

bool CMotionTrack::TrackReset(IContext& context, const STimingData& timing) {
  const STimingData own = OverrideTimingData(context, timing);
  bool reset = false;
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    reset |= control->Reset(context, own);
  }
  return reset;
}

STimingData CMotionTrack::OverrideTimingData(IContext& context, const STimingData& timing) const {
  const SLdrScriptedMotionCommonDefiniteData& data = mData.mScriptedMotionCommonDefiniteData;
  STimingData own = timing;
  if (data.mOverrideInitialTime && data.mInitialTime) {
    const float duration = GetAbsoluteDuration();
    own.mTime = IScriptedMotionTimestamp::EvaluateTimestamp(
        context, duration, static_cast< const SLdrIScriptedMotionTimestamp& >(*data.mInitialTime));
  }
  if (data.mOverrideDirectionality) {
    own.mForward = !data.mScriptedMotionDirectionalityData.mReverse;
    own.mPingPong = data.mScriptedMotionDirectionalityData.mPingPong;
    own.mLoop = data.mScriptedMotionDirectionalityData.mLoop;
  }
  return own;
}

bool CMotionTrack::TrackSetDirection(IContext& context, EDirection direction) {
  const rstl::optional_object< EDirection > before = GetDirection();
  bool changed = false;
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->IsDefiniteMotion()) {
      changed |= control->SetDirection(context, direction);
    }
  }
  TellDirection(context, *this, before);
  return changed;
}

bool CMotionTrack::TrackReverseDirection(IContext& context) {
  const rstl::optional_object< EDirection > before = GetDirection();
  bool changed = false;
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->IsDefiniteMotion()) {
      changed |= control->ReverseDirection(context);
    }
  }
  TellDirection(context, *this, before);
  return changed;
}

bool CMotionTrack::TrackSetTime(IContext& context, float time) {
  const float before = GetCurrentTime();
  bool set = false;
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->IsDefiniteMotion()) {
      set |= control->SetTime(context, time);
    }
  }
  const float now = GetCurrentTime();
  if (!(__builtin_fabsf(before - now) < 0.00001f)) {
    context.TrackSetToTime(GetTag(), now);
  }
  return set;
}

SActionResult CMotionTrack::ControlStart(IContext& context, const CDataEnumValue& tag, const SDriveTypeBundle& drive) {
  SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const rstl::optional_object< EDirection > before = GetDirection();
  const bool wasMoving = IsMoving();
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->GetTag() == tag) {
      result.x0_ |= control->Start(context, drive);
      result.x1_ = true;
    }
  }
  if (!wasMoving && IsMoving()) {
    context.TrackStarted(GetTag());
  }
  if (drive.mType == kDT_Self) {
    TellDirection(context, *this, before);
  }
  return result;
}

SActionResult CMotionTrack::ControlStop(IContext& context, const CDataEnumValue& tag, const SDriveTypeBundle& drive) {
  SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const bool wasMoving = IsMoving();
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->GetTag() == tag) {
      result.x0_ |= control->Stop(context, drive);
      result.x1_ = true;
    }
  }
  if (wasMoving && !IsMoving()) {
    context.TrackStopped(GetTag());
  }
  return result;
}

SActionResult CMotionTrack::ControlReset(IContext& context, const CDataEnumValue& tag, const STimingData& timing) {
  SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const STimingData own = OverrideTimingData(context, timing);
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->GetTag() == tag) {
      result.x0_ |= control->Reset(context, own);
      result.x1_ = true;
    }
  }
  return result;
}

SActionResult CMotionTrack::ControlSetDirection(IContext& context, const CDataEnumValue& tag, EDirection direction) {
  SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const rstl::optional_object< EDirection > before = GetDirection();
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->GetTag() == tag) {
      result.x0_ |= control->SetDirection(context, direction);
      result.x1_ = true;
    }
  }
  TellDirection(context, *this, before);
  return result;
}

SActionResult CMotionTrack::ControlReverseDirection(IContext& context, const CDataEnumValue& tag) {
  SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  const rstl::optional_object< EDirection > before = GetDirection();
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->GetTag() == tag) {
      result.x0_ |= control->ReverseDirection(context);
      result.x1_ = true;
    }
  }
  TellDirection(context, *this, before);
  return result;
}

SActionResult CMotionTrack::ControlSetTime(IContext& context, const CDataEnumValue& tag,
                                           const SLdrIScriptedMotionTimestamp& timestamp) {
  SActionResult result = {false, false};
  if (tag == CDataEnumValue::Invalid()) {
    return result;
  }
  for (const rstl::auto_ptr< IScriptedMotionControl >& control : mControls) {
    if (control->GetTag() == tag) {
      const float duration = control->GetDuration();
      result.x0_ |=
          control->SetTime(context, IScriptedMotionTimestamp::EvaluateTimestamp(context, duration, timestamp));
      result.x1_ = true;
    }
  }
  return result;
}
} // namespace NScriptedMotion
