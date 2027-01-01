#include "Kyoto/Audio/CCompressorEffect.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/NAxalInternal.hpp"

static const int kAuxFrames = 4; // how many frames the console's buffers hold

// False when a parameter is out of its range.
static bool ApplyParameters(CCompressorEffect::SCompressor& compressor) {
  const SCompressorParameters& parameters = compressor.mParameters;
  if (!parameters.AreValid()) {
    return false;
  }
  SCompressorState& state = *compressor.mState;
  state.mActive = parameters.mActive;
  state.mRatio = parameters.mRatio;
  state.mKneeSlope = (1.f - 1.f / parameters.mRatio) / 6.f;
  state.mThreshold = parameters.mThreshold;
  state.mKneeStart = parameters.mThreshold - 1.5f;
  state.mKneeEnd = parameters.mThreshold + 1.5f;
  state.mAttackCoefficient = SCompressorState::GetCoefficient(parameters.mAttack, state.mSampleRate);
  state.mReleaseCoefficient = SCompressorState::GetCoefficient(parameters.mRelease, state.mSampleRate);
  state.mCoefficient = state.mAttackCoefficient;
  state.mAutoGain = parameters.mAutoGain;
  state.mInputGain = parameters.mInputGain;
  state.mMakeupGain = state.mAutoGain ? state.mThreshold * 0.5f * (1.f / state.mRatio + -1.f) + -3.f : 0.f;
  state.mOutputGain = NAxal::ConvertDbToScale(parameters.mOutputGain + state.mMakeupGain);
  return true;
}

static inline bool CanCompress(const CCompressorEffect::SCompressor* compressor, uint channels) {
  return compressor != nullptr && compressor->mState != nullptr && compressor->mState->mChannels == channels &&
         compressor->mState->mActive;
}

static void CompressMono(CCompressorEffect::SCompressor* compressor, int* samples, int count) {
  if (CanCompress(compressor, 1)) {
    CompressSamples< 1 >(*compressor->mState, samples, count);
  }
}

static void CompressStereo(CCompressorEffect::SCompressor* compressor, int* samples, int count) {
  if (CanCompress(compressor, 2)) {
    CompressSamples< 2 >(*compressor->mState, samples, count);
  }
}

static void CompressQuad(CCompressorEffect::SCompressor* compressor, int* samples, int count) {
  if (CanCompress(compressor, 4)) {
    CompressSamples< 4 >(*compressor->mState, samples, count);
  }
}

static void CompressSurround(CCompressorEffect::SCompressor* compressor, int* samples, int count) {
  if (CanCompress(compressor, 6)) {
    CompressSamples< 6 >(*compressor->mState, samples, count);
  }
}

CCompressorEffect::CCompressorEffect(IAllocator* allocator)
: CAxalAcousticEffect(NAxal::SChannelContribution(), allocator)
, mProperties()
, mMutex(CMutex::kR_Yes)
, mRunning(false)
, mPlace(kP_FinalMix)
, mAux()
, mSendBuffer(nullptr)
, mReturnBuffer(nullptr)
, mPresets() {
  LoadInitialPresets();
}

void CCompressorEffect::LoadInitialPresets() {
  ConfigurePreset(NAxal::kCP_First, 1.f, -9.f, -1.f, true);
  ConfigurePreset(NAxal::kCP_Second, 1.5f, -12.f, 1.f, true);
}

CCompressorEffect::CCompressorEffect(const NAxal::SCompressorProperties& properties,
                                     const NAxal::SChannelContribution& contribution, IAllocator* allocator)
: CAxalAcousticEffect(contribution, allocator)
, mProperties(properties)
, mMutex(CMutex::kR_Yes)
, mRunning(false)
, mPlace(kP_SubMix)
, mAux()
, mSendBuffer(nullptr)
, mReturnBuffer(nullptr)
, mPresets() {
  LoadInitialPresets();
  ResetProperties(properties);
}

void CCompressorEffect::ResetProperties(const NAxal::SCompressorProperties& properties) {
  mCompressor.mParameters.Set(properties);
}

CCompressorEffect::~CCompressorEffect() {
  mMutex.Lock();
  mRunning = false;
  mMutex.Unlock();
}

static inline bool ChangeValue(float& value, float to) {
  if (!(__builtin_fabsf(value - to) < 0.00001f)) {
    value = to;
    return true;
  }
  return false;
}

bool CCompressorEffect::ConfigurePreset(NAxal::ECompressorPreset preset, float inputGain, float threshold,
                                        float outputGain, bool autoGain) {
  bool changed = ChangeValue(mPresets.mThresholds[preset], threshold);
  changed |= ChangeValue(mPresets.mOutputGains[preset], outputGain);
  changed |= ChangeValue(mPresets.mInputGains[preset], inputGain);
  if (mPresets.mAutoGains[preset] != autoGain) {
    mPresets.mAutoGains[preset] = autoGain;
    changed = true;
  }
  return changed;
}

