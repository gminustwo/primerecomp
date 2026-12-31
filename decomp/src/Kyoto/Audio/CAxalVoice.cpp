#include "Kyoto/Audio/CAxalVoice.hpp"

#include "Kyoto/Audio/CAxalAudioBusCommands.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/NAxalBiQuad.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/algorithm.hpp"

static const int kLeastImportant = 255;
static const float kLowestPitch = 0.0625f;
static const float kHighestPitch = 16.f;
static const float kLowestSend = -96.f;
static const float kHighestSend = 96.f;
static const float kEffectFadeSpeed = 4.f; // a quarter second from nothing to all
static const float kSilence = 1.f / 65535.f;

CAxalVoice::CAxalVoice()
: mId(-1)
, mBusId(0)
, mLabels(nullptr)
, mEnvelope(nullptr)
, mPriority(0)
, mDynamicPriority(0)
, mStartSample(0)
, mSampleRate(0)
, mDuration(0.f)
, mLoopStart(0.f)
, mLoopEnd(0.f)
, mEffectScale(1.f)
, mInUse(false)
, mApplyAll(false)
, mResetTime(false)
, mSpatial(false)
, mPositional(false)
, mHeadRelative(false)
, mLooping(false)
, mStreaming(false)
, mAllowAcoustics(false)
, mIsMusic(false)
, mPaused(false)
, mPausedBySystem(false)
, mCanceled(false)
, mMoved(false)
, mPosition(0.f, 0.f, 0.f)
, mCurrentSample(0)
, mCurrentTime(0.f)
, mRetronomeTime(0.f)
, mVirtualSample(0)
, mVirtualTime(0.f) {}

CAxalVoice::CAxalVoice(rstl::single_ptr< ISampleDataProvider > provider, int id)
: mId(id)
, mBusId(0)
, mLabels(nullptr)
, mEnvelope(nullptr)
, mProvider(rstl::move(provider))
, mPriority(0)
, mDynamicPriority(0)
, mStartSample(0)
, mSampleRate(0)
, mDuration(0.f)
, mLoopStart(0.f)
, mLoopEnd(0.f)
, mEffectScale(1.f)
, mInUse(true)
, mApplyAll(false)
, mResetTime(true)
, mSpatial(false)
, mPositional(false)
, mHeadRelative(false)
, mLooping(false)
, mStreaming(false)
, mAllowAcoustics(false)
, mIsMusic(false)
, mPaused(false)
, mPausedBySystem(false)
, mCanceled(false)
, mMoved(false)
, mPosition(0.f, 0.f, 0.f)
, mCurrentSample(0)
, mCurrentTime(0.f)
, mRetronomeTime(0.f)
, mVirtualSample(0)
, mVirtualTime(0.f) {}

CAxalVoice::~CAxalVoice() {}

void CAxalVoice::SetDynamicPriority(float priority) {
  int place;
  if (priority >= 1.f) {
    place = 0;
  } else if (priority <= 0.f) {
    place = kLeastImportant;
  } else {
    place = rstl::max_val(1, int((1.f - priority) * float(kLeastImportant)));
  }
  if (place == mDynamicPriority) {
    return;
  }
  mDynamicPriority = place;
  if (IsAudible()) {
    for (const uint index : mSystemVoices) {
      NAxalInternal::SSysVoiceInfo& voice = CAxalSystem::VoiceInfoRequired(index);
      if (nn::audio::GetVoicePriority(&voice.mVoice) != place) {
        nn::audio::SetVoicePriority(&voice.mVoice, place);
      }
    }
  }
}

float CAxalVoice::GetDynamicPriority() const {
  if (mDynamicPriority <= 0) {
    return 1.f;
  }
  if (mDynamicPriority >= kLeastImportant) {
    return 0.f;
  }
  return float(kLeastImportant - mDynamicPriority) / float(kLeastImportant);
}

void CAxalVoice::ZeroVolumeImmediately() {
  mOutput.mVolume = 0.f;
  if (IsAudible()) {
    for (const uint index : mSystemVoices) {
      CAxalSystem::VoiceInfoRequired(index).SetVolume(0.f);
    }
  }
}

