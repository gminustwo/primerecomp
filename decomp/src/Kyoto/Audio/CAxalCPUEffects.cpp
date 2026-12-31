#include "Kyoto/Audio/CAxalCPUEffects.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "rstl/algorithm.hpp"

static const long kMaxDelay = 2;             // seconds
static const float kMaxLimiterTime = 300.f; // milliseconds

static inline float Evaluate(float constant, const CMayaSpline& spline, float t) {
  return spline.GetKnotCount() != 0 ? spline.EvaluateAt(t, nullptr) : constant;
}

static inline bool UpdateValue(float& value, float constant, const CMayaSpline& spline, float t) {
  const float current = Evaluate(constant, spline, t);
  if (value != current) {
    value = current;
    return true;
  }
  return false;
}

static inline nn::TimeSpan ToTimeSpan(float milliseconds) {
  return nn::TimeSpan::FromNanoSeconds(long(milliseconds * 1000000.f));
}

CAxalCPUEffectDelay::CAxalCPUEffectDelay(const NAxal::SDelayProperties& properties, IAllocator* allocator)
: mProperties(properties), mDelay(), mParameters(), mBuffer(nullptr) {
  ResetProperties(properties);
}

void CAxalCPUEffectDelay::ResetProperties(const NAxal::SDelayProperties& properties) {
  mProperties = properties;
  mParameters.delayTime = ToTimeSpan(properties.mTime);
  mParameters.inGain = NAxal::ConvertDbToSaturatedScale(properties.mInGain);
  mParameters.feedbackGain = properties.mFeedback;
  mParameters.outGain = NAxal::ConvertDbToSaturatedScale(properties.mWetGain);
  mParameters.channelSpread = properties.mSpread;
  mParameters.lowPassAmount = 1.f - mProperties.mLowPass;
}

CAxalCPUEffectDelay::~CAxalCPUEffectDelay() {
  if (mBuffer != nullptr) {
    CMemory::Free(mBuffer);
    mBuffer = nullptr;
  }
}

NAxal::EEffectType CAxalCPUEffectDelay::GetType() const { return NAxal::kET_Delay; }

void CAxalCPUEffectDelay::Init(CAxalSystem& system, uint channels, float wetDry,
                               const rstl::array< signed char, 6 >& indices) {
  const nn::TimeSpan longest = nn::TimeSpan::FromSeconds(kMaxDelay);
  const size_t size =
      nn::audio::GetRequiredBufferSizeForAuxDelay(longest, system.GetRendererParameter().sampleRate, channels);
  mBuffer = CMemory::Alloc(size, IAllocator::kHI_Aligned, IAllocator::kSC_Default, 0x40, "NA", "uint8");
  nn::audio::InitializeAuxDelay(&mDelay, mBuffer, size, longest, system.GetRendererParameter().sampleRate,
                                channels);
  nn::audio::SetAuxDelayInputOutput(&mDelay, &indices[0], &indices[0], channels);
}

void CAxalCPUEffectDelay::SendProperties() { nn::audio::SetAuxDelayParameters(&mDelay, &mParameters); }

bool CAxalCPUEffectDelay::Update(float t) {
  mParameters.delayTime = ToTimeSpan(Evaluate(mProperties.mTime, mProperties.mTimeSpline, t));
  UpdateValue(mParameters.feedbackGain, mProperties.mFeedback, mProperties.mFeedbackSpline, t);
  UpdateValue(mParameters.channelSpread, mProperties.mSpread, mProperties.mSpreadSpline, t);
  float lowPass = 0.f;
  if (UpdateValue(lowPass, mProperties.mLowPass, mProperties.mLowPassSpline, t)) {
    mParameters.lowPassAmount = 1.f - lowPass;
  }
  return true;
}

void CAxalCPUEffectDelay::Process(int* samples, uint count) {
  nn::audio::ProcessAuxDelay(&mDelay, samples, samples, count);
}

