#include "Kyoto/Audio/CAxalSubMixCPUEffect.hpp"

#include "Kyoto/Audio/CAxalCPUEffects.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"

static const int kAuxFrames = 4; // how many frames the console's buffers hold

CAxalSubMixCPUEffect::CAxalSubMixCPUEffect(const NAxal::SChannelContribution& contribution, IAllocator* allocator)
: IAxalSubMixEffect(contribution, allocator)
, mMutex(CMutex::kR_Yes)
, mRunning(false)
, x64_(1.f)
, mChannels(0)
, mFrameSamples(0)
, mTotalSamples(0)
, mMostSamples(0)
, mSendBuffer(nullptr)
, mReturnBuffer(nullptr) {
  mEffects.reserve(1);
}

CAxalSubMixCPUEffect::~CAxalSubMixCPUEffect() {
  mMutex.Lock();
  mRunning = false;
  mMutex.Unlock();
}

void CAxalSubMixCPUEffect::Begin(CAxalSystem& system) {
  mMutex.Lock();
  CAxalAcousticEffect::Begin(system);
  nn::audio::SetAuxEnabled(&mAux, true);
  mRunning = true;
  mMutex.Unlock();
}

void CAxalSubMixCPUEffect::End(CAxalSystem& system) {
  mMutex.Lock();
  mRunning = false;
  nn::audio::SetAuxEnabled(&mAux, false);
  CAxalAcousticEffect::End(system);
  mMutex.Unlock();
}

bool CAxalSubMixCPUEffect::HasEnded(CAxalSystem& system) {
  if (!CAxalAcousticEffect::HasEnded(system)) {
    return false;
  }
  mMutex.Lock();
  bool ended = false;
  if (nn::audio::IsAuxRemovable(&mAux)) {
    mRunning = false;
    nn::audio::RemoveAux(system.GetRendererConfig(), &mAux, mSubMix);
    mSubMix = nullptr;
    FreeEffectBuffers(system);
    mInitialized = false;
    ended = true;
  }
  mMutex.Unlock();
  return ended;
}

void CAxalSubMixCPUEffect::FreeEffectBuffers(CAxalSystem& system) {
  if (IMappedMemory* buffer = mSendBuffer) {
    mSendBuffer = nullptr;
    system.ReleaseAuxEffectBuffer(buffer);
  }
  if (IMappedMemory* buffer = mReturnBuffer) {
    mReturnBuffer = nullptr;
    system.ReleaseAuxEffectBuffer(buffer);
  }
}

void CAxalSubMixCPUEffect::SetReturnLevel(CAxalSystem& system, float level) {
  if (!mInitialized || mWetMix == 0) {
    return;
  }
  if (nn::audio::SubMixType* mix = system.WetMix(mWetMix)) {
    nn::audio::SetSubMixVolume(mix, mReturnLevel * level);
  }
}

void CAxalSubMixCPUEffect::SetMuted(bool muted) {
  if (mInitialized) {
    nn::audio::SetAuxEnabled(&mAux, !muted);
  }
}

bool CAxalSubMixCPUEffect::InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels,
                                        uint lane) {
  mMutex.Lock();
  mRunning = false;
  mWetMix = 0;
  mSubMix = mix;
  mChannels = channels;
  mFrameSamples = system.GetRendererParameter().sampleCount;
  mTotalSamples = mFrameSamples * channels;
  mMostSamples = mTotalSamples * 4;
  // the effects see nothing but the channels of this mix
  rstl::array< signed char, 6 > own;
  for (uint i = 0; i < channels; ++i) {
    own[i] = i;
  }
  for (rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects) {
    effect->Init(system, channels, 1.f, own);
  }

  const size_t size = AllocEffectBuffers(system);
  const bool added = nn::audio::AddAux(system.GetRendererConfig(), &mAux, mix, mSendBuffer->Address(),
                                       mReturnBuffer->Address(), size)
                         .IsSuccess();
  if (added) {
    rstl::array< signed char, 6 > indices;
    GetLaneIndicies(system, mChannels, lane, indices);
    nn::audio::SetAuxInputOutput(&mAux, &indices[0], &indices[0], mChannels);
    nn::audio::SetAuxEnabled(&mAux, false);
    mInitialized = true;
  }
  mMutex.Unlock();
  return added;
}