void CCompressorEffect::ResetPreset(NAxal::ECompressorPreset preset) {
  SCompressorParameters& parameters = mCompressor.mParameters;
  parameters.mRatio = 4.f;
  parameters.mAttack = 3.f;
  parameters.mRelease = 30.f;
  if (preset != NAxal::kCP_Off) {
    parameters.mThreshold = mPresets.mThresholds[preset];
    parameters.mOutputGain = mPresets.mOutputGains[preset];
    parameters.mInputGain = mPresets.mInputGains[preset];
    parameters.mAutoGain = mPresets.mAutoGains[preset];
    parameters.mActive = true;
  } else {
    parameters.mActive = false;
  }
  SendAllProperties();
}

void CCompressorEffect::SendAllProperties() {
  mMutex.Lock();
  ApplyParameters(mCompressor);
  mMutex.Unlock();
}

size_t CCompressorEffect::AllocAuxBuffers(const nn::audio::AudioRendererParameter* parameter) {
  const size_t size = nn::audio::GetRequiredBufferSizeForAuxSendReturnBuffer(parameter, kAuxFrames, mChannels);
  const size_t len = (size + 0x3f) & ~size_t(0x3f);
  const IAllocator::EHint hint = IAllocator::EHint(0x2000 | IAllocator::kHI_Aligned);
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator != nullptr &&
      mAllocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    mSendBuffer = mapped->AllocMappedMemory(len, 0x40, hint, IMappedMemory::kMT_Audio, nullptr);
    mReturnBuffer = mapped->AllocMappedMemory(len, 0x40, hint, IMappedMemory::kMT_Audio, nullptr);
  } else {
    mSendBuffer = CMemory::AllocMappedMemory(len, hint, IMappedMemory::kMT_Audio, IAllocator::kSC_Default, 0x40,
                                             nullptr, nullptr);
    mReturnBuffer = CMemory::AllocMappedMemory(len, hint, IMappedMemory::kMT_Audio, IAllocator::kSC_Default,
                                               0x40, nullptr, nullptr);
  }
  return size;
}

void CCompressorEffect::Begin(CAxalSystem& system) {
  mMutex.Lock();
  CAxalAcousticEffect::Begin(system);
  nn::audio::SetAuxEnabled(&mAux, true);
  mRunning = true;
  mMutex.Unlock();
}

void CCompressorEffect::End(CAxalSystem& system) {
  mMutex.Lock();
  mRunning = false;
  nn::audio::SetAuxEnabled(&mAux, false);
  CAxalAcousticEffect::End(system);
  mMutex.Unlock();
}

void CCompressorEffect::FreeEffectBuffers() {
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator != nullptr &&
      mAllocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    mapped->FreeMappedMemory(mReturnBuffer);
    mapped->FreeMappedMemory(mSendBuffer);
  } else {
    CMemory::FreeMappedMemory(mReturnBuffer);
    CMemory::FreeMappedMemory(mSendBuffer);
  }
  mSendBuffer = nullptr;
  mReturnBuffer = nullptr;
  delete mCompressor.mState;
  mCompressor.mState = nullptr;
}

bool CCompressorEffect::HasEnded(CAxalSystem& system) {
  if (mPlace != kP_None && CAxalAcousticEffect::HasEnded(system)) {
    mMutex.Lock();
    if (nn::audio::IsAuxRemovable(&mAux)) {
      if (mPlace == kP_FinalMix) {
        nn::audio::RemoveAux(system.GetRendererConfig(), &mAux, system.GetFinalMix());
      } else if (mPlace == kP_SubMix) {
        nn::audio::RemoveAux(system.GetRendererConfig(), &mAux,
                             mSubMix != nullptr ? mSubMix : system.WetMix(mWetMix));
      }
      FreeEffectBuffers();
      mInitialized = false;
      mPlace = kP_None;
    }
    mMutex.Unlock();
  }
  return mPlace == kP_None;
}

inline bool CCompressorEffect::InitCompressor(uint sampleRate) {
  SCompressorState* state = NEW SCompressorState();
  if (state == nullptr) {
    return false;
  }
  mCompressor.mState = state;
  state->mSampleRate = sampleRate;
  state->mActive = false;
  state->mChannels = mChannels;
  state->mLevelCoefficient = SCompressorState::GetCoefficient(50.f, state->mSampleRate);
  state->mLevel = 0.f;
  state->mTargetGain = 1.f;
  state->mGain = 1.f;
  if (!ApplyParameters(mCompressor)) {
    delete mCompressor.mState;
    mCompressor.mState = nullptr;
    return false;
  }
  return true;
}

