#pragma once

#include "Kyoto/Audio/CAxalAcousticEffect.hpp"

class CDelayEffect final : public CAxalAcousticEffect {
public:
  CDelayEffect(const NAxal::SDelayProperties& properties, const NAxal::SChannelContribution& contribution,
               IAllocator* allocator);
  ~CDelayEffect() override;

  void ResetProperties(const NAxal::SDelayProperties& properties);

  bool Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry, float t) override;
  bool Update(CAxalSystem& system, float t) override;
  void Begin(CAxalSystem& system) override;
  void End(CAxalSystem& system) override;
  bool InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels, uint lane) override;
  void SendAllProperties() override;
  void SetMuted(bool muted) override;
  bool HasEnded(CAxalSystem& system) override;
  void SetWetDryMix(CAxalSystem& system, float mix) override;

private:
  NAxal::SDelayProperties mProperties;
  nn::audio::DelayType mDelay;
  nn::audio::DelayParameterSet mParameters;
};
CHECK_SIZEOF(CDelayEffect, 0x160);
