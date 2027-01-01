#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAudioSoundEffect;
class CInputStream;
class IObjectStore;

// The sound a bank plays for a range of keys and velocities.
class CAudioSampleBankEntry {
public:
  CAudioSampleBankEntry();
  CAudioSampleBankEntry(CInputStream& in, CObjectId requester, IObjectStore& store);
  ~CAudioSampleBankEntry();

  CAudioSoundEffect* GetSoundEffect() const; // null until it is loaded
  bool ContainsNote(const CAudioMIDI::SNote& note) const;
  bool ContainsVelocity(const CAudioMIDI::SNote& note) const;
  float GetPitchShift(const CAudioMIDI::SNote& note, float semitones) const;
  float GetVolume(const CAudioMIDI::SNote& note) const;

  // The game inlines these; the names are guesses.
  inline uchar GetRootKey() const { return mRootKey; }
  inline uchar GetFirstKey() const { return mFirstKey; }
  inline uchar GetLastKey() const { return mLastKey; }

private:
  rstl::optional_object< TCachedToken< CAudioSoundEffect > > mSoundEffect;
  uchar mRootKey;
  uchar mFirstKey;
  uchar mLastKey;
  uchar mFirstVelocity;
  uchar mLastVelocity;
  bool mFixedPitch;
  float mVolumePerVelocity;
};
CHECK_SIZEOF(CAudioSampleBankEntry, 0x28);