void CCompressorEffect::InitFinalMix(CAxalSystem& system) {
  mMutex.Lock();
  mRunning = false;
  mPlace = kP_FinalMix;
  mChannels = NAxal::GetOutputChannels();
  mFrameSamples = system.GetRendererParameter().sampleCount;
  mTotalSamples = mFrameSamples * mChannels;
  InitCompressor(system.GetRendererParameter().sampleRate);
  const size_t size = AllocAuxBuffers(&system.GetRendererParameter());
  nn::audio::AddAux(system.GetRendererConfig(), &mAux, system.GetFinalMix(), mSendBuffer->Address(),
                    mReturnBuffer->Address(), size);
  const rstl::array< signed char, 6 >& indices = system.GetOutputMixerIndices();
  nn::audio::SetAuxInputOutput(&mAux, &indices[0], &indices[0], mChannels);
  nn::audio::SetAuxEnabled(&mAux, false);
  mWetMix = 0;
  mInitialized = true;
  mMutex.Unlock();
}

bool CCompressorEffect::InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels, uint lane) {
  mRunning = false;
  mPlace = kP_SubMix;
  mChannels = channels;
  mFrameSamples = system.GetRendererParameter().sampleCount;
  mTotalSamples = mFrameSamples * mChannels;
  if (!InitCompressor(system.GetRendererParameter().sampleRate)) {
    return false;
  }
  const size_t size = AllocAuxBuffers(&system.GetRendererParameter());
  if (nn::audio::AddAux(system.GetRendererConfig(), &mAux, mix, mSendBuffer->Address(), mReturnBuffer->Address(),
                        size)
          .IsFailure()) {
    return false;
  }
  mSubMix = mix;
  mWetMix = 0;
  mInitialized = true;
  SetWetDryMix(system, 1.f);
  rstl::array< signed char, 6 > indices;
  GetLaneIndicies(system, channels, lane, indices);
  nn::audio::SetAuxInputOutput(&mAux, &indices[0], &indices[0], mChannels);
  nn::audio::SetAuxEnabled(&mAux, false);
  return true;
}

bool CCompressorEffect::Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry,
                             float t) {
  if (!InitOnSubMix(system, system.WetMix(wetMix), channels, 0)) {
    return false;
  }
  mWetMix = wetMix;
  mSubMix = nullptr;
  Update(system, t);
  SetWetDryMix(system, wetDry);
  mReturnLevel = returnLevel;
  SetReturnLevel(system, 0.f);
  return true;
}

bool CCompressorEffect::Update(CAxalSystem& system, float t) {
  if (mPlace == kP_SubMix && AdjustValues(t)) {
    mMutex.Lock();
    ApplyParameters(mCompressor);
    mMutex.Unlock();
    return true;
  }
  return false;
}

bool CCompressorEffect::AdjustValues(float t) {
  SCompressorParameters& parameters = mCompressor.mParameters;
  bool changed =
      CheckUpdateValue(&parameters.mThreshold, mProperties.mThreshold, mProperties.mThresholdSpline, t);
  changed |= CheckUpdateValue(&parameters.mRatio, mProperties.mRatio, mProperties.mRatioSpline, t);
  changed |= CheckUpdateValue(&parameters.mAttack, mProperties.mAttack, mProperties.mAttackSpline, t);
  changed |= CheckUpdateValue(&parameters.mRelease, mProperties.mRelease, mProperties.mReleaseSpline, t);
  return changed;
}

void CCompressorEffect::SetMuted(bool muted) {}

void CCompressorEffect::AuxUpdate() {
  mMutex.Lock();
  if (mRunning) {
    const uint count = mFrameSamples;
    const int total = mTotalSamples;
    if (int* buffer = static_cast< int* >(NAxalInternal::GetAuxWorkingBuffer())) {
      void (*process)(SCompressor*, int*, int);
      switch (mChannels) {
      case 1:
        process = CompressMono;
        break;
      case 4:
        process = CompressQuad;
        break;
      case 6:
        process = CompressSurround;
        break;
      default:
        process = CompressStereo;
        break;
      }
      while (const int read = nn::audio::ReadAuxSendBuffer(&mAux, buffer, total * 4)) {
        for (int* samples = buffer; samples < buffer + read; samples += total) {
          process(&mCompressor, samples, count);
        }
        nn::audio::WriteAuxReturnBuffer(&mAux, buffer, read);
      }
    }
  }
  mMutex.Unlock();
}