void CAxalVoice::ApplyAllWetFades(CAxalSystem& system, const TChannelRoutings& routings) {
  if (IsAudible() && mAllowAcoustics) {
    ApplyWetFade(system, routings, 0);
    ApplyWetFade(system, routings, 1);
    ApplyWetFade(system, routings, 2);
    ApplyWetFade(system, routings, 3);
  }
}

void CAxalVoice::ApplyWetFade(CAxalSystem& system, const TChannelRoutings& routings, uint fade) {
  const CAxalAcousticFade& acousticFade = mAcousticFades[fade];
  nn::audio::SubMixType* mix = system.WetMix(acousticFade.mId);
  if (mix != nullptr) {
    const float wet = CMath::FastMax(0.f, acousticFade.mWet);
    for (const SChannelRouting& routing : routings) {
      if (NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(mSystemVoices[routing.mSource])) {
        const float volume = voice->mLowFrequency ? 0.f : wet * routing.mVolume;
        voice->SetWetDestination(system.GetRendererConfig(), fade, mix);
        voice->SetWetChannelVolume(fade, mix, routing.mDestination, volume);
      }
    }
  } else {
    for (const uint index : mSystemVoices) {
      if (NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(index)) {
        voice->SetWetDestination(system.GetRendererConfig(), fade, nullptr);
      }
    }
  }
}

void CAxalVoice::ApplyVoiceEffects(const TVoiceEffects& effects, const NAxal::CVoiceSpatialParameters& spatial,
                                   CAxalVoiceRendering& rendering) {
  if (!mEffectsUsed.any()) {
    return;
  }
  float volume = 1.f;
  float send = 0.f;
  for (uint i = 0; i < effects.size(); ++i) {
    if (!mEffectsUsed.test(i) || !mEffectUsages[i].valid() || !effects[i].valid() ||
        mEffectUsages[i]->mId != effects[i]->GetId()) {
      continue;
    }
    const CAxalVoiceEffect& effect = *effects[i];
    const float usage = mEffectUsages[i]->mCurrent * spatial.ResolveModulation(effect.GetModulation());
    if (usage > 0.f) {
      rendering.AddFilter(effect.GetFadedVoiceFilter(usage, mSampleRate), 0);
      rendering.AddFilter(effect.GetFadedAuxFilter(usage, mSampleRate), 0);
    }
    volume = CMath::FastMin(volume, effect.GetFadedVolumeScale(usage));
    send += effect.GetFadedEffectSend(usage);
  }
  rendering.mVolume *= volume;
  rendering.mEffectSend += CMath::Clamp(kLowestSend, send, kHighestSend);
}

void CAxalVoiceRendering::AddFilter(const NAxal::SFilterSettings& filter, uint priority) {
  if (filter.mType == NAxal::kFT_None) {
    return;
  }
  for (SAxalFilter& other : mFilters) {
    const int result = other.mFilter.CombineFilter(filter);
    if (result == 2) {
      return;
    }
    if (result == 1) {
      other.mPriority = priority;
      return;
    }
  }
  mFilters.push_back(SAxalFilter(filter, priority));
}

void CAxalVoice::ApplySettings(const CAxalVoiceRendering& rendering) {
  ApplyFilters(rendering);
  ApplyPitch(rendering.mPitch);
  ApplyVolume(rendering.mVolume, rendering.mMuted);
}

void CAxalVoice::ApplyFilters(const CAxalVoiceRendering& rendering) {
  const ulong count = rstl::min_val(ulong(long(rendering.mFilters.size())), 2ul);
  for (ulong i = 0; i < count; ++i) {
    const NAxal::SFilterSettings& filter = rendering.mFilters[i].mFilter;
    if (filter == mOutput.mFilters[i]) {
      continue;
    }
    mOutput.mFilters[i] = filter;
    if (!IsAudible()) {
      continue;
    }
    nn::audio::BiquadFilterParameter parameter;
    parameter.enable = false;
    if (filter.CanRealizeAtSampleRate(mSampleRate)) {
      NAxalBiQuad::SBiQuadFilter biQuad;
      if (filter.ComputeFilter(biQuad, mSampleRate)) {
        NAxalBiQuad::LoadBiQuad(biQuad, parameter);
      }
    }
    for (const uint index : mSystemVoices) {
      if (NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(index)) {
        nn::audio::SetVoiceBiquadFilterParameter(&voice->mVoice, int(i), parameter);
      }
    }
  }
}

