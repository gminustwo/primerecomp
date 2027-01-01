#include "Kyoto/Audio/CBiQuadEffect.hpp"

#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/NAxalBiQuad.hpp"

CBiQuadEffect::CBiQuadEffect(const NAxal::SFilterEffectProperties& properties,
                             const NAxal::SChannelContribution& contribution)
: CAxalAcousticEffect(contribution, nullptr), mEnabled(false), mLane(0) {
  mProperties.mMix = 0.f;
  ResetProperties(properties);
}

void CBiQuadEffect::ResetProperties(const NAxal::SFilterEffectProperties& properties) {
  ResetProperties(properties.mFilter);
}

CBiQuadEffect::CBiQuadEffect(const NAxal::SFilterSettings& filter,
                             const NAxal::SChannelContribution& contribution)
: CAxalAcousticEffect(contribution, nullptr), mEnabled(false), mLane(0) {
  mProperties.mMix = 1.f;
  ResetProperties(filter);
}

void CBiQuadEffect::ResetProperties(const NAxal::SFilterSettings& filter) {
  mProperties.mFilter = filter;
  ComputeBiQuad();
  SendAllProperties();
}

CBiQuadEffect::~CBiQuadEffect() {}

void CBiQuadEffect::ComputeBiQuad() {
  NAxalBiQuad::SBiQuadFilter filter;
  mProperties.mFilter.ComputeFilter(filter, NAxal::GetSampleRate());
  NAxalBiQuad::LoadBiQuad(filter, mParameter);
  mParameter.enable = mEnabled;
}

void CBiQuadEffect::SendAllProperties() {
  if (mInitialized) {
    nn::audio::SetBiquadFilterParameter(&mFilter, mParameter);
  }
}

void CBiQuadEffect::Begin(CAxalSystem& system) {
  CAxalAcousticEffect::Begin(system);
  mEnabled = true;
  nn::audio::SetBiquadFilterEnabled(&mFilter, true);
}

void CBiQuadEffect::End(CAxalSystem& system) {
  mEnabled = false;
  nn::audio::SetBiquadFilterEnabled(&mFilter, false);
  CAxalAcousticEffect::End(system);
}

bool CBiQuadEffect::HasEnded(CAxalSystem& system) {
  if (!CAxalAcousticEffect::HasEnded(system) || !nn::audio::IsBiquadFilterRemovable(&mFilter)) {
    return false;
  }
  nn::audio::RemoveBiquadFilter(system.GetRendererConfig(), &mFilter,
                                mSubMix != nullptr ? mSubMix : system.WetMix(mWetMix));
  mInitialized = false;
  return true;
}

bool CBiQuadEffect::InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels, uint lane) {
  if (nn::audio::AddBiquadFilter(system.GetRendererConfig(), &mFilter, mix).IsFailure()) {
    return false;
  }
  mSubMix = mix;
  mWetMix = 0;
  mLane = lane;
  mInitialized = true;
  rstl::array< signed char, 6 > indices;
  GetLaneIndicies(system, channels, lane, indices);
  nn::audio::SetBiquadFilterInputOutput(&mFilter, &indices[0], &indices[0], channels);
  mEnabled = false;
  SetReturnLevel(system, 0.f);
  return true;
}

bool CBiQuadEffect::Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry,
                         float t) {
  if (!InitOnSubMix(system, system.WetMix(wetMix), channels, 0)) {
    return false;
  }
  mWetMix = wetMix;
  mSubMix = nullptr;
  mReturnLevel = returnLevel;
  return true;
}

bool CBiQuadEffect::Update(CAxalSystem& system, float t) { return false; }

void CBiQuadEffect::SetMuted(bool muted) {
  if (mInitialized) {
    mParameter.enable = !muted;
    nn::audio::SetBiquadFilterParameter(&mFilter, mParameter);
  }
}
