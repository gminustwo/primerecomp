#include "MetroidPrime/CMIDISequenceListV2.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "rstl/algorithm.hpp"

typedef CMIDISequenceListV2::CMIDITimelineSequenceInstance CSequenceInstance;

static const float skDefaultTempo = 120.f; // beats per minute

CMIDISequenceListV2::CMIDITimelineSequenceInstance::CMIDITimelineSequenceInstance(
    float offset, rstl::ncrc_ptr< CAudioMIDITimeline > timeline)
: CAudioMIDITimelineSequencer(offset, timeline)
, mCallback(this, &CMIDITimelineSequenceInstance::OnMIDIEvent)
, mRhythm(kSR_None)
, mPlaying(false) {}

inline void CMIDISequenceListV2::CMIDITimelineSequenceInstance::Send(const TSignalPtr& signal, CStateManager& mgr,
                                                                     const CMIDIEvent& event) {
  if (const TEventSignal* const listeners = signal.get()) {
    listeners->Send(mgr, event);
  }
}

inline rstl::single_ptr< ISlot >
CMIDISequenceListV2::CMIDITimelineSequenceInstance::Connect(TSignalPtr& signal, const TEventCallback& callback) {
  if (signal.get() == nullptr) {
    signal.reset(NEW TEventSignal());
  }
  return signal->Connect(callback);
}

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::OnMIDIEvent(void* mgr, const CMIDIEvent& event) {
  if (event.GetType() == CMIDIEvent::kT_System) {
    OnMIDISystemEvent(*static_cast< CStateManager* >(mgr), event);
    if (event.GetSystemEvent() == kSSE_Stopped) {
      mPlaying = false;
    }
  } else {
    OnMIDIChannelEvent(*static_cast< CStateManager* >(mgr), event);
  }
}

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::SetResource(CStateManager& mgr, IObjectStore* store,
                                                                     const CObjectTag& tag) {
  const bool hadSong = mMIDI.valid();
  SetMIDIResource(store, tag);
  if (mMIDI.valid()) {
    OnMIDISystemEvent(mgr, CMIDIEvent::FromSystemEvent(0, kSSE_Loading, 0.f, 0));
    OnMIDISystemEvent(mgr, CMIDIEvent::FromSystemEvent(0, kSSE_Loaded, 0.f, 0));
  } else if (hadSong) {
    OnMIDISystemEvent(mgr, CMIDIEvent::FromSystemEvent(mPulse, kSSE_Released, 0.f, 0));
  }
}

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::ReleaseResource(CStateManager& mgr) {
  if (mMIDI.valid()) {
    OnMIDISystemEvent(mgr, CMIDIEvent::FromSystemEvent(mPulse, kSSE_Released, 0.f, 0));
  }
  mMIDI.clear();
}

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::SetLoopMode(ELoopMode mode) { mLoopMode = mode; }

rstl::single_ptr< ISlot >
CMIDISequenceListV2::CMIDITimelineSequenceInstance::RegisterMIDIChannelSignal(uint channel, TEventCallback callback) {
  return Connect(mChannelSignals[channel], callback);
}

rstl::single_ptr< ISlot >
CMIDISequenceListV2::CMIDITimelineSequenceInstance::RegisterMIDISystemSignal(ESequenceRhythm rhythm,
                                                                             TEventCallback callback) {
  mRhythm = rhythm;
  return Connect(mSystemSignal, callback);
}

bool CMIDISequenceListV2::CMIDITimelineSequenceInstance::HasRegisteredSignals() const {
  if (IsConnected(mSystemSignal)) {
    return true;
  }
  for (const TSignalPtr& signal : mChannelSignals) {
    if (IsConnected(signal)) {
      return true;
    }
  }
  return false;
}

CAudioMIDITimeline* CMIDISequenceListV2::CMIDITimelineSequenceInstance::GetTimeline() const { return mTimeline.get(); }

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::StartAtTime(CStateManager& mgr, float time) {
  mPlaying = true;
  CAudioMIDITimelineSequencer::StartAtTime(time);
  OnMIDISystemEvent(mgr, CMIDIEvent::FromSystemEvent(0, kSSE_Started, time, 0));
}

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::Stop(CStateManager& mgr) {
  OnMIDISystemEvent(mgr, CMIDIEvent::FromSystemEvent(mPulse, kSSE_Stopped, 0.f, 0));
  mPlaying = false;
}

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::Pause(CStateManager& mgr) {
  OnMIDISystemEvent(mgr, CMIDIEvent::FromSystemEvent(mPulse, kSSE_Paused, 0.f, 0));
  mPlaying = false;
}

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::RestartAtTime(CStateManager& mgr, float time) {
  mPlaying = true;
  CAudioMIDITimelineSequencer::StartAtTime(time);
  OnMIDISystemEvent(mgr, CMIDIEvent::FromSystemEvent(0, kSSE_Started, time, 0));
}

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::AdvanceToTimeline(CStateManager& mgr) {
  if (!mPlaying || !Active()) {
    return;
  }
  const CAudioMIDITimeline& timeline = *mTimeline;
  const float time = timeline.GetTime();
  if (mRhythm != kSR_None) {
    const float before = mTime;
    const CMIDIEvent::TRhythm rhythm = timeline.RhythmBetween(before, time, mRhythm);
    if (rhythm.GetBits() != 0) {
      OnMIDIEvent(&mgr, CMIDIEvent::FromRhythm(0, rhythm, timeline.LastBeatTime(before, mRhythm)));
    }
  }
  AdvanceToTime(time, &mgr, mCallback);
}

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::OnMIDIChannelEvent(CStateManager& mgr,
                                                                            const CMIDIEvent& event) {
  Send(mChannelSignals[event.GetChannel()], mgr, event);
  Send(mChannelSignals[0], mgr, event);
}

