#pragma once

#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "nn/audio.hpp"
#include "rstl/array.hpp"
#include "types.h"

class CAxalSystem;
class IAllocator;
class IMappedMemory;

// An effect that the console's renderer applies to one of its mixes.
class CAxalAcousticEffect {
public:
  virtual ~CAxalAcousticEffect();
  // On one of the wet mixes of the system.
  virtual bool Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry,
                    float t) = 0;
  // Sets everything that follows a curve. True when something changed.
  virtual bool Update(CAxalSystem& system, float t) = 0;
  virtual void Begin(CAxalSystem& system);
  virtual void End(CAxalSystem& system);
  // A lane is a set of 6 channels.
  virtual bool InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels, uint lane) = 0;
  virtual void SendAllProperties() = 0;
  virtual void SetMuted(bool muted) = 0;
  virtual bool HasEnded(CAxalSystem& system);
  virtual void SetReturnLevel(CAxalSystem& system, float level);
  virtual void SetChannelContributions(CAxalSystem& system, const NAxal::SChannelContribution& contribution);
  virtual void SetWetDryMix(CAxalSystem& system, float mix);
  virtual void AuxUpdate();

  // What SetReturnLevel scales.
  inline void SetReturnVolume(float volume) { mReturnLevel = volume; }

protected:
  inline CAxalAcousticEffect(const NAxal::SChannelContribution& contribution, IAllocator* allocator)
  : mWetMix(0)
  , mSubMix(nullptr)
  , mContribution(contribution)
  , mReturnLevel(1.f)
  , mInitialized(false)
  , mAllocator(allocator)
  , mBuffer(nullptr) {}

  void FreeEffectBuffer();
  static bool CheckUpdateValue(float* value, float constant, const CMayaSpline& spline, float t);
  void AllocateEffectBuffer(size_t size);
  static nn::TimeSpan ToTimespan(float milliseconds);
  void GetLaneIndicies(const CAxalSystem& system, int count, uint lane, rstl::array< signed char, 6 >& out);

  uint mWetMix; // 0 for none
  nn::audio::SubMixType* mSubMix; // when it isn't on a wet mix
  NAxal::SChannelContribution mContribution;
  float mReturnLevel;
  bool mInitialized;
  IAllocator* mAllocator; // null for the game's
  IMappedMemory* mBuffer;
};
CHECK_SIZEOF(CAxalAcousticEffect, 0x40);

// Several effects one after another on one wet mix.
class IAxalSubMixEffect : public CAxalAcousticEffect {
public:
  virtual void ClearEffectChain(CAxalSystem& system) = 0;
  // How many effects there are then.
  virtual uint AddEffect(CAxalSystem& system, const NAxal::SCompressorProperties& properties) = 0;
  virtual uint AddEffect(CAxalSystem& system, const NAxal::SDelayProperties& properties) = 0;
  virtual uint AddEffect(CAxalSystem& system, const NAxal::SFilterEffectProperties& properties) = 0;
  virtual uint AddEffect(CAxalSystem& system, const NAxal::SReverbProperties& properties) = 0;
  virtual uint AddEffect(CAxalSystem& system, const NAxal::SReverbI3DL2Properties& properties) = 0;
  virtual uint AddEffect(CAxalSystem& system, const NAxal::SReverbFieldProperties& properties) = 0;
  virtual uint AddEffect(CAxalSystem& system, const NAxal::SSoundLevelMeterEffectProperties& properties) = 0;
  virtual uint AddEffect(CAxalSystem& system, const NAxal::SLimiterProperties& properties) = 0;
  // The first effect is number 1.
  virtual void UpdateEffect(uint index, const NAxal::SCompressorProperties& properties) = 0;
  virtual void UpdateEffect(uint index, const NAxal::SDelayProperties& properties) = 0;
  virtual void UpdateEffect(uint index, const NAxal::SFilterEffectProperties& properties) = 0;
  virtual void UpdateEffect(uint index, const NAxal::SReverbProperties& properties) = 0;
  virtual void UpdateEffect(uint index, const NAxal::SReverbI3DL2Properties& properties) = 0;
  virtual void UpdateEffect(uint index, const NAxal::SReverbFieldProperties& properties) = 0;
  virtual void UpdateEffect(uint index, const NAxal::SSoundLevelMeterEffectProperties& properties) = 0;
  virtual void UpdateEffect(uint index, const NAxal::SLimiterProperties& properties) = 0;
  virtual void SetEffectMuted(uint index, bool muted) = 0;
  virtual float ReadSoundLevel(uint index) const = 0;

protected:
  inline IAxalSubMixEffect(const NAxal::SChannelContribution& contribution, IAllocator* allocator)
  : CAxalAcousticEffect(contribution, allocator) {}
};