CAxalCPUEffectBiQuad::CAxalCPUEffectBiQuad(const NAxal::SFilterEffectProperties& properties, uint sampleRate) {
  SetBiQuad(properties, sampleRate);
}

void CAxalCPUEffectBiQuad::SendProperties() { mFilter.ComputeFilter(mBiQuad, mSampleRate); }

NAxal::EEffectType CAxalCPUEffectBiQuad::GetType() const { return NAxal::kET_Filter; }

void CAxalCPUEffectBiQuad::Init(CAxalSystem& system, uint channels, float wetDry,
                                const rstl::array< signed char, 6 >& indices) {
  mHistory.clear();
  mHistory.resize(channels, SHistory());
}

void CAxalCPUEffectBiQuad::SetBiQuad(const NAxal::SFilterEffectProperties& properties, uint sampleRate) {
  SetBiQuad(properties.mFilter, sampleRate, properties.mMix);
}

void CAxalCPUEffectBiQuad::SetBiQuad(const NAxal::SFilterSettings& filter, uint sampleRate, float volume) {
  mFilter = filter;
  mVolume = int(NAxal::ConvertDbToSaturatedScale(volume) * 65536.f);
  mSampleRate = sampleRate;
  mFilter.ComputeFilter(mBiQuad, sampleRate);
}

void CAxalCPUEffectBiQuad::Process(int* samples, uint count) {
  if (mFilter.mType == NAxal::kFT_None) {
    return;
  }
  for (SHistory& history : mHistory) {
    for (int* end = samples + count; samples != end; ++samples) {
      const int in = *samples;
      const long sum = long(in) * mBiQuad.mB0 + long(history.mIn1) * mBiQuad.mB1 + long(history.mIn2) * mBiQuad.mB2 +
                       long(history.mOut1) * mBiQuad.mA1 + long(history.mOut2) * mBiQuad.mA2;
      const long out = sum >> 14;
      history.mIn2 = history.mIn1;
      history.mIn1 = in;
      history.mOut2 = history.mOut1;
      history.mOut1 = int(out);
      *samples = int(out * mVolume >> 16);
    }
  }
}

CAxalCPUEffectBiQuad::~CAxalCPUEffectBiQuad() {}

// The late mode that goes with each early mode.
static const NAxal::EReverbLateMode skDefaultLateModes[] = {
    NAxal::kRLM_Room, NAxal::kRLM_Room, NAxal::kRLM_Hall, NAxal::kRLM_Cathedral, NAxal::kRLM_Cathedral,
};

CAxalCPUEffectReverb::CAxalCPUEffectReverb(const NAxal::SReverbProperties& properties, IAllocator* allocator)
: mProperties(properties), mReverb(), mParameters(), mBuffer(nullptr) {
  ResetProperties(properties);
}

void CAxalCPUEffectReverb::ResetProperties(const NAxal::SReverbProperties& properties) {
  mProperties = properties;
  mParameters.earlyMode = mProperties.mEarlyMode;
  NAxal::EReverbLateMode lateMode = mProperties.mLateMode;
  if (lateMode == NAxal::kRLM_Default2 || lateMode == NAxal::kRLM_Default) {
    lateMode = skDefaultLateModes[uint(mProperties.mEarlyMode)];
  }
  mParameters.lateMode = lateMode;
  mParameters.preDelayTime = mProperties.mPreDelay;
  mParameters.decayTime = mProperties.mDecayTime;
  mParameters.hfDecayRatio = mProperties.mHFDecayRatio;
  mParameters.coloration = mProperties.mColoration;
  mParameters.earlyGain = mProperties.mEarlyGain;
  mParameters.lateGain = mProperties.mLateGain;
  mParameters.reverbGain = 1.f;
  mParameters.outGain = 1.f;
}

