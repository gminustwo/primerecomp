#pragma once

#include "Kyoto/Audio/CVoiceSpatialParameters.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "rstl/optional_object.hpp"

namespace NAxal {

// What a voice effect does to the voices inside its bounds.
struct SVoiceEffectSettings {
  inline SVoiceEffectSettings() : mVolumeScale(1.f), mEffectSend(0.f) {}

  float mVolumeScale;
  float mEffectSend; // in dB
  SFilterSettings mVoiceFilter;
  SFilterSettings mAuxFilter; // for what goes to the acoustic effects
};
CHECK_SIZEOF(SVoiceEffectSettings, 0x28);

} // namespace NAxal

// A volume and filters for the voices in a part of the world. It fades in and out over a quarter second.
class CAxalVoiceEffect {
public:
  CAxalVoiceEffect(uint id, const NAxal::SAcousticBounds& bounds,
                   const NAxal::SVoiceEffectModulation& modulation,
                   const NAxal::SVoiceEffectSettings& settings);
  CAxalVoiceEffect(CAxalVoiceEffect&& other) = default;
  CAxalVoiceEffect& operator=(CAxalVoiceEffect&& other) = default;

  void FadeInAndContinue();
  void FadeOutAndShutdown();
  void UpdateModulation(const NAxal::SVoiceEffectModulation& modulation);
  // The new settings come in over the duration, once those before them are there.
  void UpdateSettings(const NAxal::SVoiceEffectSettings& settings, float duration);
  void Update(float dt, bool* changed, bool* finished);
  bool RecalcFadedSettings();
  float GetFadedVolumeScale(float usage) const;
  float GetFadedEffectSend(float usage) const;
  NAxal::SFilterSettings GetFadedVoiceFilter(float usage, uint sampleRate) const;
  NAxal::SFilterSettings GetFadedAuxFilter(float usage, uint sampleRate) const;
  // How much a voice gets of the effect. Without a listener only effects without shapes count.
  float ModulateUsageByBounds(float usage, const CVector3f* listener, const CVector3f& source) const;

  inline uint GetId() const { return mId; }
  inline const NAxal::SAcousticBounds& GetBounds() const { return mBounds; }
  inline const NAxal::SVoiceEffectModulation& GetModulation() const { return mModulation; }

private:
  uint mId;
  NAxal::SAcousticBounds mBounds;
  NAxal::SVoiceEffectModulation mModulation;
  NAxal::SVoiceEffectSettings mSettings;
  NAxal::SVoiceEffectSettings mFadedSettings;
  rstl::optional_object< NAxal::SVoiceEffectSettings > mTargetSettings;
  rstl::optional_object< NAxal::SVoiceEffectSettings > mNextSettings;
  float mFade;
  float mTargetTime;
  float mTargetDuration;
  float mNextDuration;
  bool mShuttingDown;
};
CHECK_SIZEOF(CAxalVoiceEffect, 0x188);
