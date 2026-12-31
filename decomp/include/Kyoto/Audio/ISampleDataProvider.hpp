#pragma once

#include "Kyoto/Audio/NAxalInternal.hpp"
#include "types.h"

class CAxalVoice;
class CObjectId;

namespace NAxal {

// Which channels a sound has. In a mask: front left and right, center, low frequency, back left and right.
// The names of the masks are guesses.
struct SChannelInfo {
  enum EChannel {
    kC_FrontLeft = 1 << 0,
    kC_FrontRight = 1 << 1,
    kC_Center = 1 << 2,
    kC_LowFrequency = 1 << 3,
    kC_RearLeft = 1 << 4,
    kC_RearRight = 1 << 5,
  };

  uint mMask = 0;
  uchar mCount = 0;
};

// How the samples are stored. The names are guesses.
enum EDataFormat : int {
  kDF_Adpcm,
  kDF_Pcm16,
};

} // namespace NAxal

// Where a voice gets its samples from.
class ISampleDataProvider {
public:
  virtual ~ISampleDataProvider() {}
  virtual float GetSoundLength() const = 0; // in seconds
  virtual uint GetSampleCount() const = 0;
  virtual uint GetSampleRate() const = 0;
  virtual const NAxal::SChannelInfo& GetChannelInfo() const = 0;
  virtual NAxal::EDataFormat GetDataFormat() const = 0;
  virtual const CObjectId& GetRequesterId() const = 0;
  virtual void Update() = 0;
  virtual uint GetSampleAtTime(float time) const { return uint(float(GetSampleRate()) * time); }
  virtual float GetTimeOfSample(uint sample) const { return float(sample) / float(GetSampleRate()); }
  // Where the sound is after so many samples, with its loop counted in.
  virtual uint GetWrappedSample(long sample) const = 0;
  virtual void PlayOnVoice(CAxalVoice& voice, float startTime, bool loop) = 0;
  virtual void SetPlayTime(float time) = 0;
  virtual bool HasMoreData() const = 0;
  virtual bool IsSoundOver() const = 0;
  virtual bool IsProviderBusy() const = 0;
  virtual uint GetCommands(NAxal::SPlayCommand* out) = 0; // one for each channel
  virtual void StopLooping() = 0;
  virtual void StopSound() = 0;
};
