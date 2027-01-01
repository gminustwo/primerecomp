#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "types.h"

class CAudioSampleBankEntry;

// One sound the sampler plays for a note.
class CAudioSamplerVoice {
public:
  CAudioSamplerVoice();
  CAudioSamplerVoice(const CAudioHandle& handle, const CAudioMIDI::SNote& note, const CAudioSampleBankEntry& entry,
                     float pitch, uint x4, uint x8);
  ~CAudioSamplerVoice();

  void Dampen();
  void SetNull();
  void SetPitchBend(float semitones);

  // The game inlines these; the names are guesses.
  inline CAudioHandle& Handle() { return mHandle; }
  inline const CAudioHandle& GetHandle() const { return mHandle; }
  inline const CAudioMIDI::SNote& GetNote() const { return mNote; }
  inline float GetVolume() const { return mVolume; }
  inline uint GetX4() const { return x4_; }
  inline uint GetX8() const { return x8_; }
  inline void SetFadeOut(float time, float curve) {
    mFadeOutTime = time;
    mFadeOutCurve = curve;
  }

private:
  CAudioMIDI::SNote mNote;
  uint x4_;
  uint x8_;
  float mVolume;
  float mPitch; // in semitones
  float mFadeOutTime;
  float mFadeOutCurve;
  int mRootKey;
  CAudioHandle mHandle;
};
CHECK_SIZEOF(CAudioSamplerVoice, 0x24);
