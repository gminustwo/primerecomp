#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "types.h"

// Turns the time a song plays into its pulses and beats.
class CAudioMIDITimeline {
public:
  // The tempo from some time on.
  struct STempoMapEntry {
    inline STempoMapEntry(float time, float beatsPerSecond, const CAudioMIDI::CTimeSignature& signature)
    : mTime(time)
    , mBeatsPerSecond(beatsPerSecond)
    , mBeatDuration(FastReciprocalF(beatsPerSecond))
    , mTimeSignature(signature) {}

    float mTime;
    float mBeatsPerSecond; // a beat is a quarter note
    float mBeatDuration;
    CAudioMIDI::CTimeSignature mTimeSignature;
  };

  CAudioMIDITimeline(float tempo, const CAudioMIDI::CTimeSignature& signature);
  explicit CAudioMIDITimeline(const CAudioMIDI& midi);

  void SetFromMIDI(const CAudioMIDI& midi);
  void SetTempo(float tempo, const CAudioMIDI::CTimeSignature& signature); // beats per minute
  const STempoMapEntry& GetMapForTime(float time) const;
  uint PulseFromTime(float time, const CAudioMIDI& midi, float start) const;
  uint PulseFromTime(float time, float pulseDuration) const;
  bool IsTempoConsistent(float from, float to) const;
  float NextBeatTime(float time, ESequenceRhythm rhythm) const;
  float LastBeatTime(float time, ESequenceRhythm rhythm) const;
  // What begins between two times.
  CMIDIEvent::TRhythm RhythmBetween(float from, float to, ESequenceRhythm finest) const;
  void SetTimeFromMusicChannel(uint channel);

  // The game inlines these; the names are guesses.
  inline float GetTime() const { return mTime; }
  inline void AdvanceTime(float dt) { mTime += dt; }

private:
  static inline float GetRhythmDuration(const STempoMapEntry& tempo, ESequenceRhythm rhythm);

  rstl::growable_reserved_vector< STempoMapEntry, 1 > mTempoMap;
  float mTime;
};
CHECK_SIZEOF(CAudioMIDITimeline, 0x40);
CHECK_SIZEOF(CAudioMIDITimeline::STempoMapEntry, 0x10);
