#pragma once

#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "types.h"

// What may wait for the beat of the music. No loader is left for them; the fields' names are guesses.
struct SLdrRetronomeEventFlags {
  bool mBeat;
  bool mMeasure;
  bool mPhrase;
};

struct SLdrRetronomeCommonOptions {
  SLdrRetronomeEventFlags mEvents;
  float mOffset; // in seconds
  int mTrack;    // an NMusicManager::ERetronomeTrack
  int mPulse;    // see GetRetronomePulseType
  bool mOnlyThatPulse;
};
CHECK_SIZEOF(SLdrRetronomeCommonOptions, 0x14);

struct SLdrRetronomeMIDIOptions {
  bool mNoteOn;
  bool mNoteOff;
  TSLdrVector< int > mKeys;
  TSLdrVector< int > mChannels;
  float mOffset; // in seconds
  uint mChannel; // from 1
  float mWaitTime;
  bool mOnlyThoseKeys;
  bool mOnlyThoseChannels;
};
CHECK_SIZEOF(SLdrRetronomeMIDIOptions, 0x68);
CHECK_OFFSETOF(SLdrRetronomeMIDIOptions, mOffset, 0x58);

namespace NMusicManager {

// Which part of a beat it is, or 3 and more for a marker; -1 for the longer ones.
int GetRetronomePulseType(NAxal::EEventType event, int value);
ulong GetRetronomeEventMaskFromScriptData(const SLdrRetronomeEventFlags& events);

} // namespace NMusicManager
