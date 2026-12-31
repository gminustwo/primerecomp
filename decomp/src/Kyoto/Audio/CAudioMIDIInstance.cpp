#include "Kyoto/Audio/CAudioMIDIInstance.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/CAxalVoice.hpp"
#include "Kyoto/Audio/NMIDIRhythm.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

void CNoteEventAccumulator::Handle(const CMIDIEvent& event) {
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn:
  case CMIDIEvent::kT_NoteOff: {
    const ulong needed = ulong(long(mEvents.size()) + 1);
    if (ulong(uint(mEvents.capacity())) < needed) {
      uint capacity = mEvents.capacity() == 0 ? 1 : mEvents.capacity() * 2;
      while (capacity < needed) {
        capacity *= 2;
      }
      mEvents.reserve(capacity);
    }
    mEvents.push_back(event);
    break;
  }
  default:
    break;
  }
}

CMIDIAccumulation::CMIDIAccumulation() : mRhythm(), mPulse(0), mPitch(), mControllers(), mNotes() {}

void CMIDIAccumulation::Reset() {
  mRhythm = CMIDIEvent::TRhythm();
  mPulse = 0;
  for (uint channel = 0; channel < kChannels; ++channel) {
    mPitch[channel] = 0;
    for (uint controller = 0; controller < 128; ++controller) {
      mControllers[channel][controller] = 0;
    }
  }
  ClearNotes();
}

void CMIDIAccumulation::ClearNotes() {
  for (rstl::array< CAudioMIDI::SNote, 128 >& notes : mNotes) {
    for (CAudioMIDI::SNote& note : notes) {
      note.mVelocity = 0;
    }
  }
}

void CMIDIAccumulation::StopNotes(CAudioMIDIInstance& instance) {
  for (rstl::array< CAudioMIDI::SNote, 128 >& notes : mNotes) {
    for (CAudioMIDI::SNote& note : notes) {
      if (note.mVelocity != 0) {
        instance.NotifyEvent(CMIDIEvent::FromNoteOff(0, note, 0.f));
        note.mVelocity = 0;
      }
    }
  }
}

void CAudioMIDIInstance::NotifyEvent(const CMIDIEvent& event) {
  if (mNotify && (event.GetType() == CMIDIEvent::kT_System || event.GetChannel() != 0)) {
    mEventSignal.Send(event);
    mLastNotifiedPulse = event.GetPulse();
    rstl::vector< CMIDIEvent >& last = mLastEvents[(signed char)(event.GetType())];
    if (last.size() != int(CMIDIAccumulation::kChannels)) {
      last.resize(CMIDIAccumulation::kChannels, CMIDIEvent(CMIDIEvent::kT_None));
    }
    last[event.GetChannel()] = event;
    last[0] = event;
  }
  mAllEventsSignal.Send(event);
}

void CMIDIAccumulation::Handle(const CMIDIEvent& event) {
  if (event.GetPulse() != mPulse) {
    ClearRhythm();
  }
  switch (event.GetType()) {
  case CMIDIEvent::kT_NoteOn: {
    const CAudioMIDI::SNote note = event.GetNote();
    mNotes[note.mChannel][note.mKey] = note;
    break;
  }
  case CMIDIEvent::kT_NoteOff: {
    const CAudioMIDI::SNote note = event.GetNote();
    mNotes[note.mChannel][note.mKey].mVelocity = 0;
    break;
  }
  case CMIDIEvent::kT_CC:
    mControllers[event.GetChannel()][event.GetController()] = uchar(event.GetData());
    break;
  case CMIDIEvent::kT_Pitch:
    mPitch[event.GetChannel()] = ushort(event.GetData());
    break;
  case CMIDIEvent::kT_System:
    if (event.GetSystemEvent() == kSSE_Rhythm) {
      mPulse = event.GetPulse();
      mRhythm = event.GetRhythm();
    }
    break;
  default:
    break;
  }
}