CAxalCPUEffectReverb::~CAxalCPUEffectReverb() {
  if (mBuffer != nullptr) {
    CMemory::Free(mBuffer);
    mBuffer = nullptr;
  }
}

NAxal::EEffectType CAxalCPUEffectReverb::GetType() const { return NAxal::kET_Reverb; }

void CAxalCPUEffectReverb::Init(CAxalSystem& system, uint channels, float wetDry,
                                const rstl::array< signed char, 6 >& indices) {
  const size_t size =
      nn::audio::GetRequiredBufferSizeForAuxReverb(system.GetRendererParameter().sampleRate, channels);
  mBuffer = CMemory::Alloc(size, IAllocator::kHI_Aligned, IAllocator::kSC_Default, 0x40, nullptr, nullptr);
  nn::audio::InitializeAuxReverb(&mReverb, mBuffer, size, system.GetRendererParameter().sampleRate, channels);
  nn::audio::SetAuxReverbInputOutput(&mReverb, &indices[0], &indices[0], channels);
  float wet = 1.f;
  float dry = 0.f;
  NAxal::ComputeEqualPowerCrossfadeGains(wetDry, dry, wet);
  mParameters.dryGain = dry;
  mParameters.reverbGain = wet;
}

void CAxalCPUEffectReverb::SendProperties() {
  if (mBuffer != nullptr) {
    nn::audio::SetAuxReverbParameters(&mReverb, &mParameters);
  }
}

bool CAxalCPUEffectReverb::Update(float t) {
  bool changed = UpdateValue(mParameters.preDelayTime, mProperties.mPreDelay, mProperties.mPreDelaySpline, t);
  changed |= UpdateValue(mParameters.decayTime, mProperties.mDecayTime, mProperties.mDecayTimeSpline, t);
  changed |= UpdateValue(mParameters.hfDecayRatio, mProperties.mHFDecayRatio, mProperties.mHFDecayRatioSpline, t);
  changed |= UpdateValue(mParameters.coloration, mProperties.mColoration, mProperties.mColorationSpline, t);
  changed |= UpdateValue(mParameters.earlyGain, mProperties.mEarlyGain, mProperties.mEarlyGainSpline, t);
  changed |= UpdateValue(mParameters.lateGain, mProperties.mLateGain, mProperties.mLateGainSpline, t);
  return changed;
}

void CAxalCPUEffectReverb::Process(int* samples, uint count) {
  if (mBuffer != nullptr) {
    nn::audio::ProcessAuxReverb(&mReverb, samples, samples, count);
  }
}

CAxalCPUEffectLimiter::CAxalCPUEffectLimiter(const NAxal::SLimiterProperties& properties)
: mParameters(), mBuffer(nullptr) {
  ResetProperties(properties);
}

void CAxalCPUEffectLimiter::ResetProperties(const NAxal::SLimiterProperties& properties) {
  mProperties = properties;
  mParameters.attackTime = ToTimeSpan(CMath::Clamp(1.f, properties.mAttack, kMaxLimiterTime));
  mParameters.releaseTime = ToTimeSpan(CMath::Clamp(1.f, properties.mRelease, kMaxLimiterTime));
  const int threshold = int(NAxal::ConvertDbToScale(properties.mThreshold) * 32767.f);
  mParameters.threshold = rstl::max_val(1, rstl::min_val(threshold, 32767));
}

CAxalCPUEffectLimiter::~CAxalCPUEffectLimiter() {
  if (mBuffer != nullptr) {
    CMemory::Free(mBuffer);
    mBuffer = nullptr;
  }
}

NAxal::EEffectType CAxalCPUEffectLimiter::GetType() const { return NAxal::kET_Limiter; }

