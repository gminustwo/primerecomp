#include "Kyoto/Audio/CReverbEffect.hpp"

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"

// The late mode that goes with each early mode.
static const NAxal::EReverbLateMode skDefaultLateModes[] = {
    NAxal::kRLM_Room, NAxal::kRLM_Room, NAxal::kRLM_Hall, NAxal::kRLM_Cathedral, NAxal::kRLM_Cathedral,
};

CReverbEffect::CReverbEffect(const NAxal::SReverbProperties& properties,
                             const NAxal::SChannelContribution& contribution, IAllocator* allocator)
: CAxalAcousticEffect(contribution, allocator), mProperties(properties) {
  ResetProperties(properties);
}

void CReverbEffect::ResetProperties(const NAxal::SReverbProperties& properties) {
  mProperties = properties;
  mParameters.earlyMode = mProperties.mEarlyMode;
  NAxal::EReverbLateMode lateMode = mProperties.mLateMode;
  if (lateMode == NAxal::kRLM_Default2 || lateMode == NAxal::kRLM_Default) {
    lateMode = skDefaultLateModes[uint(mProperties.mEarlyMode)];
  }
  mParameters.lateMode = lateMode;
  mParameters.preDelayTime = properties.mPreDelay;
  mParameters.decayTime = properties.mDecayTime;
  mParameters.hfDecayRatio = properties.mHFDecayRatio;
  mParameters.coloration = properties.mColoration;
  mParameters.earlyGain = properties.mEarlyGain;
  mParameters.lateGain = properties.mLateGain;
}

CReverbEffect::~CReverbEffect() {}

void CReverbEffect::Begin(CAxalSystem& system) {
  CAxalAcousticEffect::Begin(system);
  nn::audio::SetReverbEnabled(&mReverb, true);
}

void CReverbEffect::End(CAxalSystem& system) {
  nn::audio::SetReverbEnabled(&mReverb, false);
  CAxalAcousticEffect::End(system);
}

bool CReverbEffect::HasEnded(CAxalSystem& system) {
  if (!CAxalAcousticEffect::HasEnded(system) || !nn::audio::IsReverbRemovable(&mReverb)) {
    return false;
  }
  nn::audio::RemoveReverb(system.GetRendererConfig(), &mReverb,
                          mSubMix != nullptr ? mSubMix : system.WetMix(mWetMix));
  FreeEffectBuffer();
  mInitialized = false;
  return true;
}

bool CReverbEffect::InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels, uint lane) {
  const uint count = channels == 2 ? channels : 4;
  AllocateEffectBuffer(nn::audio::GetRequiredBufferSizeForReverb(NAxal::GetSampleRate(), count));
  if (mBuffer == nullptr) {
    return false;
  }
  if (nn::audio::AddReverb(system.GetRendererConfig(), &mReverb, mBuffer->Address(), mBuffer->GetSize(), mix,
                           count)
          .IsFailure()) {
    FreeEffectBuffer();
    return false;
  }
  mSubMix = mix;
  mWetMix = 0;
  mInitialized = true;
  NAxal::ComputeEqualPowerCrossfadeGains(1.f, mParameters.dryGain, mParameters.reverbGain);
  mParameters.outGain = 1.f;
  rstl::array< signed char, 6 > indices;
  GetLaneIndicies(system, channels, lane, indices);
  nn::audio::SetReverbInputOutput(&mReverb, &indices[0], &indices[0], count);
  nn::audio::SetReverbEnabled(&mReverb, false);
  return true;
}

void CReverbEffect::SetWetDryMix(CAxalSystem& system, float mix) {
  NAxal::ComputeEqualPowerCrossfadeGains(mix, mParameters.dryGain, mParameters.reverbGain);
}

bool CReverbEffect::Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry,
                         float t) {
  if (!InitOnSubMix(system, system.WetMix(wetMix), channels, 0)) {
    return false;
  }
  mWetMix = wetMix;
  mSubMix = nullptr;
  Update(system, t);
  SetWetDryMix(system, wetDry);
  mParameters.outGain = returnLevel;
  SetReturnLevel(system, 0.f);
  return true;
}

bool CReverbEffect::Update(CAxalSystem& system, float t) {
  if (!mInitialized) {
    return false;
  }
  bool changed = CheckUpdateValue(&mParameters.preDelayTime, mProperties.mPreDelay, mProperties.mPreDelaySpline, t);
  changed |= CheckUpdateValue(&mParameters.decayTime, mProperties.mDecayTime, mProperties.mDecayTimeSpline, t);
  changed |= CheckUpdateValue(&mParameters.hfDecayRatio, mProperties.mHFDecayRatio,
                              mProperties.mHFDecayRatioSpline, t);
  changed |= CheckUpdateValue(&mParameters.coloration, mProperties.mColoration, mProperties.mColorationSpline, t);
  changed |= CheckUpdateValue(&mParameters.earlyGain, mProperties.mEarlyGain, mProperties.mEarlyGainSpline, t);
  changed |= CheckUpdateValue(&mParameters.lateGain, mProperties.mLateGain, mProperties.mLateGainSpline, t);
  return changed;
}

void CReverbEffect::SetMuted(bool muted) {
  if (mInitialized) {
    nn::audio::SetReverbEnabled(&mReverb, !muted);
  }
}

void CReverbEffect::SendAllProperties() { nn::audio::SetReverbParameters(&mReverb, &mParameters); }