void CMIDIAccumulation::Transfer(CAudioMIDIInstance& instance) {
  if (mRhythm.GetBits() != 0) {
    instance.NotifyEvent(CMIDIEvent::FromRhythm(mPulse, mRhythm, 0.f));
    ClearRhythm();
  }
  for (uint channel = 0; channel < kChannels; ++channel) {
    if (mPitch[channel] != 0) {
      instance.NotifyEvent(CMIDIEvent::FromPitch(0, channel, mPitch[channel], 0.f));
    }
    for (uint i = 0; i < 128; ++i) {
      if (mControllers[channel][i] != 0) {
        instance.NotifyEvent(CMIDIEvent::FromCC(0, channel, i, mControllers[channel][i], 0.f));
      }
      if (mNotes[channel][i].mVelocity != 0) {
        instance.NotifyEvent(CMIDIEvent::FromNoteOn(0, mNotes[channel][i], 0.f));
      }
    }
  }
  Reset();
}

CAudioMIDIInstance::CAudioMIDIInstance(const TCachedToken< CAudioMIDI >& midi)
: mMIDI(midi)
, mId(uint(-1))
, mTimeSource(kTS_Own)
, mState(kPS_LoadThenStop)
, mPreviousState(kPS_None)
, mBeatResolution(kSR_None)
, mSlavedId(-1)
, mTimeScale(1.f)
, mTimeOffset(0.f)
, mTime(0.f)
, mPlayingVoiceId(-1)
, mAccumulatedTime(0.f)
, mPulse(0)
, mPulseDuration(0.f)
, mTimeSignature(4, 4)
, mNotify(true)
, mAccumulation(NEW CMIDIAccumulation)
, mLastNotifiedPulse(0) {
  SetDefaultEventHandlers();
  mMIDI->Lock();
}

// The accumulation has to hear of everything.
void CAudioMIDIInstance::SetDefaultEventHandlers() {
  mNotify = true;
  mAccumulationSlot =
      mAllEventsSignal.Connect(TFunctorR< void, const CMIDIEvent& >(mAccumulation.get(), &CMIDIAccumulation::Handle));
}

CAudioMIDIInstance::CAudioMIDIInstance()
: mId(uint(-1))
, mTimeSource(kTS_Own)
, mState(kPS_LoadThenStop)
, mPreviousState(kPS_None)
, mBeatResolution(kSR_None)
, mSlavedId(-1)
, mTimeScale(1.f)
, mTimeOffset(0.f)
, mTime(0.f)
, mPlayingVoiceId(-1)
, mAccumulatedTime(0.f)
, mPulse(0)
, mPulseDuration(0.f)
, mTimeSignature(4, 4)
, mNotify(true)
, mAccumulation(NEW CMIDIAccumulation)
, mLastNotifiedPulse(0) {
  SetDefaultEventHandlers();
}

CAudioMIDIInstance::CAudioMIDIInstance(const CAudioMIDIInstance& other)
: mMIDI(other.mMIDI)
, mId(other.mId)
, mTimeSource(other.mTimeSource)
, mState(other.mState)
, mPreviousState(other.mPreviousState)
, mBeatResolution(other.mBeatResolution)
, mSlavedId(other.mSlavedId)
, mTimeScale(other.mTimeScale)
, mTimeOffset(other.mTimeOffset)
, mTime(other.mTime)
, mPlayingVoiceId(other.mPlayingVoiceId)
, mAccumulatedTime(other.mAccumulatedTime)
, mPulse(other.mPulse)
, mPulseDuration(other.mPulseDuration)
, mTimeSignature(other.mTimeSignature)
, mKeySignature(other.mKeySignature)
, mTrack(other.mTrack)
, mNotify(other.mNotify)
, mAccumulation(NEW CMIDIAccumulation)
, mLastNotifiedPulse(other.mLastNotifiedPulse)
, mLastEvents(other.mLastEvents) {
  mMIDI->Lock();
}

CAudioMIDIInstance::~CAudioMIDIInstance() {}

// It starts again when it played, as soon as the new song is there.
inline void CAudioMIDIInstance::WaitForResource(EPlayState before) {
  mTime = 0.f;
  switch (before) {
  case kPS_LoadThenStop:
  case kPS_Stopped:
  case kPS_Paused:
    mState = kPS_LoadThenStop;
    break;
  case kPS_LoadThenPlay:
  case kPS_Playing:
    mState = kPS_LoadThenPlay;
    break;
  default:
    break;
  }
  mPreviousState = kPS_None;
}

void CAudioMIDIInstance::ReplaceMIDIResource(const TCachedToken< CAudioMIDI >& midi) {
  const EPlayState before = mState;
  Stop();
  mMIDI = midi;
  mMIDI->Lock();
  WaitForResource(before);
}

