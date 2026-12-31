#pragma once

#include "Kyoto/Audio/CAxalCompressor.hpp"
#include "Kyoto/Audio/IAxalCPUEffect.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "Kyoto/Audio/NAxalBiQuad.hpp"
#include "nn/audio.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class IAllocator;

class CAxalCPUEffectDelay final : public IAxalCPUEffect {
public:
  CAxalCPUEffectDelay(const NAxal::SDelayProperties& properties, IAllocator* allocator); // the last isn't used
  ~CAxalCPUEffectDelay() override;

  void ResetProperties(const NAxal::SDelayProperties& properties);

  void Init(CAxalSystem& system, uint channels, float wetDry,
            const rstl::array< signed char, 6 >& indices) override;
  bool Update(float t) override;
  void SendProperties() override;
  NAxal::EEffectType GetType() const override;
  void Process(int* samples, uint count) override;

private:
  NAxal::SDelayProperties mProperties;
  nn::audio::AuxDelayType mDelay;
  nn::audio::DelayParameterSet mParameters;
  void* mBuffer;
};
CHECK_SIZEOF(CAxalCPUEffectDelay, 0x140);

class CAxalCPUEffectBiQuad final : public IAxalCPUEffect {
public:
  CAxalCPUEffectBiQuad(const NAxal::SFilterEffectProperties& properties, uint sampleRate);
  ~CAxalCPUEffectBiQuad() override;

  void SetBiQuad(const NAxal::SFilterEffectProperties& properties, uint sampleRate);
  void SetBiQuad(const NAxal::SFilterSettings& filter, uint sampleRate, float volume); // in dB

  void Init(CAxalSystem& system, uint channels, float wetDry,
            const rstl::array< signed char, 6 >& indices) override;
  void SendProperties() override;
  NAxal::EEffectType GetType() const override;
  void Process(int* samples, uint count) override;

private:
  // The last two samples of a channel, before and after the filter.
  struct SHistory {
    inline SHistory() : mIn1(0), mIn2(0), mOut1(0), mOut2(0) {}

    int mIn1;
    int mIn2;
    int mOut1;
    int mOut2;
  };

  rstl::reserved_vector< SHistory, 6 > mHistory;
  NAxalBiQuad::SBiQuadFilter mBiQuad;
  NAxal::SFilterSettings mFilter;
  int mVolume; // 65536 is 1
  uint mSampleRate;
};
CHECK_SIZEOF(CAxalCPUEffectBiQuad, 0x98);

class CAxalCPUEffectReverb final : public IAxalCPUEffect {
public:
  CAxalCPUEffectReverb(const NAxal::SReverbProperties& properties, IAllocator* allocator); // the last isn't used
  ~CAxalCPUEffectReverb() override;

  void ResetProperties(const NAxal::SReverbProperties& properties);

  void Init(CAxalSystem& system, uint channels, float wetDry,
            const rstl::array< signed char, 6 >& indices) override;
  bool Update(float t) override;
  void SendProperties() override;
  NAxal::EEffectType GetType() const override;
  void Process(int* samples, uint count) override;

private:
  NAxal::SReverbProperties mProperties;
  nn::audio::AuxReverbType mReverb;
  nn::audio::ReverbParameterSet mParameters;
  void* mBuffer;
};
CHECK_SIZEOF(CAxalCPUEffectReverb, 0x1e0);

class CAxalCPUEffectLimiter final : public IAxalCPUEffect {
public:
  explicit CAxalCPUEffectLimiter(const NAxal::SLimiterProperties& properties);
  ~CAxalCPUEffectLimiter() override;

  void ResetProperties(const NAxal::SLimiterProperties& properties);

  void Init(CAxalSystem& system, uint channels, float wetDry,
            const rstl::array< signed char, 6 >& indices) override;
  void SendProperties() override;
  NAxal::EEffectType GetType() const override;
  void Process(int* samples, uint count) override;

private:
  NAxal::SLimiterProperties mProperties;
  nn::audio::AuxLimiterType mLimiter;
  nn::audio::LimiterParameterSet mParameters;
  void* mBuffer;
};
CHECK_SIZEOF(CAxalCPUEffectLimiter, 0x48);

class CAxalCPUEffectCompressor final : public IAxalCPUEffect {
public:
  explicit CAxalCPUEffectCompressor(const NAxal::SCompressorProperties& properties);

  void SetCompression(const NAxal::SCompressorProperties& properties);
  void ConfigurePreset(NAxal::ECompressorPreset preset, float inputGain, float threshold, float outputGain,
                       bool autoGain);
  void SetPreset(NAxal::ECompressorPreset preset);

  void Init(CAxalSystem& system, uint channels, float wetDry,
            const rstl::array< signed char, 6 >& indices) override;
  void SendProperties() override;
  NAxal::EEffectType GetType() const override;
  void Process(int* samples, uint count) override;

private:
  SCompressorParameters mParameters;
  SCompressorState mState;
  void (*mProcess)(SCompressorState& state, int* samples, int count);
  SCompressorPresets mPresets;
};
CHECK_SIZEOF(CAxalCPUEffectCompressor, 0xa8);

class CAxalCPUEffectI3DL2Reverb final : public IAxalCPUEffect {
public:
  explicit CAxalCPUEffectI3DL2Reverb(const NAxal::SReverbI3DL2Properties& properties);
  ~CAxalCPUEffectI3DL2Reverb() override;

  void ResetProperties(const NAxal::SReverbI3DL2Properties& properties);

  void Init(CAxalSystem& system, uint channels, float wetDry,
            const rstl::array< signed char, 6 >& indices) override;
  bool Update(float t) override;
  void SendProperties() override;
  NAxal::EEffectType GetType() const override;
  void Process(int* samples, uint count) override;

private:
  NAxal::SReverbI3DL2Properties mProperties;
  nn::audio::AuxI3dl2ReverbType mReverb;
  nn::audio::I3dl2ReverbParameterSet mParameters;
  void* mBuffer;
};
CHECK_SIZEOF(CAxalCPUEffectI3DL2Reverb, 0x318);

// Only listens.
class CAxalCPUEffectSoundLevelMeter final : public IAxalCPUEffect {
public:
  explicit CAxalCPUEffectSoundLevelMeter(const NAxal::SSoundLevelMeterEffectProperties& properties);

  void Init(CAxalSystem& system, uint channels, float wetDry,
            const rstl::array< signed char, 6 >& indices) override;
  NAxal::EEffectType GetType() const override;
  void Process(int* samples, uint count) override;

  inline float GetLevel() const { return mLevel; }
  inline void SetProperties(const NAxal::SSoundLevelMeterEffectProperties& properties) {
    mProperties = properties;
  }

private:
  NAxal::SSoundLevelMeterEffectProperties mProperties;
  uint mChannels;
  float mLevel;
};
CHECK_SIZEOF(CAxalCPUEffectSoundLevelMeter, 0x18);
