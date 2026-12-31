#pragma once

#include "Kyoto/Audio/IAxalCPUEffect.hpp"
#include "nn/audio.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAxalSystem;
class IAllocator;
class IMappedMemory;

// The effects that everything goes through at the end.
class CAxalFinalMixEffect final {
public:
  inline explicit CAxalFinalMixEffect(IAllocator* allocator)
  : mAllocator(allocator)
  , mChannels(0)
  , mFrameSamples(0)
  , mTotalSamples(0)
  , mMostSamples(0)
  , mInitialized(false)
  , mRunning(false)
  , mBypassed(false)
  , mAux()
  , mSendBuffer(nullptr)
  , mReturnBuffer(nullptr) {}
  virtual ~CAxalFinalMixEffect() {}

  void Begin(CAxalSystem& system);
  void End(CAxalSystem& system);
  bool HasEnded(CAxalSystem& system);
  void FreeEffectBuffers();
  bool Init(CAxalSystem& system);
  // The size of each of the two.
  size_t AllocEffectBuffers(const nn::audio::AudioRendererParameter* parameter);
  void AuxUpdate();
  void SwapEffectChain(CAxalSystem& system, rstl::vector< rstl::ncrc_ptr< IAxalCPUEffect > >& effects);
  float ReadSoundLevel() const;

  inline bool IsInitialized() const { return mInitialized; }
  inline bool IsRunning() const { return mRunning; }

private:
  IAllocator* mAllocator;
  uint mChannels;
  uint mFrameSamples; // for each channel
  uint mTotalSamples;
  uint mMostSamples; // to take out of the console's buffer at once
  bool mInitialized;
  bool mRunning;
  bool mBypassed;
  rstl::vector< rstl::ncrc_ptr< IAxalCPUEffect > > mEffects;
  nn::audio::AuxType mAux;
  IMappedMemory* mSendBuffer;
  IMappedMemory* mReturnBuffer;
};
CHECK_SIZEOF(CAxalFinalMixEffect, 0x50);