void CAudioMIDIInstance::Stop() {
  switch (mState) {
  case kPS_LoadThenStop:
    return;
  case kPS_LoadThenPlay:
    SetState(kPS_LoadThenStop);
    return;
  case kPS_Stopped:
    NotifySystemEvent(kSSE_Stopped);
    break;
  case kPS_Playing:
    StopAllNotes();
    SetState(kPS_Stopped);
    break;
  default:
    SetState(kPS_Stopped);
    break;
  }
  Reset();
}

void CAudioMIDIInstance::ClearMIDIResource() {
  const EPlayState before = mState;
  Stop();
  mMIDI.clear();
  WaitForResource(before);
}

rstl::single_ptr< ISlot > CAudioMIDIInstance::ConnectMIDIEvent(TFunctorR< void, const CMIDIEvent& > callback) {
  return mEventSignal.Connect(callback);
}

rstl::single_ptr< ISlot >
CAudioMIDIInstance::ConnectMIDIMetaMessage(TFunctorR< void, const CAudioMIDI::CMetaMessage& > callback) {
  return mMetaMessageSignal.Connect(callback);
}

void CAudioMIDIInstance::SetBeatResolution(ESequenceRhythm rhythm) {
  if (rhythm < mBeatResolution) {
    mBeatResolution = rhythm;
  }
}

int CAudioMIDIInstance::GetTrackCount() const {
  const CAudioMIDI* const midi = GetMIDI();
  return midi != nullptr ? midi->GetHeader().mTrackCount : 0;
}

int CAudioMIDIInstance::GetPulsePerQuarterNote() const {
  return HasMIDI() ? mMIDI->GetLast()->GetHeader().mPulsesPerBeat : skDefaultPulsesPerBeat;
}

int CAudioMIDIInstance::GetPulsesPerBeat(EMIDIStepSize step) const {
  const CAudioMIDI* const midi = GetMIDI();
  return midi != nullptr ? midi->GetPulsesPerStep(step) : 1;
}

CMIDIEvent CAudioMIDIInstance::GetLastEvent(uint channel, CMIDIEvent::EType type) const {
  if (channel < CMIDIAccumulation::kChannels && channel < uint(mLastEvents[type].size())) {
    return mLastEvents[type][channel];
  }
  return CMIDIEvent(CMIDIEvent::kT_None);
}

void CAudioMIDIInstance::NotifyMetaMessage(const CAudioMIDI::CMetaMessage& message) {
  if (mNotify) {
    mMetaMessageSignal.Send(message);
  }
}

void CAudioMIDIInstance::Start() {
  switch (mState) {
  case kPS_LoadThenStop:
  case kPS_LoadThenPlay:
    SetState(kPS_LoadThenPlay);
    break;
  default:
    SetState(kPS_Playing);
    break;
  }
}

void CAudioMIDIInstance::SetState(EPlayState state) {
  static const ESequenceSystemEvent skEvents[] = {
      kSSE_Loading, kSSE_Loading, kSSE_Stopped, kSSE_Started, kSSE_Paused,
  };
  if (mState != state) {
    mPreviousState = mState;
    mState = state;
    NotifySystemEvent(skEvents[state]);
  }
}

void CAudioMIDIInstance::StopAllNotes() {
  mAccumulation->StopNotes(*this);
  mAccumulation->Reset();
}

// Without the song it takes 96 pulses in a beat, and two beats a second.
inline void CAudioMIDIInstance::ResetPosition() {
  mAccumulatedTime = 0.f;
  mPulse = 0;
  mTrack = CMIDITrackInstance();
  mPulseDuration = mMIDI->TryToCache() ? mMIDI->GetLast()->GetHeader().GetPulseDuration(0.5f)
                                       : 0.5f / float(skDefaultPulsesPerBeat);
}

void CAudioMIDIInstance::Reset() {
  ResetPosition();
  mAccumulation->Reset();
}

void CAudioMIDIInstance::Pause() { SetState(kPS_Paused); }

void CAudioMIDIInstance::Restart() {
  Stop();
  Start();
}

void CAudioMIDIInstance::Resume() {
  if (mState == kPS_Paused && mPreviousState != kPS_None) {
    SetState(mPreviousState);
  }
}

