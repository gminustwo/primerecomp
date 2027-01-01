#include "Kyoto/Audio/CAudioMIDITimeline.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/CAxalVoice.hpp"
#include "Kyoto/Audio/NMIDIRhythm.hpp"

CAudioMIDITimeline::CAudioMIDITimeline(float tempo, const CAudioMIDI::CTimeSignature& signature) : mTime(0.f) {
  mTempoMap.emplace_back(0.f, tempo / 60.f, signature);
}

CAudioMIDITimeline::CAudioMIDITimeline(const CAudioMIDI& midi) : mTime(0.f) { SetFromMIDI(midi); }

// Only what the song begins with.
void CAudioMIDITimeline::SetFromMIDI(const CAudioMIDI& midi) {
  CAudioMIDI::CTimeSignature signature(4, 4);
  float beatDuration = 0.5f;
  for (const CAudioMIDI::CPerformanceMessage& message : midi.GetPerformanceMessagesBetween(0, 0)) {
    switch (message.GetType()) {
    case CAudioMIDI::CPerformanceMessage::kT_PulseLength:
      beatDuration = message.GetPulseLength();
      break;
    case CAudioMIDI::CPerformanceMessage::kT_TimeSignature:
      signature = message.GetTimeSignature();
      break;
    default:
      break;
    }
  }
  mTempoMap.clear();
  mTempoMap.reserve(1);
  mTempoMap.emplace_back(0.f, FastReciprocalF(beatDuration), signature);
}

void CAudioMIDITimeline::SetTempo(float tempo, const CAudioMIDI::CTimeSignature& signature) {
  mTime = 0.f;
  mTempoMap.clear();
  mTempoMap.reserve(1);
  mTempoMap.emplace_back(0.f, tempo / 60.f, signature);
}

const CAudioMIDITimeline::STempoMapEntry& CAudioMIDITimeline::GetMapForTime(float time) const {
  for (int i = mTempoMap.size() - 1; i >= 0; --i) {
    if (mTempoMap[i].mTime <= time) {
      return mTempoMap[i];
    }
  }
  return *mTempoMap.data();
}

uint CAudioMIDITimeline::PulseFromTime(float time, const CAudioMIDI& midi, float start) const {
  return PulseFromTime(time - start, midi.GetHeader().GetPulseDuration(GetMapForTime(time).mBeatDuration));
}

uint CAudioMIDITimeline::PulseFromTime(float time, float pulseDuration) const {
  return time > 0.f && pulseDuration > 0.f ? uint(time / pulseDuration) : 0;
}

bool CAudioMIDITimeline::IsTempoConsistent(float from, float to) const {
  if (mTempoMap.size() <= 1) {
    return true;
  }
  const float first = from < to ? from : to;
  const float last = to < from ? from : to;
  const STempoMapEntry& lastTempo = GetMapForTime(last);
  if (lastTempo.mTime <= first) {
    return true;
  }
  return GetMapForTime(first).mBeatsPerSecond == lastTempo.mBeatsPerSecond;
}

inline float CAudioMIDITimeline::GetRhythmDuration(const STempoMapEntry& tempo, ESequenceRhythm rhythm) {
  if (rhythm < kSR_Quarter) {
    return tempo.mBeatDuration / float(1 << (kSR_Quarter - rhythm));
  }
  if (rhythm > kSR_Quarter) {
    return tempo.mBeatDuration * float(1 << (rhythm - kSR_Quarter));
  }
  return tempo.mBeatDuration;
}

// From where the tempo began, not from the song's start.
float CAudioMIDITimeline::NextBeatTime(float time, ESequenceRhythm rhythm) const {
  const STempoMapEntry& tempo = GetMapForTime(time);
  if (rhythm != kSR_None) {
    const float duration = GetRhythmDuration(tempo, rhythm);
    if (duration > 0.f) {
      return duration * (__builtin_floorf((time - tempo.mTime) / duration) + 1.f);
    }
  }
  return time;
}

float CAudioMIDITimeline::LastBeatTime(float time, ESequenceRhythm rhythm) const {
  const STempoMapEntry& tempo = GetMapForTime(time);
  if (rhythm != kSR_None) {
    const float duration = GetRhythmDuration(tempo, rhythm);
    if (duration > 0.f) {
      return duration * __builtin_floorf((time - tempo.mTime) / duration);
    }
  }
  return time;
}

CMIDIEvent::TRhythm CAudioMIDITimeline::RhythmBetween(float from, float to, ESequenceRhythm finest) const {
  const STempoMapEntry& tempo = GetMapForTime(from);
  const int beat = NMIDIRhythm::GetBeatRhythm(tempo.mTimeSignature);
  const float thirtySecond = tempo.mBeatDuration * 0.125f;
  uint rhythms = 0;
  const uint first = PulseFromTime(from, thirtySecond);
  const uint last = PulseFromTime(to, thirtySecond);
  for (uint i = first; i < last; ++i) {
    NMIDIRhythm::AddRhythms(rhythms, i, tempo.mTimeSignature, beat, finest);
  }
  return CMIDIEvent::TRhythm(rhythms);
}

void CAudioMIDITimeline::SetTimeFromMusicChannel(uint channel) {
  mTime = 0.f;
  if (CAxalSystem* const system = CAudioManager::mpAxalSystem) {
    if (const CAxalVoice* const voice = system->GetVoiceFromId(system->GetRetronomeMusicChannelVoiceId(channel))) {
      mTime = voice->CalculateTime(voice->mCurrentSample);
    }
  }
}
