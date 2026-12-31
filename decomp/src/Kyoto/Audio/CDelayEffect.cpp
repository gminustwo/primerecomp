#include "Kyoto/Audio/CDelayEffect.hpp"

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"

static const long kMaxDelay = 2; // seconds

CDelayEffect::CDelayEffect(const NAxal::SDelayProperties& properties,
                           const NAxal::SChannelContribution& contribution, IAllocator* allocator)
: CAxalAcousticEffect(contribution, allocator), mProperties(properties), mDelay(), mParameters() {
  ResetProperties(properties);
}

void CDelayEffect::ResetProperties(const NAxal::SDelayProperties& properties) {
  mProperties = properties;
  mParameters.delayTime = ToTimespan(mProperties.mTime);
  mParameters.inGain = NAxal::ConvertDbToSaturatedScale(properties.mInGain);
  mParameters.feedbackGain = mProperties.mFeedback;
  mParameters.outGain = NAxal::ConvertDbToSaturatedScale(properties.mWetGain);
  mParameters.channelSpread = mProperties.mSpread;
  mParameters.lowPassAmount = 1.f - mProperties.mLowPass;
}

CDelayEffect::~CDelayEffect() {}

void CDelayEffect::Begin(CAxalSystem& system) {
  CAxalAcousticEffect::Begin(system);
  nn::audio::SetDelayEnabled(&mDelay, true);
}

void CDelayEffect::End(CAxalSystem& system) {
  nn::audio::SetDelayEnabled(&mDelay, false);
  CAxalAcousticEffect::End(system);
}

bool CDelayEffect::HasEnded(CAxalSystem& system) {
  if (!CAxalAcousticEffect::HasEnded(system) || !nn::audio::IsDelayRemovable(&mDelay)) {
    return false;
  }
  nn::audio::RemoveDelay(system.GetRendererConfig(), &mDelay,
                         mSubMix != nullptr ? mSubMix : system.WetMix(mWetMix));
  FreeEffectBuffer();
  mInitialized = false;
  return true;
}

void CDelayEffect::SendAllProperties() { nn::audio::SetDelayParameters(&mDelay, &mParameters); }

bool CDelayEffect::InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels, uint lane) {
  const uint count = channels > 3 ? 4 : channels;
  AllocateEffectBuffer(nn::audio::GetRequiredBufferSizeForDelay(nn::TimeSpan::FromSeconds(kMaxDelay),
                                                                NAxal::GetSampleRate(), count));
  if (mBuffer == nullptr) {
    return false;
  }
  if (nn::audio::AddDelay(system.GetRendererConfig(), &mDelay, mBuffer->Address(), mBuffer->GetSize(), mix,
                          nn::TimeSpan::FromSeconds(kMaxDelay), count)
          .IsFailure()) {
    FreeEffectBuffer();
    return false;
  }
  mSubMix = mix;
  mWetMix = 0;
  mInitialized = true;
  rstl::array< signed char, 6 > indices;
  GetLaneIndicies(system, channels, lane, indices);
  nn::audio::SetDelayInputOutput(&mDelay, &indices[0], &indices[0], count);
  nn::audio::SetDelayEnabled(&mDelay, false);
  return true;
}

void CDelayEffect::SetWetDryMix(CAxalSystem& system, float mix) {}

bool CDelayEffect::Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry,
                        float t) {
  if (!InitOnSubMix(system, system.WetMix(wetMix), channels, 0)) {
    return false;
  }
  mWetMix = wetMix;
  mSubMix = nullptr;
  Update(system, t);
  mReturnLevel = returnLevel;
  SetReturnLevel(system, 0.f);
  return true;
}

bool CDelayEffect::Update(CAxalSystem& system, float t) {
  if (!mInitialized) {
    return false;
  }
  bool changed = false;
  float value;
  if (CheckUpdateValue(&value, mProperties.mTime, mProperties.mTimeSpline, t)) {
    mParameters.delayTime = ToTimespan(value);
    changed = true;
  }
  changed |= CheckUpdateValue(&mParameters.feedbackGain, mProperties.mFeedback, mProperties.mFeedbackSpline, t);
  if (CheckUpdateValue(&value, mProperties.mLowPass, mProperties.mLowPassSpline, t)) {
    mParameters.lowPassAmount = 1.f - value;
    changed = true;
  }
  changed |= CheckUpdateValue(&mParameters.channelSpread, mProperties.mSpread, mProperties.mSpreadSpline, t);
  return changed;
}

void CDelayEffect::SetMuted(bool muted) {
  if (mInitialized) {
    nn::audio::SetDelayEnabled(&mDelay, !muted);
  }
}