void CAudioMIDIInstance::Step(EMIDIStepSize step) {
  if (mState == kPS_LoadThenStop && HasMIDI()) {
    Reset();
    NotifySystemEvent(kSSE_Loaded);
    mPreviousState = mState;
    mState = kPS_Stopped;
  }
  if (mState != kPS_Stopped) {
    return;
  }
  if (const CAudioMIDI* const midi = GetMIDI()) {
    const int pulses = midi->GetPulsesPerStep(step);
    for (int i = 0; i < pulses; ++i) {
      AdvanceSinglePulse(*midi, 0.f);
      if (mPulse == 0) {
        break;
      }
    }
  }
}

void CAudioMIDIInstance::AdvanceSinglePulse(const CAudioMIDI& midi, float time) {
  const uint last = midi.GetPulseCount() - 1;
  if (mPulse > last) {
    return;
  }
  if (mPulse == mTrack.mNextPulse) {
    mTrack.mNextPulse = last;
    uint next = HandlePerformanceMessages(midi, mTrack, time);
    if (next < mTrack.mNextPulse) {
      mTrack.mNextPulse = next;
    }
    next = HandleMetaMessages(midi, mTrack);
    if (next < mTrack.mNextPulse) {
      mTrack.mNextPulse = next;
    }
    next = HandleChannelMessages(midi, mTrack, time);
    if (next < mTrack.mNextPulse) {
      mTrack.mNextPulse = next;
    }
  }
  if (mBeatResolution != kSR_None && mPulse != last) {
    HandleTimeNotifications(midi, time);
  }
  ++mPulse;
  if (mPulse > last && mTimeSource == kTS_Own) {
    Stop();
  }
}

void CAudioMIDIInstance::CueTime(float time) {
  if (const CAudioMIDI* const midi = GetMIDI()) {
    JumpToTime(time, *midi);
  }
}

// Runs through everything up to there in silence, then tells what it added up to.
void CAudioMIDIInstance::JumpToTime(float time, const CAudioMIDI& midi) {
  if (mPulse != 0) {
    StopAllNotes();
  }
  mTrack = CMIDITrackInstance();
  mTime = time;
  mPulse = 0;
  if (!(time <= 0.f)) {
    mNotify = false;
    while (mPulseDuration < time) {
      AdvanceSinglePulse(midi, 0.f);
      time -= mPulseDuration;
    }
    mNotify = true;
    if (mPulse != 0) {
      mAccumulation->ClearNotes();
      mAccumulation->ClearRhythm();
      mAccumulation->Transfer(*this);
    }
    if (time >= mPulseDuration) {
      AdvanceSinglePulse(midi, 0.f);
      time -= mPulseDuration;
    }
  }
  mAccumulatedTime = time;
}

void CAudioMIDIInstance::CuePulse(uint pulse) {
  if (const CAudioMIDI* const midi = GetMIDI()) {
    JumpToPulse(pulse, *midi);
  }
}

void CAudioMIDIInstance::JumpToPulse(uint pulse, const CAudioMIDI& midi) {
  if (pulse < mPulse) {
    StopAllNotes();
    mPulse = 0;
  }
  if (mPulse < pulse) {
    mNotify = false;
    while (mPulse < pulse) {
      AdvanceSinglePulse(midi, 0.f);
    }
    mNotify = true;
    if (mPulse != 0) {
      mAccumulation->Transfer(*this);
    }
  }
}

void CAudioMIDIInstance::CMIDITrackInstance::Rewind() { *this = CMIDITrackInstance(); }

void CAudioMIDIInstance::Rewind() {
  if (GetMIDI() != nullptr) {
    if (mPulse != 0) {
      StopAllNotes();
    }
    mTrack.Rewind();
    mTime = 0.f;
    mAccumulatedTime = 0.f;
    mPulse = 0;
  }
}

void CAudioMIDIInstance::ClearDefaultHandlers() { mAccumulationSlot.reset(); }

uint CAudioMIDIInstance::HandleChannelMessages(const CAudioMIDI& midi, CMIDITrackInstance& track, float time) {
  for (; track.mChannelMessage < midi.GetChannelMessages().size(); ++track.mChannelMessage) {
    const CAudioMIDI::CChannelMessage& message = midi.GetChannelMessages()[track.mChannelMessage];
    if (message.GetPulse() != mPulse) {
      return message.GetPulse();
    }
    const CMIDIEvent event = CMIDIEvent::FromChannelMessage(mPulse, message, time);
    if (event.GetType() != CMIDIEvent::kT_None) {
      NotifyEvent(event);
    }
  }
  return uint(-1);
}

