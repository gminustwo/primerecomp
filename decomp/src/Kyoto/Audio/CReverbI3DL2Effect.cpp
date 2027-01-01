#include "Kyoto/Audio/CReverbI3DL2Effect.hpp"

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"

CReverbI3DL2Effect::CReverbI3DL2Effect(const NAxal::SReverbI3DL2Properties& properties,
                                       const NAxal::SChannelContribution& contribution, IAllocator* allocator)
: CAxalAcousticEffect(contribution, allocator), mProperties(properties), mReverb(), mParameters() {
  ResetProperties(properties);
}

void CReverbI3DL2Effect::ResetProperties(const NAxal::SReverbI3DL2Properties& properties) {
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

CReverbI3DL2Effect::~CReverbI3DL2Effect() {}

void CReverbI3DL2Effect::Begin(CAxalSystem& system) {
  CAxalAcousticEffect::Begin(system);
  nn::audio::SetI3dl2ReverbEnabled(&mReverb, true);
}

void CReverbI3DL2Effect::End(CAxalSystem& system) {
  nn::audio::SetI3dl2ReverbEnabled(&mReverb, false);
  CAxalAcousticEffect::End(system);
}

bool CReverbI3DL2Effect::HasEnded(CAxalSystem& system) {
  if (!CAxalAcousticEffect::HasEnded(system) || !nn::audio::IsI3dl2ReverbRemovable(&mReverb)) {
    return false;
  }
  nn::audio::RemoveI3dl2Reverb(system.GetRendererConfig(), &mReverb,
                               mSubMix != nullptr ? mSubMix : system.WetMix(mWetMix));
  FreeEffectBuffer();
  mInitialized = false;
  return true;
}

bool CReverbI3DL2Effect::InitOnSubMix(CAxalSystem& system, nn::audio::SubMixType* mix, uint channels,
                                      uint lane) {
  const uint count = channels & ~1u;
  AllocateEffectBuffer(nn::audio::GetRequiredBufferSizeForI3dl2Reverb(NAxal::GetSampleRate(), count));
  if (mBuffer == nullptr) {
    return false;
  }
  if (nn::audio::AddI3dl2Reverb(system.GetRendererConfig(), &mReverb, mBuffer->Address(), mBuffer->GetSize(),
                                mix, count)
          .IsFailure()) {
    FreeEffectBuffer();
    return false;
  }
  mSubMix = mix;
  mWetMix = 0;
  mInitialized = true;
  mParameters.dryGain = 0.f;
  rstl::array< signed char, 6 > indices;
  GetLaneIndicies(system, channels, lane, indices);
  nn::audio::SetI3dl2ReverbInputOutput(&mReverb, &indices[0], &indices[0], count);
  nn::audio::SetI3dl2ReverbEnabled(&mReverb, false);
  return true;
}

// All that goes into the wet mix is wet.
void CReverbI3DL2Effect::SetWetDryMix(CAxalSystem& system, float mix) { mParameters.dryGain = 0.f; }

bool CReverbI3DL2Effect::Init(CAxalSystem& system, uint wetMix, uint channels, float returnLevel, float wetDry,
                              float t) {
  if (!InitOnSubMix(system, system.WetMix(wetMix), channels, 0)) {
    return false;
  }
  mWetMix = wetMix;
  mSubMix = nullptr;
  Update(system, t);
  mParameters.dryGain = 0.f;
  mReturnLevel = returnLevel;
  SetReturnLevel(system, 0.f);
  return true;
}

bool CReverbI3DL2Effect::Update(CAxalSystem& system, float t) {
  if (!mInitialized) {
    return false;
  }
  bool changed = CheckUpdateValue(&mParameters.roomGain, mProperties.mRoom, mProperties.mRoomSpline, t);
  changed |= CheckUpdateValue(&mParameters.roomHfGain, mProperties.mRoomHF, mProperties.mRoomHFSpline, t);
  changed |= CheckUpdateValue(&mParameters.lateReverbDecayTime, mProperties.mDecayTime,
                              mProperties.mDecayTimeSpline, t);
  changed |= CheckUpdateValue(&mParameters.lateReverbHfDecayRatio, mProperties.mDecayHFRatio,
                              mProperties.mDecayHFRatioSpline, t);
  changed |= CheckUpdateValue(&mParameters.reflectionsGain, mProperties.mReflections,
                              mProperties.mReflectionsSpline, t);
  changed |= CheckUpdateValue(&mParameters.reflectionDelayTime, mProperties.mReflectionsDelay,
                              mProperties.mReflectionsDelaySpline, t);
  changed |= CheckUpdateValue(&mParameters.reverbGain, mProperties.mReverb, mProperties.mReverbSpline, t);
  changed |= CheckUpdateValue(&mParameters.lateReverbDelayTime, mProperties.mReverbDelay,
                              mProperties.mReverbDelaySpline, t);
  changed |= CheckUpdateValue(&mParameters.reverbDiffusion, mProperties.mDiffusion,
                              mProperties.mDiffusionSpline, t);
  changed |= CheckUpdateValue(&mParameters.reverbDensity, mProperties.mDensity, mProperties.mDensitySpline, t);
  changed |= CheckUpdateValue(&mParameters.hfReference, mProperties.mHFReference,
                              mProperties.mHFReferenceSpline, t);
  if (changed) {
    nn::audio::SetI3dl2ReverbParameters(&mReverb, &mParameters);
  }
  return changed;
}

void CReverbI3DL2Effect::SendAllProperties() { nn::audio::SetI3dl2ReverbParameters(&mReverb, &mParameters); }

void CReverbI3DL2Effect::SetMuted(bool muted) {
  if (mInitialized) {
    nn::audio::SetI3dl2ReverbEnabled(&mReverb, !muted);
  }
}