void CAxalVoice::ApplyPitch(float pitch) {
  pitch = CMath::Clamp(kLowestPitch, pitch, kHighestPitch);
  if (IsAudible() && (mApplyAll || mOutput.mPitch != pitch)) {
    for (const uint index : mSystemVoices) {
      if (NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(index)) {
        nn::audio::SetVoicePitch(&voice->mVoice, pitch);
      }
    }
  }
  mOutput.mPitch = pitch;
}

void CAxalVoice::ApplyVolume(float volume, bool muted) {
  if (IsAudible() && (mApplyAll || mOutput.mVolume != volume || mOutput.mMuted != muted)) {
    const float audible = muted ? 0.f : volume;
    for (const uint index : mSystemVoices) {
      if (NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(index)) {
        voice->SetVolume(audible);
      }
    }
  }
  mOutput.mVolume = volume;
  mOutput.mMuted = muted;
}

void CAxalVoice::SetVoiceEffectUsage(uint index, const CAxalVoiceEffect& effect, float current, float target) {
  if (target > 0.f) {
    mEffectUsages[index] = SEffectUsage(effect.GetId(), current, target);
    mEffectsUsed.set(index);
  } else {
    ClearVoiceEffectUsage(index);
  }
}

void CAxalVoice::ClearVoiceEffectUsage(uint index) {
  if (mEffectUsages[index].valid() || mEffectsUsed.test(index)) {
    mEffectUsages[index].clear();
    mEffectsUsed.reset(index);
  }
}

void CAxalVoice::BindVoiceEffectUsage(const TVoiceEffects& effects, const CAxalAudioBusCommands& commands,
                                      const CVector3f& listener) {
  const CVector3f* position = mPositional ? &mPosition : mSpatial ? &listener : nullptr;
  for (uint i = 0; i < effects.size(); ++i) {
    if (effects[i].valid()) {
      const CAxalVoiceEffect& effect = *effects[i];
      const float usage = effect.ModulateUsageByBounds(commands.GetVoiceEffectUsage(effect.GetId(), mBusId),
                                                       position, listener);
      SetVoiceEffectUsage(i, effect, usage, usage);
    } else {
      ClearVoiceEffectUsage(i);
    }
  }
}

void CAxalVoice::UpdateVoiceEffectUsage(float dt, rstl::bitset< 20 > changed, const TVoiceEffects& effects,
                                        const CAxalAudioBusCommands& commands, const CVector3f& listener) {
  if (mMoved) {
    mMoved = false;
    changed.set_all();
  } else {
    changed |= mEffectsUsed;
  }
  const float step = dt * kEffectFadeSpeed;
  const CVector3f* position = mPositional ? &mPosition : mSpatial ? &listener : nullptr;
  for (uint i = 0; i < effects.size(); ++i) {
    if (!changed.test(i)) {
      continue;
    }
    rstl::optional_object< SEffectUsage >& usage = mEffectUsages[i];
    if (effects[i].valid()) {
      const CAxalVoiceEffect& effect = *effects[i];
      const float target = effect.ModulateUsageByBounds(commands.GetVoiceEffectUsage(effect.GetId(), mBusId),
                                                        position, listener);
      if (usage.valid() && usage->mId == effect.GetId()) {
        usage->mTarget = target;
      } else {
        usage = SEffectUsage(effect.GetId(), 0.f, target);
      }
    } else {
      ClearVoiceEffectUsage(i);
    }
    if (usage.valid()) {
      float current = usage->mCurrent;
      const float target = usage->mTarget;
      if (current < target) {
        current = rstl::min_val(target, step + current);
      } else if (current > target) {
        current = rstl::max_val(target, current - step);
      }
      usage->mCurrent = current;
      if (!(target > 0.f || current > 0.f)) {
        usage.clear();
      }
    }
    mEffectsUsed.set(i, usage.valid());
  }
}

void CAxalVoice::UpdateMixSettings(CAxalSystem& system, float obstruction, const TChannelRoutings& routings) {
  if (!IsAudible()) {
    return;
  }
  float direct;
  float obstructed;
  NAxal::ComputeEqualPowerCrossfadeGains(obstruction, direct, obstructed);
  float dry = 1.f;
  for (uint i = 0; i < mAcousticFades.size(); ++i) {
    if (mAcousticFades[i].mId != 0) {
      dry *= mAcousticFades[i].mDry;
    }
  }
  for (const SChannelRouting& routing : routings) {
    if (NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(mSystemVoices[routing.mSource])) {
      const float volume = dry * routing.mVolume;
      if (mSpatial) {
        voice->SetDryMixerVolume(system.GetObstructionMix(), routing.mDestination, volume * direct, volume * obstructed);
      } else {
        voice->SetMixerVolume(system.GetMasterMix(), routing.mDestination, volume * direct);
      }
    }
  }
}