void CAxalCPUEffectLimiter::Init(CAxalSystem& system, uint channels, float wetDry,
                                 const rstl::array< signed char, 6 >& indices) {
  const nn::TimeSpan longest = nn::TimeSpan::FromMilliSeconds(300);
  const size_t size =
      nn::audio::GetRequiredBufferSizeForAuxLimiter(longest, system.GetRendererParameter().sampleRate, channels);
  mBuffer = CMemory::Alloc(size, IAllocator::kHI_Aligned, IAllocator::kSC_Default, 0x40, "NA", "uint8");
  nn::audio::InitializeAuxLimiter(&mLimiter, mBuffer, size, longest, longest,
                                  system.GetRendererParameter().sampleRate, channels);
  nn::audio::SetAuxLimiterInputOutput(&mLimiter, &indices[0], &indices[0], channels);
}

void CAxalCPUEffectLimiter::SendProperties() { nn::audio::SetAuxLimiterParameters(&mLimiter, &mParameters); }

void CAxalCPUEffectLimiter::Process(int* samples, uint count) {
  nn::audio::ProcessAuxLimiter(&mLimiter, samples, samples, count);
}

CAxalCPUEffectCompressor::CAxalCPUEffectCompressor(const NAxal::SCompressorProperties& properties)
: mParameters(false) {
  SetCompression(properties);
  ConfigurePreset(NAxal::kCP_First, 1.f, -9.f, -1.f, true);
  ConfigurePreset(NAxal::kCP_Second, 1.5f, -12.f, 1.f, true);
}

void CAxalCPUEffectCompressor::SetCompression(const NAxal::SCompressorProperties& properties) {
  mParameters.Set(properties);
  SendProperties();
}

void CAxalCPUEffectCompressor::ConfigurePreset(NAxal::ECompressorPreset preset, float inputGain, float threshold,
                                               float outputGain, bool autoGain) {
  mPresets.mThresholds[preset] = threshold;
  mPresets.mOutputGains[preset] = outputGain;
  mPresets.mInputGains[preset] = inputGain;
  mPresets.mAutoGains[preset] = autoGain;
}

NAxal::EEffectType CAxalCPUEffectCompressor::GetType() const { return NAxal::kET_Compressor; }

void CAxalCPUEffectCompressor::SetPreset(NAxal::ECompressorPreset preset) {
  mParameters.mRatio = 4.f;
  mParameters.mAttack = 3.f;
  mParameters.mRelease = 30.f;
  if (preset != NAxal::kCP_Off) {
    mParameters.mThreshold = mPresets.mThresholds[preset];
    mParameters.mOutputGain = mPresets.mOutputGains[preset];
    mParameters.mInputGain = mPresets.mInputGains[preset];
    mParameters.mAutoGain = mPresets.mAutoGains[preset];
    mParameters.mActive = true;
  } else {
    mParameters.mActive = false;
  }
  SendProperties();
}

void CAxalCPUEffectCompressor::SendProperties() {
  if (!mParameters.AreValid()) {
    return;
  }
  mState.mActive = mParameters.mActive;
  mState.mSampleRate = NAxal::GetSampleRate();
  mState.mThreshold = mParameters.mThreshold;
  mState.mRatio = mParameters.mRatio;
  // has the other sign in CCompressorEffect; here the knee makes it louder
  mState.mKneeSlope = (1.f - 1.f / mParameters.mRatio) / -6.f;
  mState.mKneeStart = mParameters.mThreshold - 1.5f;
  mState.mKneeEnd = mParameters.mThreshold + 1.5f;
  mState.mAttackCoefficient = SCompressorState::GetCoefficient(mParameters.mAttack, mState.mSampleRate);
  mState.mReleaseCoefficient = SCompressorState::GetCoefficient(mParameters.mRelease, mState.mSampleRate);
  mState.mCoefficient = mState.mAttackCoefficient;
  mState.mAutoGain = mParameters.mAutoGain;
  mState.mInputGain = mParameters.mInputGain;
  mState.mMakeupGain =
      mState.mAutoGain ? mState.mThreshold * 0.5f * (1.f / mState.mRatio + -1.f) + -3.f : 0.f;
  mState.mOutputGain = NAxal::ConvertDbToScale(mParameters.mOutputGain + mState.mMakeupGain);
}

