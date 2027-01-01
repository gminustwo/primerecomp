#pragma once

#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "libm.h"
#include "types.h"

// What the compressor effects for the processor have in common: the game has it twice, once in each of them, and
// the names here are guesses.

struct SCompressorParameters {
  inline SCompressorParameters(bool active)
  : mThreshold(0.f)
  , mRatio(1.f)
  , mAttack(1.f)
  , mRelease(1.f)
  , mOutputGain(0.f)
  , mInputGain(1.f)
  , mAutoGain(false)
  , mActive(active) {}

  inline void Set(const NAxal::SCompressorProperties& properties) {
    mThreshold = properties.mThreshold;
    mRatio = properties.mRatio;
    mAttack = properties.mAttack;
    mRelease = properties.mRelease;
    mAutoGain = !(__builtin_fabsf(properties.mThreshold) < 0.00001f);
    mInputGain = properties.mInputGain;
    mOutputGain = properties.mOutputGain;
  }

  inline bool AreValid() const {
    return !(mThreshold < -50.f) && !(mThreshold > 0.f) && !(mRatio < 1.f) && !(mRatio > 30.f) &&
           !(mAttack < 1.f) && !(mAttack > 1000.f) && !(mRelease < 1.f) && !(mRelease > 5000.f) &&
           !(mOutputGain < -30.f) && !(mOutputGain > 10.f);
  }

  float mThreshold; // in dB
  float mRatio;
  float mAttack; // in milliseconds
  float mRelease;
  float mOutputGain; // in dB
  float mInputGain;
  bool mAutoGain; // makes up for what the compression takes away
  bool mActive;
};
CHECK_SIZEOF(SCompressorParameters, 0x1c);

struct SCompressorPresets {
  float mThresholds[3];
  float mOutputGains[3];
  float mInputGains[3];
  bool mAutoGains[3];
};
CHECK_SIZEOF(SCompressorPresets, 0x28);

struct SCompressorState {
  // How fast something changes that is to be done in so many milliseconds.
  static inline float GetCoefficient(float milliseconds, float sampleRate) {
    return 1.f - expf(-2200.f / (milliseconds * sampleRate));
  }

  uint mActive;
  uint mChannels;
  bool mAutoGain;
  float mSampleRate;
  float mThreshold;
  float mRatio;
  float mMakeupGain;       // in dB
  float mLevelCoefficient; // for the level, which is an average over 50 milliseconds
  float mLevel;
  float mKneeSlope; // around the threshold it comes in smoothly
  float mKneeStart;
  float mKneeEnd;
  float mTargetGain;
  float mGain;
  float mAttackCoefficient;
  float mReleaseCoefficient;
  float mCoefficient; // one of those two
  float mOutputGain;
  float mInputGain;
};
CHECK_SIZEOF(SCompressorState, 0x4c);

// The channels come one after another.
template < int Channels >
static inline void CompressSamples(SCompressorState& state, int* samples, int count) {
  float level = state.mLevel;
  float target = state.mTargetGain;
  float gain = state.mGain;
  float coefficient = state.mCoefficient;
  for (int i = 0; i < count; ++i) {
    float in[Channels];
    float sum = 0.f;
    for (int c = 0; c < Channels; ++c) {
      in[c] = state.mInputGain * float(samples[i + c * count]);
      const float sample = in[c] * (1.f / 32768.f);
      sum += sample * sample;
    }
    level += state.mLevelCoefficient * (sum * (1.f / Channels) - level);
    const float db = level < 1e-10f ? -100.f : log10f(level) * 10.f;

    float wanted = 1.f;
    if (!(db < state.mKneeStart)) {
      const float above = db - state.mKneeStart;
      wanted = NAxal::ConvertDbToScale(db < state.mKneeEnd
                                           ? above * (above * -state.mKneeSlope)
                                           : (1.f / state.mRatio + -1.f) * (db - state.mThreshold));
    }
    // small changes of the wanted gain don't change how fast it goes there
    const float change = target - wanted;
    if (__builtin_fabsf(gain - wanted) < 0.001f) {
      target = wanted;
    }
    if (change < -0.08f) {
      target = wanted;
      coefficient = state.mReleaseCoefficient;
    }
    if (change > 0.08f) {
      target = wanted;
      coefficient = state.mAttackCoefficient;
    }
    gain += (wanted - gain) * coefficient;
    const float scale = gain * state.mOutputGain;
    for (int c = 0; c < Channels; ++c) {
      samples[i + c * count] = int(scale * in[c]);
    }
  }
  state.mCoefficient = coefficient;
  state.mLevel = level;
  state.mTargetGain = target;
  state.mGain = gain;
}
