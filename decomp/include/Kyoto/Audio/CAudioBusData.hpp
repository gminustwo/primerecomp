#pragma once

#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "types.h"

class CInputStream;

// What an audio bus does to the sounds that go through it.
class CAudioBusData {
public:
  CAudioBusData(CInputStream& in);

  // Adds what the bus above it does.
  void MergeData(const CAudioBusData& other);
  // The same without the filter. The name is a guess: always inlined.
  inline void MergeValues(const CAudioBusData& other);

  // Most names are guesses.
  float mVolume;        // in dB
  float mEffectSend;    // in dB
  float mClampedVolume; // in dB
  float mPriority; // from 0 to 100, else the sample's own counts
  float mPitchScale;
  float mSurroundSend; // in dB
  float x18_;          // the lowest counts, but none below 0
  short mPitch;        // in cents, and up to so much more or less
  short mRandomPitch;
  NAxal::SFilterSettings mFilter;
};
CHECK_SIZEOF(CAudioBusData, 0x30);

inline void CAudioBusData::MergeValues(const CAudioBusData& other) {
  mVolume += other.mVolume;
  mEffectSend += other.mEffectSend;
  mClampedVolume = CMath::FastMax(mClampedVolume, other.mClampedVolume);
  mPriority = CMath::FastMax(mPriority, other.mPriority);
  mPitchScale *= other.mPitchScale;
  mSurroundSend = CMath::FastMax(mSurroundSend, other.mSurroundSend);
  if (x18_ < 0.f) {
    x18_ = other.x18_;
  } else if (other.x18_ > 0.f) {
    x18_ = CMath::FastMin(x18_, other.x18_);
  }
  mPitch += other.mPitch;
  mRandomPitch += other.mRandomPitch;
}
