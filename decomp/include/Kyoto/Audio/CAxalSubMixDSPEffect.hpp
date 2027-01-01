#pragma once

#include "Kyoto/Audio/CAxalAcousticEffect.hpp"
#include "nn/audio.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A chain of effects that the console computes, as far as it knows them.
class CAxalSubMixDSPEffect final : public IAxalSubMixEffect {
public:
  CAxalSubMixDSPEffect(const NAxal::SChannelContribution& contribution, IAllocator* allocator);
  ~CAxalSubMixDSPEffect() override;

  uint AddEffectInternal(rstl::ncrc_ptr< CAxalAcousticEffect > effect);

  bool Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry, float t) override;
  bool Update(CAxalSystem& system, float t) override;
  void Begin(CAxalSystem& system) override;
  void End(CAxalSystem& system) override;
  bool InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels, uint lane) override;
  void SendAllProperties() override;
  void SetMuted(bool muted) override;
  bool HasEnded(CAxalSystem& system) override;
  void SetReturnLevel(CAxalSystem& system, float level) override;
  void AuxUpdate() override;
  void ClearEffectChain(CAxalSystem& system) override;
  uint AddEffect(CAxalSystem& system, const NAxal::SCompressorProperties& properties) override;
  uint AddEffect(CAxalSystem& system, const NAxal::SDelayProperties& properties) override;
  uint AddEffect(CAxalSystem& system, const NAxal::SFilterEffectProperties& properties) override;
  uint AddEffect(CAxalSystem& system, const NAxal::SReverbProperties& properties) override;
  uint AddEffect(CAxalSystem& system, const NAxal::SReverbI3DL2Properties& properties) override;
  uint AddEffect(CAxalSystem& system, const NAxal::SReverbFieldProperties& properties) override;
  uint AddEffect(CAxalSystem& system, const NAxal::SSoundLevelMeterEffectProperties& properties) override;
  uint AddEffect(CAxalSystem& system, const NAxal::SLimiterProperties& properties) override;
  void UpdateEffect(uint index, const NAxal::SCompressorProperties& properties) override;
  void UpdateEffect(uint index, const NAxal::SDelayProperties& properties) override;
  void UpdateEffect(uint index, const NAxal::SFilterEffectProperties& properties) override;
  void UpdateEffect(uint index, const NAxal::SReverbProperties& properties) override;
  void UpdateEffect(uint index, const NAxal::SReverbI3DL2Properties& properties) override;
  void UpdateEffect(uint index, const NAxal::SReverbFieldProperties& properties) override;
  void UpdateEffect(uint index, const NAxal::SSoundLevelMeterEffectProperties& properties) override;
  void UpdateEffect(uint index, const NAxal::SLimiterProperties& properties) override;
  void SetEffectMuted(uint index, bool muted) override; // 0 for all
  float ReadSoundLevel(uint index) const override;

private:
  typedef rstl::vector< rstl::ncrc_ptr< CAxalAcousticEffect > > TEffects;

  ulong x40_; // nothing sets it
  TEffects mEffects;
  TEffects mEndingEffects; // those the console still has to let go
};
CHECK_SIZEOF(CAxalSubMixDSPEffect, 0x68);
