#pragma once

#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "rstl/array.hpp"
#include "types.h"

class CAxalSystem;

// An effect that the game computes itself, on samples of 16 bits in 32. The channels come one after another.
class IAxalCPUEffect {
public:
  virtual ~IAxalCPUEffect() {}
  // The indices are those of the channels in the samples.
  virtual void Init(CAxalSystem& system, uint channels, float wetDry,
                    const rstl::array< signed char, 6 >& indices) = 0;
  // Follows the curves; true if something changed that must be sent.
  virtual bool Update(float t) { return false; }
  virtual void SendProperties() {}
  virtual NAxal::EEffectType GetType() const = 0;
  virtual void Process(int* samples, uint count) = 0; // so many for each channel

  inline bool IsMuted() const { return mMuted; }
  inline void SetMuted(bool muted) { mMuted = muted; }

protected:
  inline IAxalCPUEffect() : mMuted(false) {}

  bool mMuted;
};
