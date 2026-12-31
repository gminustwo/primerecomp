#pragma once

#include "Kyoto/Audio/CAxalAcousticEffect.hpp"

class CBiQuadEffect final : public CAxalAcousticEffect {
public:
  CBiQuadEffect(const NAxal::SFilterEffectProperties& properties,
                const NAxal::SChannelContribution& contribution);
  CBiQuadEffect(const NAxal::SFilterSettings& filter, const NAxal::SChannelContribution& contribution);
  ~CBiQuadEffect() override;

  void ResetProperties(const NAxal::SFilterEffectProperties& properties);
  void ResetProperties(const NAxal::SFilterSettings& filter);

  bool Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry, float t) override;
  bool Update(CAxalSystem& system, float t) override;
  void Begin(CAxalSystem& system) override;
  void End(CAxalSystem& system) override;
  bool InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels, uint lane) override;
  void SendAllProperties() override;
  void SetMuted(bool muted) override;
  bool HasEnded(CAxalSystem& system) override;

private:
  void ComputeBiQuad();

  NAxal::SFilterEffectProperties mProperties;
  nn::audio::BiquadFilterType mFilter;
  nn::audio::BiquadFilterParameter mParameter;
  bool mEnabled;
  uint mLane;
};
CHECK_SIZEOF(CBiQuadEffect, 0x78);