size_t CAxalSubMixCPUEffect::AllocEffectBuffers(CAxalSystem& system) {
  const size_t size = nn::audio::GetRequiredBufferSizeForAuxSendReturnBuffer(&system.GetRendererParameter(),
                                                                             kAuxFrames, mChannels);
  mSendBuffer = system.GetAuxEffectBuffer();
  mReturnBuffer = system.GetAuxEffectBuffer();
  return size;
}

bool CAxalSubMixCPUEffect::Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry,
                                float t) {
  if (!InitOnSubMix(system, system.WetMix(wetMix), channels, 0)) {
    return false;
  }
  mWetMix = wetMix;
  mReturnLevel = returnLevel;
  SetReturnLevel(system, 0.f);
  SetWetDryMix(system, wetDry);
  for (rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects) {
    effect->Update(t);
  }
  SendAllProperties();
  return true;
}

void CAxalSubMixCPUEffect::SendAllProperties() {
  mMutex.Lock();
  for (rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects) {
    effect->SendProperties();
  }
  mMutex.Unlock();
}

bool CAxalSubMixCPUEffect::Update(CAxalSystem& system, float t) {
  bool changed = false;
  for (rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects) {
    changed |= effect->Update(t);
  }
  if (changed) {
    SendAllProperties();
  }
  return changed;
}

void CAxalSubMixCPUEffect::AuxUpdate() {
  int* buffer = NAxalInternal::GetAuxWorkingBuffer();
  if (buffer == nullptr || !mRunning) {
    return;
  }
  mMutex.Lock();
  if (mRunning) {
    while (const int read = nn::audio::ReadAuxSendBuffer(&mAux, buffer, mMostSamples)) {
      for (int* samples = buffer; samples < buffer + read; samples += mTotalSamples) {
        for (rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects) {
          if (!effect->IsMuted()) {
            effect->Process(samples, mFrameSamples);
          }
        }
      }
      nn::audio::WriteAuxReturnBuffer(&mAux, buffer, read);
    }
  }
  mMutex.Unlock();
}

void CAxalSubMixCPUEffect::ClearEffectChain(CAxalSystem& system) {
  if (mInitialized) {
    mMutex.Lock();
    mEffects.clear();
    mMutex.Unlock();
  } else {
    mEffects.clear();
  }
}

uint CAxalSubMixCPUEffect::AddEffectInternal(CAxalSystem& system, rstl::ncrc_ptr< IAxalCPUEffect > effect) {
  if (mInitialized) {
    mMutex.Lock();
    effect->Init(system, mChannels, 1.f, system.GetWorldMixerIndices());
    effect->SendProperties();
    mEffects.reserve(ulong(mEffects.size()) + 1);
    mEffects.push_back(effect);
    mMutex.Unlock();
  } else {
    mEffects.reserve(ulong(mEffects.size()) + 1);
    mEffects.push_back(effect);
  }
  return mEffects.size();
}

uint CAxalSubMixCPUEffect::AddEffect(CAxalSystem& system, const NAxal::SCompressorProperties& properties) {
  return AddEffectInternal(system, rstl::make_ncrc_ptr< CAxalCPUEffectCompressor >(properties));
}

uint CAxalSubMixCPUEffect::AddEffect(CAxalSystem& system, const NAxal::SDelayProperties& properties) {
  return AddEffectInternal(system, rstl::make_ncrc_ptr< CAxalCPUEffectDelay >(properties, mAllocator));
}

uint CAxalSubMixCPUEffect::AddEffect(CAxalSystem& system, const NAxal::SFilterEffectProperties& properties) {
  return AddEffectInternal(system, rstl::make_ncrc_ptr< CAxalCPUEffectBiQuad >(properties, NAxal::GetSampleRate()));
}

uint CAxalSubMixCPUEffect::AddEffect(CAxalSystem& system, const NAxal::SReverbProperties& properties) {
  return AddEffectInternal(system, rstl::make_ncrc_ptr< CAxalCPUEffectReverb >(properties, mAllocator));
}

uint CAxalSubMixCPUEffect::AddEffect(CAxalSystem& system, const NAxal::SReverbI3DL2Properties& properties) {
  return AddEffectInternal(system, rstl::make_ncrc_ptr< CAxalCPUEffectI3DL2Reverb >(properties));
}