uint CAudioMIDIInstance::HandlePerformanceMessages(const CAudioMIDI& midi, CMIDITrackInstance& track, float time) {
  for (; track.mPerformanceMessage < midi.GetPerformanceMessages().size(); ++track.mPerformanceMessage) {
    const CAudioMIDI::CPerformanceMessage& message = midi.GetPerformanceMessages()[track.mPerformanceMessage];
    if (message.GetPulse() != mPulse) {
      return message.GetPulse();
    }
    switch (message.GetType()) {
    case CAudioMIDI::CPerformanceMessage::kT_PulseLength: {
      const float duration = midi.GetHeader().GetPulseDuration(message.GetPulseLength());
      if (mPulseDuration != duration) {
        mPulseDuration = duration;
        NotifyEvent(CMIDIEvent::FromSystemEvent(mPulse, kSSE_PulseLength, time, message.Encode()));
      }
      break;
    }
    case CAudioMIDI::CPerformanceMessage::kT_TimeSignature:
      if (!(mTimeSignature == message.GetTimeSignature())) {
        mTimeSignature = message.GetTimeSignature();
        NotifyEvent(CMIDIEvent::FromSystemEvent(mPulse, kSSE_TimeSignature, time, message.Encode()));
      }
      break;
    case CAudioMIDI::CPerformanceMessage::kT_KeySignature:
      if (!(mKeySignature == message.GetKeySignature())) {
        mKeySignature = message.GetKeySignature();
        NotifyEvent(CMIDIEvent::FromSystemEvent(mPulse, kSSE_KeySignature, time, message.Encode()));
      }
      break;
    default:
      break;
    }
  }
  return uint(-1);
}

uint CAudioMIDIInstance::HandleMetaMessages(const CAudioMIDI& midi, CMIDITrackInstance& track) {
  for (; track.mMetaMessage < midi.GetMetaMessages().size(); ++track.mMetaMessage) {
    const CAudioMIDI::CMetaMessage& message = midi.GetMetaMessages()[track.mMetaMessage];
    if (message.GetPulse() != mPulse) {
      return message.GetPulse();
    }
    NotifyMetaMessage(message);
  }
  return uint(-1);
}

void CAudioMIDIInstance::HandleTimeNotifications(const CAudioMIDI& midi, float time) {
  uint rhythms = mBeatResolution == kSR_Pulse ? 1 << kSR_Pulse : 0;
  const long thirtySeconds = mPulse * 8;
  const long pulsesPerBeat = midi.GetHeader().mPulsesPerBeat;
  if (thirtySeconds % pulsesPerBeat == 0) {
    NMIDIRhythm::AddRhythms(rhythms, int(thirtySeconds / pulsesPerBeat), mTimeSignature,
                            NMIDIRhythm::GetBeatRhythm(mTimeSignature), mBeatResolution);
  }
  if (rhythms != 0) {
    NotifyEvent(CMIDIEvent::FromRhythm(mPulse, CMIDIEvent::TRhythm(rhythms), time));
  }
}

void CAudioMIDIInstance::SlaveToSound(int id, TimeSource source) {
  mSlavedId = id;
  mTimeSource = source;
  mTime = 0.f;
  if (mState == kPS_Playing) {
    JumpToVoicePosition();
  }
  mPlayingVoiceId = GetSlavedVoiceId();
}

void CAudioMIDIInstance::JumpToVoicePosition() {
  if (const CAudioMIDI* const midi = mMIDI->GetLast()) {
    float time = 0.f;
    const int id = GetSlavedVoiceId();
    if (id != -1) {
      if (const CAxalVoice* const voice = CAudioManager::mpAxalSystem->GetVoiceFromId(id)) {
        time = GetVoiceSyncTime(*voice, voice->mCurrentSample, 0.f);
      }
    }
    JumpToTime(time, *midi);
  }
}