static void CompressMono(SCompressorState& state, int* samples, int count) {
  CompressSamples< 1 >(state, samples, count);
}

static void CompressStereo(SCompressorState& state, int* samples, int count) {
  CompressSamples< 2 >(state, samples, count);
}

static void CompressQuad(SCompressorState& state, int* samples, int count) {
  CompressSamples< 4 >(state, samples, count);
}

static void CompressSurround(SCompressorState& state, int* samples, int count) {
  CompressSamples< 6 >(state, samples, count);
}

void CAxalCPUEffectCompressor::Init(CAxalSystem& system, uint channels, float wetDry,
                                    const rstl::array< signed char, 6 >& indices) {
  mParameters.mActive = true;
  switch (channels) {
  case 1:
    mProcess = CompressMono;
    break;
  case 4:
    mProcess = CompressQuad;
    break;
  case 6:
    mProcess = CompressSurround;
    break;
  default:
    mProcess = CompressStereo;
    break;
  }
  mState.mActive = false;
  mState.mSampleRate = NAxal::GetSampleRate();
  mState.mChannels = channels;
  mState.mLevelCoefficient = SCompressorState::GetCoefficient(50.f, mState.mSampleRate);
  mState.mLevel = 0.f;
  mState.mTargetGain = 1.f;
  mState.mGain = 1.f;
  SendProperties();
}

void CAxalCPUEffectCompressor::Process(int* samples, uint count) {
  if (mProcess != nullptr && mState.mActive) {
    mProcess(mState, samples, count);
  }
}

CAxalCPUEffectI3DL2Reverb::CAxalCPUEffectI3DL2Reverb(const NAxal::SReverbI3DL2Properties& properties)
: mProperties(properties), mReverb(), mParameters(), mBuffer(nullptr) {
  ResetProperties(properties);
}

void CAxalCPUEffectI3DL2Reverb::ResetProperties(const NAxal::SReverbI3DL2Properties& properties) {
  mProperties = properties;
  mParameters.roomGain = mProperties.mRoom;
  mParameters.roomHfGain = mProperties.mRoomHF;
  mParameters.lateReverbDecayTime = mProperties.mDecayTime;
  mParameters.lateReverbHfDecayRatio = mProperties.mDecayHFRatio;
  mParameters.reflectionsGain = mProperties.mReflections;
  mParameters.reflectionDelayTime = mProperties.mReflectionsDelay;
  mParameters.reverbGain = mProperties.mReverb;
  mParameters.lateReverbDelayTime = mProperties.mReverbDelay;
  mParameters.reverbDiffusion = mProperties.mDiffusion;
  mParameters.reverbDensity = mProperties.mDensity;
  mParameters.hfReference = mProperties.mHFReference;
  mParameters.dryGain = 0.f;
}

CAxalCPUEffectI3DL2Reverb::~CAxalCPUEffectI3DL2Reverb() {
  if (mBuffer != nullptr) {
    CMemory::Free(mBuffer);
    mBuffer = nullptr;
  }
}

NAxal::EEffectType CAxalCPUEffectI3DL2Reverb::GetType() const { return NAxal::kET_ReverbI3DL2; }

void CAxalCPUEffectI3DL2Reverb::Init(CAxalSystem& system, uint channels, float wetDry,
                                     const rstl::array< signed char, 6 >& indices) {
  const uint count = channels & ~1u;
  const size_t size =
      nn::audio::GetRequiredBufferSizeForAuxI3dl2Reverb(system.GetRendererParameter().sampleRate, count);
  mBuffer = CMemory::Alloc(size, IAllocator::kHI_Aligned, IAllocator::kSC_Default, 0x40, nullptr, nullptr);
  nn::audio::InitializeAuxI3dl2Reverb(&mReverb, mBuffer, size, system.GetRendererParameter().sampleRate, count);
  nn::audio::SetAuxI3dl2ReverbInputOutput(&mReverb, &indices[0], &indices[0], count);
}

