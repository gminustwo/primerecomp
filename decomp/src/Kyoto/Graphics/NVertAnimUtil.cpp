#include "Kyoto/Graphics/NVertAnimUtil.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NVertAnimUtil {
namespace {
inline float fraction(float v) { return v - __builtin_floorf(v); }
// Up from 0 to 1 and back again while v goes from 0 to 2.
inline float triangle(float v) {
  const float half = v * 0.5f;
  return __builtin_fabsf(__builtin_floorf(half + 0.5f) - half) * 2.f;
}
} // namespace

SClipRange::SClipRange() : mStart(0.f), mEnd(0.f), mRate(0.f) {}

SClipRange::SClipRange(const rstl::string& name, float start, float end, float rate)
: mName(name), mStart(start), mEnd(end), mRate(rate) {}

SClipRange::SClipRange(CInputStream& in)
: mName(in, rstl::string::kSF_LengthPrefixed)
, mStart(in.Get< float >())
, mEnd(in.Get< float >())
, mRate(in.Get< float >()) {}

void SClipRange::PutTo(COutputStream& out) const {
  mName.PutTo(out);
  out.WriteReal32(mStart);
  out.WriteReal32(mEnd);
  out.WriteReal32(mRate);
}

SPhaseValue::SPhaseValue() : mValue(0.f), mUnits(kPU_Seconds) {}

SPhaseValue::SPhaseValue(float value, EPhaseUnits units) : mValue(value), mUnits(units) {}

CClipSimulation::CClipSimulation()
: mStart(0.f)
, mEnd(0.f)
, mLength(0.f)
, mRate(0.f)
, mState(kPS_Stopped)
, mWrapMode(kPWM_None)
, mPlayRate(0.f)
, mTime(0.f)
, mCoord(0.f) {}

CClipSimulation::CClipSimulation(float coord)
: mStart(0.f)
, mEnd(0.f)
, mLength(0.f)
, mRate(0.f)
, mState(kPS_Stopped)
, mWrapMode(kPWM_None)
, mPlayRate(0.f)
, mTime(coord)
, mCoord(coord) {}

CClipSimulation::CClipSimulation(SClipRange range, EPlayDirection direction, EPlayWrapMode wrap, float playRate,
                                 const SPhaseValue& phase)
: CClipSimulation() {
  mStart = range.mStart;
  mEnd = range.mEnd;
  mLength = mEnd - mStart;
  mRate = range.mRate;
  mPlayRate = playRate;
  const bool still = mLength <= 0.f || playRate <= 0.f;
  mState = still ? kPS_Stopped : BuildInitialPlayState(direction);
  mWrapMode = still ? kPWM_None : wrap;
  float offset = 0.f;
  if (phase.mUnits == kPU_Phase) {
    offset = mLength * phase.mValue;
  } else if (phase.mUnits == kPU_Seconds) {
    offset = phase.mValue * mRate;
  }
  float time = mStart;
  if (direction == kPD_Backward) {
    time = mEnd + -1.1920929e-07f - offset;
  } else if (direction == kPD_Forward) {
    time = offset + mStart;
  }
  mTime = Wrap(mWrapMode, time, mStart, mEnd);
  mCoord = mTime;
}

CClipSimulation::EPlayState CClipSimulation::BuildInitialPlayState(EPlayDirection direction) {
  switch (direction) {
  case kPD_Forward:
    return kPS_StartForward;
  case kPD_Backward:
    return kPS_StartBackward;
  default:
    return kPS_Stopped;
  }
}

float CClipSimulation::Wrap(EPlayWrapMode mode, float value, float min, float max) {
  switch (mode) {
  case kPWM_Clamp:
    return CMath::Clamp(min, value, max);
  case kPWM_Loop: {
    const float length = max - min;
    return length * fraction((value - min) / length) + min;
  }
  case kPWM_PingPong: {
    const float length = max - min;
    return length * triangle((value - min) / length) + min;
  }
  case kPWM_PingPongOnce: {
    const float length = max - min;
    const float inside = CMath::Clamp(min, value, length + length + min);
    return length * triangle((inside - min) / length) + min;
  }
  default:
    return value;
  }
}

TSimulateResult CClipSimulation::Simulate(const TSimulateFlags& flags, float dt) {
  // The first time it stays where it starts.
  switch (mState) {
  case kPS_StartForward:
    mState = kPS_Forward;
    break;
  case kPS_StartBackward:
    mState = kPS_Backward;
    break;
  case kPS_Backward:
    mTime -= mPlayRate * dt * mRate;
    break;
  case kPS_Forward:
    mTime += mPlayRate * dt * mRate;
    break;
  default:
    break;
  }
  bool ended = false;
  switch (mWrapMode) {
  case kPWM_Clamp:
    ended = !(mStart <= mTime && mTime <= mEnd);
    if (ended) {
      Stop();
    }
    mTime = CMath::Clamp(mStart, mTime, mEnd);
    mCoord = mTime;
    break;
  case kPWM_Loop: {
    ended = !(mStart <= mTime && mTime <= mEnd);
    if (ended && flags.Has(kSF_StopAtEnd)) {
      mTime = CMath::Clamp(mStart, mTime, mEnd);
      Stop();
    } else {
      const float length = mEnd - mStart;
      mTime = mStart + length * fraction((mTime - mStart) / length);
    }
    mCoord = mTime;
    break;
  }
  case kPWM_PingPong: {
    const float end = mStart + mLength * 2.f;
    ended = !(mStart <= mTime && mTime <= end);
    if (ended && flags.Has(kSF_StopAtEnd)) {
      mTime = CMath::Clamp(mStart, mTime, end);
      Stop();
    } else {
      const float length = end - mStart;
      mTime = mStart + length * fraction((mTime - mStart) / length);
    }
    mCoord = mStart + (mEnd - mStart) * triangle((mTime - mStart) / (mEnd - mStart));
    break;
  }
  case kPWM_PingPongOnce: {
    const float end = mStart + mLength * 2.f;
    ended = !(mStart <= mTime && mTime <= end);
    if (ended) {
      Stop();
    }
    mTime = CMath::Clamp(mStart, mTime, end);
    mCoord = mStart + (mEnd - mStart) * triangle((mTime - mStart) / (mEnd - mStart));
    break;
  }
  default:
    break;
  }
  TSimulateResult result;
  result.Set(kSR_End, ended);
  return result;
}

