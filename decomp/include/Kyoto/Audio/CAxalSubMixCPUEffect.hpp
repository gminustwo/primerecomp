#pragma once

#include "Kyoto/Audio/CAxalAcousticEffect.hpp"
#include "Kyoto/Audio/IAxalCPUEffect.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "nn/audio.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A chain of effects that the game computes itself.
class CAxalSubMixCPUEffect final : public IAxalSubMixEffect {
public:
  CAxalSubMixCPUEffect(const NAxal::SChannelContribution& contribution, IAllocator* allocator);
  ~CAxalSubMixCPUEffect() override;

  // The size of each of the two.
  size_t AllocEffectBuffers(CAxalSystem& system);
  void FreeEffectBuffers(CAxalSystem& system);
  uint AddEffectInternal(CAxalSystem& system, rstl::ncrc_ptr< IAxalCPUEffect > effect);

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
  CMutex mMutex;
  bool mRunning;
  float x64_;
  uint mChannels;
  uint mFrameSamples; // for each channel
  uint mTotalSamples;
  uint mMostSamples; // to take out of the console's buffer at once
  rstl::vector< rstl::ncrc_ptr< IAxalCPUEffect > > mEffects;
  nn::audio::AuxType mAux;
  IMappedMemory* mSendBuffer;
  IMappedMemory* mReturnBuffer;
};
CHECK_SIZEOF(CAxalSubMixCPUEffect, 0xa0);
