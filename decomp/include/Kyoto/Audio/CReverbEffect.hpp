#pragma once

#include "Kyoto/Audio/CAxalAcousticEffect.hpp"

class CReverbEffect final : public CAxalAcousticEffect {
public:
  CReverbEffect(const NAxal::SReverbProperties& properties, const NAxal::SChannelContribution& contribution,
                IAllocator* allocator);
  ~CReverbEffect() override;

  void ResetProperties(const NAxal::SReverbProperties& properties);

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
  NAxal::SReverbProperties mProperties;
  nn::audio::ReverbType mReverb;
  nn::audio::ReverbParameterSet mParameters;
};
CHECK_SIZEOF(CReverbEffect, 0x200);