int CAudioMIDIInstance::GetSlavedVoiceId() const {
  switch (mTimeSource) {
  case kTS_Voice:
    return mSlavedId;
  case kTS_MusicChannel:
    return CAudioManager::mpAxalSystem != nullptr
               ? CAudioManager::mpAxalSystem->GetRetronomeMusicChannelVoiceId(mSlavedId)
               : -1;
  default:
    return -1;
  }
}

void CAudioMIDIInstance::Unslave() {
  mTimeSource = kTS_Own;
  mSlavedId = -1;
  mPlayingVoiceId = -1;
}

void CAudioMIDIInstance::AdvanceTime(float dt) {
  switch (mState) {
  case kPS_LoadThenStop:
    if (HasMIDI()) {
      Reset();
      NotifySystemEvent(kSSE_Loaded, dt);
      if (mTimeSource != kTS_Own) {
        SetState(kPS_Playing);
        JumpToVoicePosition();
      } else {
        SetState(kPS_Stopped);
      }
    }
    break;
  case kPS_LoadThenPlay:
    if (HasMIDI()) {
      Reset();
      NotifySystemEvent(kSSE_Loaded, dt);
      if (mTimeSource != kTS_Own) {
        JumpToVoicePosition();
      }
      SetState(kPS_Playing);
    }
    break;
  case kPS_Stopped:
    if (mTimeSource != kTS_Own) {
      SetState(kPS_Playing);
    }
    break;
  case kPS_Playing:
    if (const CAudioMIDI* const midi = GetMIDI()) {
      if (mTimeSource == kTS_Own) {
        PlayDeltaTime(dt, *midi);
      } else {
        PlayVoiceSlaved(dt, *midi, GetSlavedVoiceId());
      }
    }
    break;
  default:
    break;
  }
}

// More than half a beat isn't played, but jumped over.
void CAudioMIDIInstance::PlayDeltaTime(float dt, const CAudioMIDI& midi) {
  if (mPulseDuration * (float(midi.GetHeader().mPulsesPerBeat) * 0.5f) <= dt) {
    JumpToTime(mTime + dt, midi);
  } else {
    mAccumulatedTime += dt;
    PlayAccumulatedTime(midi, 0.f);
  }
}

void CAudioMIDIInstance::PlayVoiceSlaved(float dt, const CAudioMIDI& midi, int voiceId) {
  const CAxalVoice* const voice = CAudioManager::mpAxalSystem->GetVoiceFromId(voiceId);
  if (voice == nullptr) {
    return;
  }
  const float time = GetVoiceSyncTime(*voice, voice->mCurrentSample, dt);
  if (mPlayingVoiceId == voiceId || mPlayingVoiceId == -1) {
    if (time < mTime && voice->mLooping) {
      float start = time;
      if (time >= voice->mLoopStart) {
        start = voice->mLoopStart;
        const float rest = voice->mLoopEnd - mTime;
        if (rest > 0.f) {
          const ESequenceRhythm resolution = mBeatResolution;
          mBeatResolution = kSR_None;
          PlayDeltaTime(rest, midi);
          mBeatResolution = resolution;
        }
        NotifySystemEvent(kSSE_Looped);
      }
      JumpToTime(start, midi);
    }
  } else {
    NotifySystemEvent(kSSE_Stopped);
    JumpToTime(time, midi);
    mPlayingVoiceId = voiceId;
    NotifySystemEvent(kSSE_Started);
  }
  if (mTime < time) {
    PlayDeltaTime(time - mTime, midi);
  }
  mTime = time;
}

float CAudioMIDIInstance::PlayAccumulatedTime(const CAudioMIDI& midi, float time) {
  while (mState == kPS_Playing && mAccumulatedTime >= 0.f) {
    AdvanceSinglePulse(midi, time);
    time += mPulseDuration;
    mAccumulatedTime -= mPulseDuration;
  }
  return time;
}

float CAudioMIDIInstance::GetVoiceSyncTime(const CAxalVoice& voice, long sample, float dt) {
  return voice.CalculateTime(GetVoiceSyncSample(voice, sample, dt));
}

