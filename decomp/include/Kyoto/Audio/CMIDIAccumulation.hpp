#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "rstl/array.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioMIDIInstance;

// Keeps the notes that begin and end, nothing else.
class CNoteEventAccumulator {
public:
  void Handle(const CMIDIEvent& event);

  inline rstl::vector< CMIDIEvent >& Events() { return mEvents; } // the name is a guess

private:
  rstl::vector< CMIDIEvent > mEvents;
};

// What a song's events added up to: the notes that still sound, the controllers and the pitch of each channel.
class CMIDIAccumulation {
public:
  static const uint kChannels = 17; // 0 stands for all of them

  CMIDIAccumulation();

  void Handle(const CMIDIEvent& event);
  void Reset();
  void ClearNotes();
  // Tells that all notes end.
  void StopNotes(CAudioMIDIInstance& instance);
  // Tells everything at once, and forgets it.
  void Transfer(CAudioMIDIInstance& instance);

  // The game inlines it; the name is a guess.
  inline void ClearRhythm() { mRhythm = CMIDIEvent::TRhythm(); }

private:
  CMIDIEvent::TRhythm mRhythm;
  uint mPulse; // the rhythm's
  rstl::array< ushort, kChannels > mPitch;
  rstl::array< rstl::array< uchar, 128 >, kChannels > mControllers;
  rstl::array< rstl::array< CAudioMIDI::SNote, 128 >, kChannels > mNotes; // by their keys
};
CHECK_SIZEOF(CMIDIAccumulation, 0x2aac);