float CClipSimulation::GetCoord() const { return mCoord; }

void CClipSimulation::Stop() {
  mState = kPS_Stopped;
  mWrapMode = kPWM_None;
}

bool CClipSimulation::IsStopped() const { return mState == kPS_Stopped; }

CClipSimulationQueue::SClipQueueItem::SClipQueueItem()
: mClip(0), mPlaylistIndex(0), mDirection(kPD_Forward), mWrapMode(kPWM_Clamp), mPlayRate(1.f) {}

CClipSimulationQueue::SClipQueueItem::SClipQueueItem(uint clip, uint playlistIndex, EPlayDirection direction,
                                                     EPlayWrapMode wrap, float playRate, const SPhaseValue& phase)
: mClip(clip)
, mPlaylistIndex(playlistIndex)
, mDirection(direction)
, mWrapMode(wrap)
, mPlayRate(playRate)
, mPhase(phase) {}

CClipSimulationQueue::CClipSimulationQueue() : mActiveClip(0), mActivePlaylistIndex(0) {}

CClipSimulationQueue::CClipSimulationQueue(const rstl::memory_array< SClipRange >& clips)
: mClips(clips), mActiveClip(0), mActivePlaylistIndex(0) {}

CClipSimulationQueue::CClipSimulationQueue(CClipSimulationQueue&& other) = default;

CClipSimulationQueue::CClipSimulationQueue(const CClipSimulationQueue& other) = default;

CClipSimulationQueue::~CClipSimulationQueue() {}

CClipSimulationQueue& CClipSimulationQueue::operator=(CClipSimulationQueue&& other) = default;

CClipSimulationQueue& CClipSimulationQueue::operator=(const CClipSimulationQueue& other) = default;

TSimulateResult CClipSimulationQueue::Simulate(float dt) {
  const bool next = mSimulation.IsStopped() && !mQueue.empty();
  if (next) {
    const SClipQueueItem& item = mQueue.front();
    ActivateAnim(item.mClip, item.mPlaylistIndex, item.mDirection, item.mWrapMode, item.mPlayRate, item.mPhase);
    mQueue.pop_front();
  }
  TSimulateFlags flags;
  flags.Set(kSF_StopAtEnd, !mQueue.empty());
  TSimulateResult result = mSimulation.Simulate(flags, dt);
  if (next) {
    result.Set(kSR_NextClip, true);
  }
  return result;
}

void CClipSimulationQueue::ActivateAnim(uint clip, uint playlistIndex, EPlayDirection direction, EPlayWrapMode wrap,
                                        float playRate, const SPhaseValue& phase) {
  mActiveClip = clip;
  if (playlistIndex != uint(-1)) {
    mActivePlaylistIndex = playlistIndex;
  }
  mSimulation = CClipSimulation(mClips[clip], direction, wrap, playRate, phase);
}

float CClipSimulationQueue::GetCoord() const { return mSimulation.GetCoord(); }

void CClipSimulationQueue::Stop() {
  mSimulation.Stop();
  mQueue.clear();
}

bool CClipSimulationQueue::IsStopped() const { return mSimulation.IsStopped() && mQueue.empty(); }

uint CClipSimulationQueue::GetActiveClipIndex() const { return mActiveClip; }

uint CClipSimulationQueue::GetActivePlaylistIndex() const { return mActivePlaylistIndex; }

void CClipSimulationQueue::PlayAnim(uint clip, uint playlistIndex, EPlayDirection direction, EPlayWrapMode wrap,
                                    float playRate, const SPhaseValue& phase) {
  mQueue.clear();
  ActivateAnim(clip, playlistIndex, direction, wrap, playRate, phase);
}

void CClipSimulationQueue::QueueAnim(uint clip, uint playlistIndex, EPlayDirection direction, EPlayWrapMode wrap,
                                     float playRate, const SPhaseValue& phase) {
  mQueue.push_back(SClipQueueItem(clip, playlistIndex, direction, wrap, playRate, phase));
}

void CClipSimulationQueue::SetPhase(uint clip, EPlayDirection direction, EPlayWrapMode wrap, const SPhaseValue& phase) {
  PlayAnim(clip, uint(-1), direction, wrap, 0.f, phase);
}

void CClipSimulationQueue::SetDynamicPlayRate(float rate) {
  for (rstl::circular_buffer< SClipQueueItem >::iterator it = mQueue.begin(); it != mQueue.end(); ++it) {
    (*it).mPlayRate = rate;
  }
  mSimulation.SetPlayRate(rate);
}
} // namespace NVertAnimUtil