void CAxalVoice::UpdateSampleProvider(float dt) {
  ISampleDataProvider* provider = mProvider.get();
  if (provider == nullptr) {
    return;
  }
  provider->Update();
  if (!IsAudible() || !provider->HasMoreData()) {
    return;
  }
  bool full = false;
  for (const uint index : mSystemVoices) {
    if (NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(index)) {
      full |= voice->BufferQueueFull();
    }
  }
  if (full) {
    return;
  }
  NAxal::SPlayCommand commands[6];
  const uint count = provider->GetCommands(commands);
  for (uint i = 0; i < count; ++i) {
    if (NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(mSystemVoices[i])) {
      voice->Append(commands[i]);
    }
  }
}

void CAxalVoice::UpdatePlaybackTime(float dt) {
  if (mResetTime) {
    mResetTime = false;
    mCurrentSample = 0;
    return;
  }
  if (IsPaused()) {
    return;
  }
  if (IsAudible()) {
    const NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(mSystemVoices[0]);
    const ISampleDataProvider* provider = mProvider.get();
    const long played = nn::audio::GetVoicePlayedSampleCount(&voice->mVoice);
    if (played == 0 && mCurrentSample > 0) {
      mCurrentSample = provider->GetSampleCount();
    } else {
      mCurrentSample = provider->GetWrappedSample(played);
    }
    mCurrentTime = CalculateTime(mCurrentSample);
  } else {
    mVirtualTime += dt;
    mCurrentTime += dt;
    mCurrentSample = CalculateLoopedSample(long(mCurrentTime * float(mSampleRate)));
  }
}

float CAxalVoice::CalculateTime(int sample) const { return float(sample) * FastReciprocalF(float(mSampleRate)); }

uint CAxalVoice::CalculateLoopedSample(long sample) const {
  if (mProvider.get() != nullptr) {
    return mProvider->GetWrappedSample(sample);
  }
  return uint(sample);
}

long CAxalVoice::CalculateSample(float time) const { return long(float(mSampleRate) * time); }

const CObjectId& CAxalVoice::GetSampleAreaId() const {
  if (mProvider.get() != nullptr) {
    return mProvider->GetRequesterId();
  }
  return CObjectId::Invalid();
}

void CAxalVoice::StopLooping() {
  if (mProvider.get() != nullptr) {
    mProvider->StopLooping();
  }
}

void CAxalVoice::CancelVoice() {
  if (!mCanceled) {
    for (const uint index : mSystemVoices) {
      CAxalSystem::StopSysVoiceByIndex(index);
    }
    CancelVoiceInternal();
  }
}

void CAxalVoice::CancelVoiceInternal() {
  if (mProvider.get() != nullptr) {
    mProvider->StopSound();
  }
  mDecoderParameters.clear();
  mCanceled = true;
}

void CAxalVoice::CancelVirtualVoice(const rstl::reserved_vector< NAxalInternal::SSysVoiceInfo*, 6 >& voices) {
  CancelVoiceInternal();
}

