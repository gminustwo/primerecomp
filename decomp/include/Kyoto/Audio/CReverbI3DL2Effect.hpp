#pragma once

#include "Kyoto/Audio/CAxalAcousticEffect.hpp"

class CReverbI3DL2Effect final : public CAxalAcousticEffect {
public:
  CReverbI3DL2Effect(const NAxal::SReverbI3DL2Properties& properties,
                     const NAxal::SChannelContribution& contribution, IAllocator* allocator);
  ~CReverbI3DL2Effect() override;

  void ResetProperties(const NAxal::SReverbI3DL2Properties& properties);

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
  NAxal::SReverbI3DL2Properties mProperties;
  nn::audio::I3dl2ReverbType mReverb;
  nn::audio::I3dl2ReverbParameterSet mParameters;
};
CHECK_SIZEOF(CReverbI3DL2Effect, 0x338);
