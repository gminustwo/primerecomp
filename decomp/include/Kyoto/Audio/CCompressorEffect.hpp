#pragma once

#include "Kyoto/Audio/CAxalAcousticEffect.hpp"
#include "Kyoto/Audio/CAxalCompressor.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "nn/audio.hpp"
#include "types.h"

// Works on the processor: the samples come out of the console's mix, and go back into it a little later.
class CCompressorEffect final : public CAxalAcousticEffect {
public:
  struct SCompressor {
    inline SCompressor() : mState(nullptr), mParameters(true) {}

    SCompressorState* mState;
    SCompressorParameters mParameters;
  };

  explicit CCompressorEffect(IAllocator* allocator);
  CCompressorEffect(const NAxal::SCompressorProperties& properties,
                    const NAxal::SChannelContribution& contribution, IAllocator* allocator);
  ~CCompressorEffect() override;

  void LoadInitialPresets();
  void ResetProperties(const NAxal::SCompressorProperties& properties);
  // Whether anything changed.
  bool ConfigurePreset(NAxal::ECompressorPreset preset, float inputGain, float threshold, float outputGain,
                       bool autoGain);
  void ResetPreset(NAxal::ECompressorPreset preset);
  // The size of each of the two.
  size_t AllocAuxBuffers(const nn::audio::AudioRendererParameter* parameter);
  void FreeEffectBuffers();
  void InitFinalMix(CAxalSystem& system);
  bool AdjustValues(float t);

  bool Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry, float t) override;
  bool Update(CAxalSystem& system, float t) override;
  void Begin(CAxalSystem& system) override;
  void End(CAxalSystem& system) override;
  bool InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels, uint lane) override;
  void SendAllProperties() override;
  void SetMuted(bool muted) override;
  bool HasEnded(CAxalSystem& system) override;
  void AuxUpdate() override;

private:
  // Where it is in the mix. The names are guesses.
  enum EPlace : int {
    kP_None = -1,
    kP_SubMix,
    kP_FinalMix,
  };

  bool InitCompressor(uint sampleRate);

  NAxal::SCompressorProperties mProperties;
  CMutex mMutex;
  uint mChannels;
  uint mFrameSamples; // for each channel
  uint mTotalSamples;
  bool mRunning;
  EPlace mPlace;
  nn::audio::AuxType mAux;
  SCompressor mCompressor;
  IMappedMemory* mSendBuffer;
  IMappedMemory* mReturnBuffer;
  SCompressorPresets mPresets;
};
CHECK_SIZEOF(CCompressorEffect, 0x1e8);