void CAxalCPUEffectI3DL2Reverb::SendProperties() {
  nn::audio::SetAuxI3dl2ReverbParameters(&mReverb, &mParameters);
}

bool CAxalCPUEffectI3DL2Reverb::Update(float t) {
  bool changed = UpdateValue(mParameters.roomGain, mProperties.mRoom, mProperties.mRoomSpline, t);
  changed |= UpdateValue(mParameters.roomHfGain, mProperties.mRoomHF, mProperties.mRoomHFSpline, t);
  changed |= UpdateValue(mParameters.lateReverbDecayTime, mProperties.mDecayTime, mProperties.mDecayTimeSpline, t);
  changed |= UpdateValue(mParameters.lateReverbHfDecayRatio, mProperties.mDecayHFRatio,
                         mProperties.mDecayHFRatioSpline, t);
  changed |= UpdateValue(mParameters.reflectionsGain, mProperties.mReflections, mProperties.mReflectionsSpline, t);
  changed |= UpdateValue(mParameters.reflectionDelayTime, mProperties.mReflectionsDelay,
                         mProperties.mReflectionsDelaySpline, t);
  changed |= UpdateValue(mParameters.reverbGain, mProperties.mReverb, mProperties.mReverbSpline, t);
  changed |= UpdateValue(mParameters.lateReverbDelayTime, mProperties.mReverbDelay, mProperties.mReverbDelaySpline, t);
  changed |= UpdateValue(mParameters.reverbDiffusion, mProperties.mDiffusion, mProperties.mDiffusionSpline, t);
  changed |= UpdateValue(mParameters.reverbDensity, mProperties.mDensity, mProperties.mDensitySpline, t);
  changed |= UpdateValue(mParameters.hfReference, mProperties.mHFReference, mProperties.mHFReferenceSpline, t);
  return changed;
}

void CAxalCPUEffectI3DL2Reverb::Process(int* samples, uint count) {
  if (count != 0 && samples != nullptr && mBuffer != nullptr) {
    nn::audio::ProcessAuxI3dl2Reverb(&mReverb, samples, samples, count);
  }
}

CAxalCPUEffectSoundLevelMeter::CAxalCPUEffectSoundLevelMeter(
    const NAxal::SSoundLevelMeterEffectProperties& properties)
: mProperties(properties), mChannels(0), mLevel(0.f) {}

NAxal::EEffectType CAxalCPUEffectSoundLevelMeter::GetType() const { return NAxal::kET_SoundLevelMeter; }

void CAxalCPUEffectSoundLevelMeter::Init(CAxalSystem& system, uint channels, float wetDry,
                                         const rstl::array< signed char, 6 >& indices) {
  mChannels = channels;
}

void CAxalCPUEffectSoundLevelMeter::Process(int* samples, uint count) {
  const int* end = samples + mChannels * count;
  if (mProperties.mMode == 0) {
    // of all channels together, and averaged with the last time
    ulong power = 0;
    for (const int* first = samples; first != samples + count; ++first) {
      uint sum = 0; // may wrap around
      for (const int* sample = first; sample < end; sample += count) {
        sum += *sample;
      }
      power += long(int(sum)) * int(sum);
    }
    const long mean = power / (ulong(count) << 15);
    mLevel = (mLevel + CMath::SqrtF(float(mean) * (1.f / 32768.f))) * 0.5f;
  } else {
    int peak = 0;
    for (const int* sample = samples; sample != end; ++sample) {
      const int size = *sample < 0 ? -*sample : *sample;
      if (size >= peak) {
        peak = size;
      }
    }
    mLevel = float(peak) * (1.f / 32768.f);
  }
}