uint CAxalSubMixCPUEffect::AddEffect(CAxalSystem& system, const NAxal::SReverbFieldProperties& properties) {
  return AddEffectInternal(system, rstl::make_ncrc_ptr< CAxalCPUEffectI3DL2Reverb >(NAxal::SReverbI3DL2Properties()));
}

uint CAxalSubMixCPUEffect::AddEffect(CAxalSystem& system,
                                     const NAxal::SSoundLevelMeterEffectProperties& properties) {
  return AddEffectInternal(system, rstl::make_ncrc_ptr< CAxalCPUEffectSoundLevelMeter >(properties));
}

uint CAxalSubMixCPUEffect::AddEffect(CAxalSystem& system, const NAxal::SLimiterProperties& properties) {
  return AddEffectInternal(system, rstl::make_ncrc_ptr< CAxalCPUEffectLimiter >(properties));
}

void CAxalSubMixCPUEffect::UpdateEffect(uint index, const NAxal::SCompressorProperties& properties) {
  if (index != 0) {
    mMutex.Lock();
    static_cast< CAxalCPUEffectCompressor* >(mEffects[index - 1].get())->SetCompression(properties);
    mMutex.Unlock();
  }
}

void CAxalSubMixCPUEffect::UpdateEffect(uint index, const NAxal::SDelayProperties& properties) {
  if (index != 0) {
    mMutex.Lock();
    static_cast< CAxalCPUEffectDelay* >(mEffects[index - 1].get())->ResetProperties(properties);
    mMutex.Unlock();
  }
}

void CAxalSubMixCPUEffect::UpdateEffect(uint index, const NAxal::SFilterEffectProperties& properties) {
  if (index != 0) {
    mMutex.Lock();
    static_cast< CAxalCPUEffectBiQuad* >(mEffects[index - 1].get())->SetBiQuad(properties, NAxal::GetSampleRate());
    mMutex.Unlock();
  }
}

void CAxalSubMixCPUEffect::UpdateEffect(uint index, const NAxal::SReverbProperties& properties) {
  if (index != 0) {
    mMutex.Lock();
    static_cast< CAxalCPUEffectReverb* >(mEffects[index - 1].get())->ResetProperties(properties);
    mMutex.Unlock();
  }
}

void CAxalSubMixCPUEffect::UpdateEffect(uint index, const NAxal::SReverbI3DL2Properties& properties) {
  if (index != 0) {
    mMutex.Lock();
    static_cast< CAxalCPUEffectI3DL2Reverb* >(mEffects[index - 1].get())->ResetProperties(properties);
    mMutex.Unlock();
  }
}

void CAxalSubMixCPUEffect::UpdateEffect(uint index, const NAxal::SReverbFieldProperties& properties) {}

void CAxalSubMixCPUEffect::UpdateEffect(uint index, const NAxal::SSoundLevelMeterEffectProperties& properties) {
  if (index != 0 && index <= uint(mEffects.size())) {
    static_cast< CAxalCPUEffectSoundLevelMeter* >(mEffects[index - 1].get())->SetProperties(properties);
  }
}

void CAxalSubMixCPUEffect::UpdateEffect(uint index, const NAxal::SLimiterProperties& properties) {
  if (index != 0 && index <= uint(mEffects.size())) {
    static_cast< CAxalCPUEffectLimiter* >(mEffects[index - 1].get())->ResetProperties(properties);
  }
}

void CAxalSubMixCPUEffect::SetEffectMuted(uint index, bool muted) {
  if (index == 0) {
    mMutex.Lock();
    for (rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects) {
      effect->SetMuted(muted);
    }
    mMutex.Unlock();
  } else if (index <= uint(mEffects.size())) {
    mMutex.Lock();
    mEffects[index - 1]->SetMuted(muted);
    mMutex.Unlock();
  }
}

float CAxalSubMixCPUEffect::ReadSoundLevel(uint index) const {
  if (index != 0 && index <= uint(mEffects.size())) {
    const IAxalCPUEffect* effect = mEffects[index - 1].get();
    if (effect != nullptr && effect->GetType() == NAxal::kET_SoundLevelMeter) {
      return static_cast< const CAxalCPUEffectSoundLevelMeter* >(effect)->GetLevel();
    }
  }
  return 0.f;
}