void CMIDISequenceListV2::CMIDITimelineSequenceInstance::OnMIDISystemEvent(CStateManager& mgr,
                                                                           const CMIDIEvent& event) {
  Send(mSystemSignal, mgr, event);
}

CMIDISequenceListV2::CMIDISequenceListV2(int count)
: mTag(CObjectTag::Invalid())
, mTimeline(rstl::make_ncrc_ptr< CAudioMIDITimeline >(skDefaultTempo, CAudioMIDI::CTimeSignature(4, 4)))
, mState(kS_Stopped) {
  mSequences.reserve(count);
}

void CMIDISequenceListV2::InitTimeZeroSequence() {
  if (uint(mSequences.capacity()) < uint(mSequences.size() + 1)) {
    mSequences.reserve(mSequences.capacity() + 2);
  }
  mSequences.push_back(
      rstl::single_ptr< CMIDITimelineSequenceInstance >(NEW CMIDITimelineSequenceInstance(0.f, mTimeline)));
}

rstl::single_ptr< ISlot >
CMIDISequenceListV2::RegisterMIDIChannelCallback(CStateManager& mgr, float offset, uint channel,
                                                 TFunctorR< void, CStateManager&, const CMIDIEvent& > callback) {
  return GetTimeDelaySequence(mgr, offset)->RegisterMIDIChannelSignal(channel, callback);
}

// It compares when they started, not their offsets.
CMIDISequenceListV2::CMIDITimelineSequenceInstance* CMIDISequenceListV2::GetTimeDelaySequence(CStateManager& mgr,
                                                                                             float offset) {
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    if (sequence->GetStartTime() == offset) {
      return sequence.get();
    }
  }
  CullMIDISequences();
  const uint wanted = mSequences.size() + 1;
  if (uint(mSequences.capacity()) < wanted) {
    uint room = mSequences.capacity() != 0 ? mSequences.capacity() * 2 : 1;
    while (room < wanted) {
      room *= 2;
    }
    mSequences.reserve(room);
  }
  mSequences.push_back(
      rstl::single_ptr< CMIDITimelineSequenceInstance >(NEW CMIDITimelineSequenceInstance(offset, mTimeline)));
  CMIDITimelineSequenceInstance* const added = mSequences.back().get();
  added->SetResource(mgr, gpResourceStore, mTag);
  if (mState == kS_Playing) {
    added->StartAtTime(mgr, mTimeline->GetTime());
  }
  return added;
}

rstl::single_ptr< ISlot >
CMIDISequenceListV2::RegisterMIDISystemCallback(CStateManager& mgr, float offset, ESequenceRhythm rhythm,
                                                TFunctorR< void, CStateManager&, const CMIDIEvent& > callback) {
  CMIDITimelineSequenceInstance* const sequence = GetTimeDelaySequence(mgr, offset);
  rstl::single_ptr< ISlot > connection = sequence->RegisterMIDISystemSignal(rhythm, callback);
  const CAudioMIDI::CPerformanceMessage tempo =
      CAudioMIDI::CPerformanceMessage::FromPulseLength(mTimeline->GetMapForTime(0.f).mBeatDuration);
  const CAudioMIDI::CPerformanceMessage signature =
      CAudioMIDI::CPerformanceMessage::FromTimeSignature(mTimeline->GetMapForTime(0.f).mTimeSignature);
  const uint pulse = sequence->GetPulse();
  callback(mgr, CMIDIEvent::FromSystemEvent(pulse, kSSE_PulseLength, 0.f, tempo.Encode()));
  callback(mgr, CMIDIEvent::FromSystemEvent(pulse, kSSE_TimeSignature, 0.f, signature.Encode()));
  return connection;
}

// The one without a delay stays, and all that somebody listens to.
void CMIDISequenceListV2::CullMIDISequences() {
  const auto unused = [](const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence) {
    return sequence.get() == nullptr ||
           (!(__builtin_fabsf(sequence->GetStartTime()) < 1e-5f) && !sequence->HasRegisteredSignals());
  };
  mSequences.erase(rstl::remove_if(mSequences.begin(), mSequences.end(), unused), mSequences.end());
}

void CMIDISequenceListV2::Clear() { mSequences.clear(); }

void CMIDISequenceListV2::SendEvent(CStateManager& mgr, const CMIDIEvent& event) {
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->OnMIDIEvent(&mgr, event);
  }
}

