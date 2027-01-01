#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "types.h"

// Beats, bars and their parts. The game inlines all of it; the names are guesses.
namespace NMIDIRhythm {

// Which rhythm the beats of a signature have.
inline int GetBeatRhythm(const CAudioMIDI::CTimeSignature& signature) {
  switch (signature.mUnit) {
  case 1:
    return kSR_Whole;
  case 2:
    return kSR_Half;
  case 4:
    return kSR_Quarter;
  case 8:
    return kSR_Eighth;
  case 16:
    return kSR_Sixteenth;
  case 32:
    return kSR_ThirtySecond;
  default:
    return kSR_None;
  }
}

// Adds what begins with this 32nd note, from the finest rhythm wanted on.
template < typename T >
inline void AddRhythms(uint& rhythms, T thirtySecond, const CAudioMIDI::CTimeSignature& signature, int beat,
                       ESequenceRhythm finest) {
  for (int rhythm = kSR_ThirtySecond; rhythm <= kSR_Whole; ++rhythm) {
    if (beat == rhythm && thirtySecond % T(signature.mBeats) == 0) {
      rhythms |= 1 << kSR_FirstBeat;
    }
    if (finest <= rhythm) {
      rhythms |= 1 << rhythm;
    }
    if ((thirtySecond & 1) != 0) {
      break;
    }
    thirtySecond /= 2;
  }
}

} // namespace NMIDIRhythm