bool CAxalVoice::MakeReal(CAxalSystem& system, EPauseState pause) {
  const int count = mDecoderParameters.size();
  const NAxalInternal::EVoiceState state =
      IsPaused() || pause == kPS_Paused ? NAxalInternal::kVS_StartingPaused : NAxalInternal::kVS_Starting;
  rstl::reserved_vector< NAxalInternal::SSysVoiceInfo*, 6 > voices;
  if (!system.AcquireSysVoices(*this, voices, count)) {
    mSystemVoices.clear();
    CancelVoiceInternal();
    return false;
  }

  const NAxal::SChannelInfo& channels = mProvider->GetChannelInfo();
  for (int i = 0; i < count; ++i) {
    NAxalInternal::SSysVoiceInfo& voice = *voices[i];
    voice.mLowFrequency = NAxalInternal::GetChannelFlagForChannel(channels.mMask, i) == 8;
    if (!mSpatial) {
      mAllowAcoustics = false;
    }
    if (mAllowAcoustics) {
      voice.UseSplitter(system.GetRendererConfig(), system.GetRendererParameter().sampleRate);
    }
    voice.SetDryDestination(system.GetRendererConfig(), mSpatial ? system.GetObstructionMix() : system.GetMasterMix());
    voice.SetVolume(0.f);
  }
  mProvider->SetPlayTime(mCurrentTime);
  bool full = false;
  while (!full && mProvider->HasMoreData()) {
    NAxal::SPlayCommand commands[6];
    mProvider->GetCommands(commands);
    for (int i = 0; i < count; ++i) {
      voices[i]->Append(commands[i]);
      full |= voices[i]->BufferQueueFull();
    }
  }
  for (NAxalInternal::SSysVoiceInfo* voice : voices) {
    voice->SetState(state);
  }
  mOutput = SOutput();
  mApplyAll = true;
  return true;
}

void CAxalVoice::SetAllowAcoustics(bool allow) { mAllowAcoustics = allow; }

void CAxalVoice::MakeVirtual() {
  if (!mInUse || !IsAudible()) {
    return;
  }
  if (const NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(mSystemVoices[0])) {
    mVirtualSample = CalculateLoopedSample(nn::audio::GetVoicePlayedSampleCount(&voice->mVoice));
  }
  mVirtualTime = 0.f;
  for (const uint index : mSystemVoices) {
    CAxalSystem::StopSysVoiceByIndex(index);
  }
  mSystemVoices.clear();
}

float CAxalVoice::CalculatePriorityFraction() const {
  const float volume = CMath::Clamp(0.f, mOutput.mVolume, 1.f);
  return CMath::Clamp(0.f, volume * float(mPriority) * 0.01f, 1.f);
}

void CAxalVoice::SetAcousticFades(const rstl::reserved_vector< CAxalAcousticFade, 4 >& fades, float dt) {
  const int count = rstl::min_val(fades.size(), int(mAcousticFades.size()));
  int i = 0;
  for (; i < count; ++i) {
    const uint id = fades[i].mId;
    const float wet = NAxal::ConvertDbToScale(fades[i].mWet);
    const float dry = NAxal::ConvertDbToScale(fades[i].mDry);
    CAxalAcousticFade& fade = mAcousticFades[i];
    if (fade.mId != id || !(__builtin_fabsf(wet - fade.mWet) < 0.00001f) ||
        !(__builtin_fabsf(dry - fade.mDry) < 0.00001f)) {
      fade = CAxalAcousticFade(id, wet, dry);
    }
  }
  for (; uint(i) < mAcousticFades.size(); ++i) {
    if (mAcousticFades[i].mId != 0) {
      mAcousticFades[i] = CAxalAcousticFade();
    }
  }
}

void CAxalVoice::SetPaused(bool paused, bool pausedBySystem) {
  mPaused = paused;
  mPausedBySystem = pausedBySystem;
  if (IsAudible()) {
    for (const uint index : mSystemVoices) {
      if (NAxalInternal::SSysVoiceInfo* voice = CAxalSystem::VoiceInfo(index)) {
        voice->mPaused = paused || pausedBySystem;
      }
    }
  }
}

void CAxalVoice::SetPositionInSeconds(float time) {
  mCurrentTime = time;
  if (!IsAudible()) {
    mVirtualTime = time;
  }
}

void CAxalVoice::SetTransform(const CTransform4f& xf) {
  mPosition = xf.GetTranslation();
  mMoved = true;
}

const NAxal::SChannelInfo& CAxalVoice::GetChannelInfo() const { return mProvider->GetChannelInfo(); }

float CAxalVoice::GetPlaybackSoundLevel() const {
  if (mEnvelope == nullptr || !IsAudible()) {
    return kSilence;
  }
  return mOutput.mVolume * mEnvelope->GetSampleValue(mCurrentSample);
}

float CAxalVoice::GetSoundLevelAtTime(float time) const {
  if (mEnvelope == nullptr || mSystemVoices.empty() || !(time >= 0.f) || mCanceled) {
    return kSilence;
  }
  return mOutput.mVolume * mEnvelope->GetSampleValue(CalculateLoopedSample(CalculateSample(time)));
}