// It sends pulse 0.
void CMIDISequenceListV2::SendEventWithLastPulse(CStateManager& mgr, const CMIDIEvent& event) {
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->OnMIDIEvent(&mgr, CMIDIEvent(event.GetType(), event.GetChannel(), 0, event.GetData(), event.GetTime()));
  }
}

void CMIDISequenceListV2::SetResource(CStateManager& mgr, IObjectStore* store, const CObjectTag& tag) {
  if (tag == mTag) {
    return;
  }
  mTag = tag;
  if (tag == CObjectTag::Invalid()) {
    mTimeline->SetTempo(skDefaultTempo, CAudioMIDI::CTimeSignature(4, 4));
  } else {
    const TLockedToken< CAudioMIDI > midi(store->GetObj(mTag));
    mTimeline->SetFromMIDI(**midi);
  }
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->SetResource(mgr, store, tag);
  }
}

void CMIDISequenceListV2::SetLoopMode(CAudioMIDITimelineSequencer::ELoopMode mode) {
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->SetLoopMode(mode);
  }
}

void CMIDISequenceListV2::ReleaseResource(CStateManager& mgr) {
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->ReleaseResource(mgr);
  }
  mTag = CObjectTag::Invalid();
}

bool CMIDISequenceListV2::PlayingMIDIDData() const {
  return (!mSequences.empty() && mSequences[0].get() != nullptr) || !(mTag == CObjectTag::Invalid());
}

inline const CMIDISequenceListV2::CMIDITimelineSequenceInstance* CMIDISequenceListV2::FindSequence(float offset) const {
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    if (sequence.get() != nullptr && sequence->GetStartTime() == offset) {
      return sequence.get();
    }
  }
  return nullptr;
}

// Without a song it gives half a beat a minute.
float CMIDISequenceListV2::GetTempoFromMIDI(float offset) const {
  if (const CMIDITimelineSequenceInstance* const sequence = FindSequence(offset)) {
    return sequence->GetTimeline()->GetMapForTime(sequence->GetTime()).mBeatsPerSecond * 60.f;
  }
  return 0.5f;
}

CAudioMIDI::CKeySignature CMIDISequenceListV2::GetKeySignature(float) const { return CAudioMIDI::CKeySignature(); }

CAudioMIDI::CTimeSignature CMIDISequenceListV2::GetTimeSignature(float offset) const {
  if (const CMIDITimelineSequenceInstance* const sequence = FindSequence(offset)) {
    return sequence->GetTimeline()->GetMapForTime(sequence->GetTime()).mTimeSignature;
  }
  return CAudioMIDI::CTimeSignature(4, 4);
}

CMIDIEvent CMIDISequenceListV2::GetLastEvent(float offset, uint channel, CMIDIEvent::EType type) const {
  if (const CMIDITimelineSequenceInstance* const sequence = FindSequence(offset)) {
    return sequence->CAudioMIDITimelineSequencer::GetLastEvent(channel, type);
  }
  return CMIDIEvent(CMIDIEvent::kT_None);
}

float CMIDISequenceListV2::TimeUntilNextBeat(float offset, ESequenceRhythm rhythm) {
  if (const CMIDITimelineSequenceInstance* const sequence = FindSequence(offset)) {
    return sequence->GetTimeline()->NextBeatTime(sequence->GetTime(), rhythm) - sequence->GetTime();
  }
  return 0.f;
}

float CMIDISequenceListV2::TimeSinceLastBeat(float offset, ESequenceRhythm rhythm) {
  if (const CMIDITimelineSequenceInstance* const sequence = FindSequence(offset)) {
    const float time = sequence->GetTime();
    return time - sequence->GetTimeline()->LastBeatTime(time, rhythm);
  }
  return 0.f;
}

void CMIDISequenceListV2::Start(CStateManager& mgr, ESequenceRhythm rhythm) {
  const float time = mTimeline->NextBeatTime(mTimeline->GetTime(), rhythm);
  mState = kS_Playing;
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->StartAtTime(mgr, time);
  }
}

// It finds the next beat, but doesn't wait for it.
void CMIDISequenceListV2::Stop(CStateManager& mgr, ESequenceRhythm rhythm) {
  mTimeline->NextBeatTime(mTimeline->GetTime(), rhythm);
  mState = kS_Stopped;
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->Stop(mgr);
  }
}

void CMIDISequenceListV2::Pause(CStateManager& mgr, ESequenceRhythm rhythm) {
  mTimeline->NextBeatTime(mTimeline->GetTime(), rhythm);
  mState = kS_Stopped;
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->Pause(mgr);
  }
}

void CMIDISequenceListV2::Restart(CStateManager& mgr, ESequenceRhythm rhythm) {
  const float time = mTimeline->NextBeatTime(mTimeline->GetTime(), rhythm);
  mState = kS_Playing;
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->RestartAtTime(mgr, time);
  }
}

void CMIDISequenceListV2::Advance(CStateManager& mgr) {
  if (mState != kS_Playing) {
    return;
  }
  for (const rstl::single_ptr< CMIDITimelineSequenceInstance >& sequence : mSequences) {
    sequence->AdvanceToTimeline(mgr);
  }
}
