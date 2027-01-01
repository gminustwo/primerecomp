#include "Kyoto/Audio/CAxalFinalMixEffect.hpp"

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAxalCPUEffects.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"

static const int kAuxFrames = 4; // how many frames the console's buffers hold

void CAxalFinalMixEffect::Begin(CAxalSystem& system) {
  nn::audio::SetAuxEnabled(&mAux, true);
  mRunning = true;
}

void CAxalFinalMixEffect::End(CAxalSystem& system) {
  mRunning = false;
  nn::audio::SetAuxEnabled(&mAux, false);
}

bool CAxalFinalMixEffect::HasEnded(CAxalSystem& system) {
  if (!nn::audio::IsAuxRemovable(&mAux)) {
    return false;
  }
  nn::audio::RemoveAux(system.GetRendererConfig(), &mAux, system.GetFinalMix());
  FreeEffectBuffers();
  mInitialized = false;
  return true;
}

void CAxalFinalMixEffect::FreeEffectBuffers() {
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    mapped->FreeMappedMemory(mReturnBuffer);
    mapped->FreeMappedMemory(mSendBuffer);
  }
  mSendBuffer = nullptr;
  mReturnBuffer = nullptr;
}

bool CAxalFinalMixEffect::Init(CAxalSystem& system) {
  mRunning = false;
  mChannels = NAxal::GetOutputChannels();
  mFrameSamples = system.GetRendererParameter().sampleCount;
  mTotalSamples = mFrameSamples * mChannels;
  mMostSamples = mTotalSamples * 4;
  for (rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects) {
    effect->Init(system, mChannels, 1.f, system.GetOutputMixerIndices());
    effect->SendProperties();
  }
  const size_t size = AllocEffectBuffers(&system.GetRendererParameter());
  if (nn::audio::AddAux(system.GetRendererConfig(), &mAux, system.GetFinalMix(), mSendBuffer->Address(),
                        mReturnBuffer->Address(), size)
          .IsFailure()) {
    return false;
  }
  const rstl::array< signed char, 6 > indices = system.GetOutputMixerIndices();
  nn::audio::SetAuxInputOutput(&mAux, &indices[0], &indices[0], mChannels);
  nn::audio::SetAuxEnabled(&mAux, false);
  mInitialized = true;
  return true;
}

size_t CAxalFinalMixEffect::AllocEffectBuffers(const nn::audio::AudioRendererParameter* parameter) {
  const size_t size = nn::audio::GetRequiredBufferSizeForAuxSendReturnBuffer(parameter, kAuxFrames, mChannels);
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    const size_t len = (size + 0x3f) & ~size_t(0x3f);
    const IAllocator::EHint hint = IAllocator::EHint(0x2000 | IAllocator::kHI_Aligned);
    mSendBuffer = mapped->AllocMappedMemory(len, 0x40, hint, IMappedMemory::kMT_Audio, nullptr);
    mReturnBuffer = mapped->AllocMappedMemory(len, 0x40, hint, IMappedMemory::kMT_Audio, nullptr);
  }
  return size;
}

void CAxalFinalMixEffect::AuxUpdate() {
  int* buffer = NAxalInternal::GetAuxWorkingBuffer();
  if (buffer == nullptr || !mRunning) {
    return;
  }
  while (const int read = nn::audio::ReadAuxSendBuffer(&mAux, buffer, mMostSamples)) {
    if (!mBypassed) {
      for (int* samples = buffer; samples < buffer + read; samples += mTotalSamples) {
        for (rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects) {
          if (!effect->IsMuted()) {
            effect->Process(samples, mFrameSamples);
          }
        }
      }
    }
    nn::audio::WriteAuxReturnBuffer(&mAux, buffer, read);
  }
}

void CAxalFinalMixEffect::SwapEffectChain(CAxalSystem& system,
                                          rstl::vector< rstl::ncrc_ptr< IAxalCPUEffect > >& effects) {
  mEffects.swap(effects);
  for (rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects) {
    effect->Init(system, mChannels, 1.f, system.GetOutputMixerIndices());
    effect->SendProperties();
  }
}

float CAxalFinalMixEffect::ReadSoundLevel() const {
  for (const rstl::ncrc_ptr< IAxalCPUEffect >& effect : mEffects) {
    if (effect.get() != nullptr && effect->GetType() == NAxal::kET_SoundLevelMeter) {
      return static_cast< const CAxalCPUEffectSoundLevelMeter* >(effect.get())->GetLevel();
    }
  }
  return 0.f;
}