// As above, but every pulse up to the voice's time is played, however long that is.
void CAudioMIDIInstance::AdvanceVoiceSlaved(float dt, const CAudioMIDI& midi, int voiceId) {
  const CAxalVoice* const voice = CAudioManager::mpAxalSystem->GetVoiceFromId(voiceId);
  if (voice == nullptr) {
    return;
  }
  const float time = GetVoiceSyncTime(*voice, voice->CalculateSample(mTime + dt), 0.f);
  float eventTime = 0.f;
  if (time < mTime && voice->mLooping) {
    float start = time;
    if (time >= voice->mLoopStart) {
      start = voice->mLoopStart;
      mAccumulatedTime += voice->mLoopEnd - mTime;
      const ESequenceRhythm resolution = mBeatResolution;
      mBeatResolution = kSR_None;
      eventTime = PlayAccumulatedTime(midi, 0.f);
      mBeatResolution = resolution;
      eventTime += mAccumulatedTime;
      mAccumulatedTime = 0.f;
      NotifySystemEvent(kSSE_Looped);
    }
    JumpToTime(start, midi);
  }
  if (mTime < time) {
    mAccumulatedTime += time - mTime;
    PlayAccumulatedTime(midi, eventTime);
    mTime = time;
  }
}

uint CAudioMIDIInstance::GetVoiceSyncSample(const CAxalVoice& voice, long sample, float dt) {
  return voice.CalculateLoopedSample(voice.CalculateSample(mTimeScale * dt - mTimeOffset) + sample);
}

void CAudioMIDIInstance::CollectEvents(uint pulse, float duration, rstl::vector< CMIDIEvent >& events) {
  const CAudioMIDI* const midi = mState == kPS_Playing && mTimeSource == kTS_Own ? GetMIDI() : nullptr;
  if (midi == nullptr) {
    events.clear();
    return;
  }
  CAudioMIDIInstance copy(*this);
  copy.mNotify = false;
  CNoteEventAccumulator accumulator;
  {
    const rstl::single_ptr< ISlot > slot = copy.mAllEventsSignal.Connect(
        TFunctorR< void, const CMIDIEvent& >(&accumulator, &CNoteEventAccumulator::Handle));
    copy.CuePulse(pulse);
    copy.PlayDeltaTime(duration, *midi);
  }
  events.swap(accumulator.Events());
}

uint CAudioMIDIInstance::FindNextMarkerPulse(uint pulse, CAudioMIDI::CMetaMessage::EType type,
                                             const rstl::string& text) {
  if (HasMIDI()) {
    const CAudioMIDI* const midi = mMIDI->GetLast();
    uint found = midi->GetPulseCount();
    for (const CAudioMIDI::CMetaMessage& message : midi->GetMetaMessages()) {
      if (message.GetPulse() >= pulse && message.GetType() == type && message.GetText() == text) {
        found = message.GetPulse();
        break;
      }
    }
    if (found < midi->GetPulseCount()) {
      return found;
    }
  }
  return uint(-1);
}

rstl::string CAudioMIDIInstance::FindNextMarker(uint pulse, CAudioMIDI::CMetaMessage::EType type) {
  rstl::string text;
  if (HasMIDI()) {
    const CAudioMIDI* const midi = mMIDI->GetLast();
    for (const CAudioMIDI::CMetaMessage& message : midi->GetMetaMessages()) {
      if (message.GetPulse() > midi->GetPulseCount()) {
        break;
      }
      if (message.GetPulse() >= pulse && message.GetType() == type) {
        text = message.GetText();
        break;
      }
    }
  }
  return text;
}

inline uint CAudioMIDIInstance::GetPulsesPerRhythm(ESequenceRhythm rhythm) const {
  const uint pulses = GetPulsePerQuarterNote();
  if (rhythm < kSR_Quarter) {
    return pulses >> (kSR_Quarter - rhythm);
  }
  return pulses << (rhythm - kSR_Quarter);
}

float CAudioMIDIInstance::TimeUntilNextBeat(ESequenceRhythm rhythm) const {
  if (!(mPulseDuration > 0.f)) {
    return 0.f;
  }
  const uint pulses = GetPulsesPerRhythm(rhythm);
  return mPulseDuration * float(pulses - mPulse % pulses) - mAccumulatedTime;
}

float CAudioMIDIInstance::TimeSinceLastBeat(ESequenceRhythm rhythm) const {
  if (mPulseDuration > 0.f) {
    const uint pulses = GetPulsesPerRhythm(rhythm);
    return mPulseDuration * float(mPulse % pulses) + mAccumulatedTime;
  }
  return 0.f;
}
