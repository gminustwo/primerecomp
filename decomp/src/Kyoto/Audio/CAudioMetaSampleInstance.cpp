#include "Kyoto/Audio/CAudioMetaSampleInstance.hpp"

#include "Kyoto/Audio/CAudioBusHierarchyInstance.hpp"
#include "Kyoto/Audio/CAudioBusInstance.hpp"
#include "Kyoto/Audio/CAudioMetaSample.hpp"
#include "Kyoto/Audio/CAudioSoundEffectInstance.hpp"
#include "Kyoto/Audio/CAxalChannelMixer.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/CAxalWorldChannelRouter.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "libm.h"

// The lower one of two that count: those below 0 don't.
static inline float CombineCenterUsage(float a, float b) {
  if (a < 0.f) {
    return b;
  }
  if (b < 0.f) {
    return a;
  }
  return CMath::FastMin(a, b);
}

CAudioMetaSampleInstance::CAudioMetaSampleInstance(const CAxalHandle& handle, const CAudioMetaSample& metaSample,
                                                   const CAudioSoundEffectInstance* soundEffect, float duration,
                                                   uint startSample, uchar busId)
: mHandle(handle)
, mMetaSample(&metaSample)
, mSoundEffect(soundEffect)
, mBusId(busId)
, mDuration(duration)
, mRemainingSamples(handle.GetSampleCount())
, mFrequency(handle.GetDefaultFrequency())
, mFadeInTime(metaSample.mFadeInTime)
, mFadeOutTime(metaSample.mFadeOutTime)
, mFadeIn(metaSample.mFadeIn)
, mFadeOut(metaSample.mFadeOut)
, mVolume(1.f)
, mCenterChannelUsage(-1.f)
, mSendLevel(0.f)
, mPitch(0)
, mDelayTime(0.f)
, mStartTime(0.f)
, mLifeTime(0.f)
, mFadeInPosition(0.f)
, mFadeOutPosition(0.f)
, mDistanceVolume(-1.f)
, mDelayed(true)
, mPaused(false)
, mFadingIn(false)
, mFadingOut(false)
, mPlaying(true)
, mSmoothing(false)
, mLooping(handle.IsLooping()) {
  CRandom16& random = CAudioManager::AudioRandom();
  mMetaSample->IncInstance();
  CAxalVoice* voice = mHandle.AxalVoice();
  voice->mBusId = busId;
  mPitch = metaSample.CalculateRandomPitch(random);
  if (const CAudioBusInstance* bus = CAudioManager::GetAudioBusById(busId)) {
    mPitch += bus->CalculateRandomPitch(random);
  }
  mDelayTime = metaSample.CalculateRandomDelayTime(random);
  if (startSample == 0) {
    mStartTime = float(metaSample.CalculateRandomStartTime(random)) * 0.001f;
  } else {
    mStartTime = float(startSample) / float(mFrequency);
  }
  voice->SetPositionInSeconds(mStartTime);
  mVolume = metaSample.CalculateRandomVolumeScale(random);
  mSendLevel = 0.f;
  mCenterChannelUsage = mMetaSample->mCenterChannelUsage;
  Set3DMinMaxDistance(mMetaSample->mMinDistance, mMetaSample->mMaxDistance);
}

void CAudioMetaSampleInstance::Set3DMinMaxDistance(float min, float max) {
  mDistanceFallOff = NAxal::CalculateFallOffVector(min, max, mMetaSample->mDistanceCurve);
}

CAudioMetaSampleInstance::~CAudioMetaSampleInstance() {
  if (mHandle.GetId() != -1) {
    mMetaSample->DecInstance();
  }
}

float CAudioMetaSampleInstance::PitchToScale(float bend) const {
  return NAxal::ConvertCentsToFrequencyMultiplier(float(mMetaSample->mPitchBendRange) * bend + float(mPitch));
}

uint CAudioMetaSampleInstance::PitchToFrequency(float bend) const {
  return int(PitchToScale(bend) * float(int(mHandle.GetDefaultFrequency())));
}

float CAudioMetaSampleInstance::GetFinalVolume(float time, float volume, float attenuation) const {
  return mMetaSample->GetVolume_Scale(time) * mVolume * mSoundEffect->GetVolume() * volume * attenuation;
}

float CAudioMetaSampleInstance::GetFinalPitchScale(float time) const {
  return PitchToScale(mMetaSample->mPitchOverTime.EvaluateAt(time, nullptr) + mSoundEffect->mPitchBend) *
         mSoundEffect->mPitchShift;
}

float CAudioMetaSampleInstance::GetFinalSendLevel(float) const { return mSendLevel + mMetaSample->mSendLevel; }

void CAudioMetaSampleInstance::Update(CAxalSystem& system, CAudioBusHierarchyInstance* buses, float dt) {
  if (mPaused) {
    return;
  }
  if (mDuration != 0.f && !mFadingOut && mLifeTime >= mDuration) {
    Stop();
  }

  const float time = mLifeTime;
  int frequency = mFrequency;
  float fadeOut = 1.f;
  float fadeIn = 1.f;
  if (mFadingOut) {
    fadeOut = NAxal::EvaluateFallOffVectorTime(mFadeOut, mFadeOutPosition);
    if (mFadeOutPosition > mFadeOutTime) {
      mFadingOut = false;
      ForceStop();
    } else {
      mFadeOutPosition += dt;
    }
  } else if (mFadingIn) {
    fadeIn = NAxal::EvaluateFallOffVectorTime(mFadeIn, mFadeInPosition);
    if (mFadeInPosition >= mFadeInTime) {
      mFadingIn = false;
    } else {
      mFadeInPosition += dt;
    }
  }

  CAxalVoice* voice = mHandle.AxalVoice();
  if (voice != nullptr) {
    mSmoothing = false;
    if (CAudioManager::HasListenerPosition()) {
      CalculateSpatialValues(CAudioManager::GetListenerTransform());
    }

    CAxalVoiceRendering rendering(1.f, 0.f, 1.f, mSoundEffect->mAreaMuted || mSoundEffect->mMuted);
    float surroundSend = mSoundEffect->mSurroundSend;
    float center = CombineCenterUsage(mSoundEffect->mCenterChannelUsage, system.GetCenterChannelUsage());
    center = CombineCenterUsage(center, mCenterChannelUsage);

    rendering.mVolume = GetFinalVolume(time, fadeIn, fadeOut);
    rendering.mVolume *= CAudioManager::GetVolumeCategoryVolume(mSoundEffect->mVolumeCategory);
    rendering.mVolume *= GetDistanceAttenuation(dt);
    rendering.mPitch = GetFinalPitchScale(time);
    rendering.mEffectSend = GetFinalSendLevel(time);
    rendering.mFilters.emplace_back();
    rendering.mFilters.emplace_back();
    if (mMetaSample->mDoppler && mSoundEffect->mPositional) {
      rendering.mPitch *= CAudioManager::GetVoiceDopplerPitchRatio(mSoundEffect->mTransform, mSoundEffect->mVelocity,
                                                                   mMetaSample->mDopplerFactor);
    }

    CAudioBusInstance* bus = nullptr;
    if (buses != nullptr && mBusId != 0) {
      buses->CacheCommandsForBus(mBusId);
      bus = buses->GetBus(mBusId);
    }

    float occlusion = 0.f;
    float obstruction = 0.f;
    if (mSoundEffect->IsOccludable()) {
      occlusion = mSoundEffect->GetOcclusionScale() * mSpatial.GetOcclusion();
    }
    if (mSoundEffect->IsObstructable()) {
      obstruction = mSoundEffect->GetObstructionScale() * mSpatial.GetObstruction();
    }
    if (occlusion > 0.f) {
      rendering.AddFilter(system.GetOcclusionFilter().ComputeFade(occlusion, voice->mSampleRate), 1);
      rendering.mVolume *= occlusion * (system.GetOcclusionVolume() - 1.f) + 1.f;
    }
    if (mVoiceFilter.mType != NAxal::kFT_None) {
      rendering.AddFilter(mVoiceFilter, 0);
    } else {
      rendering.AddFilter(mMetaSample->GetVoiceFilter(time), 0);
    }
    rendering.AddFilter(mMetaSample->GetAuxFilter(time), 0);

    if (bus != nullptr) {
      CAudioBusInstance::TFilters filters;
      bus->MergeFinalFilters(filters);
      for (const NAxal::SFilterSettings& filter : filters) {
        rendering.AddFilter(filter, 0);
      }
      rendering.mPitch *= bus->GetCommandedPitchRatio();
      rendering.mVolume *= bus->GetFinalVolume_Scale();
      rendering.mEffectSend += bus->GetFinalSend_dB();
      surroundSend = CMath::FastMax(surroundSend, bus->GetFinalSourroundSend_Scale());
      center = CombineCenterUsage(center, bus->GetData().x18_);
    }

    voice->ApplyVoiceEffects(system.GetVoiceEffects(), mSpatial, rendering);
    if (buses != nullptr) {
      const float effectSend = rendering.mEffectSend + buses->Overrides().GetOverriddenEffectSend_dB(mBusId);
      const float dryLevel = buses->Overrides().GetOverriddenDryLevel_dB(mBusId);
      rstl::optional_object< CVector3f > position;
      if (mSoundEffect->mPositional) {
        position = mSoundEffect->mTransform.GetTranslation();
      }
      system.UpdateAcousticUsage(*voice, mBusId, dt, position, CAudioManager::GetListenerTransform(), effectSend,
                                 dryLevel, buses->Commands());
    }

    const bool listenerChanged = CAudioManager::IsListenerChanged();
    if (mSoundEffect->mMoved || listenerChanged || system.IsRoutingChanged()) {
      float pan = 0.f;
      float surroundPan = 0.f;
      if (!mSoundEffect->mWorldRelative || !mSoundEffect->mOriented) {
        pan = mSoundEffect->ComputePan(mMetaSample->mPanOverTime, time);
        surroundPan = mSoundEffect->ComputeSurroundPan(mMetaSample->mSurroundPanOverTime, time);
      }
      SetChannelRouting(CAudioManager::GetFlattenedListenerTransform(), center, pan, surroundPan, surroundSend);
    }
    voice->UpdateMixSettings(system, obstruction, mRoutings);
    voice->ApplyAllWetFades(system, mRoutings);
    voice->ApplySettings(rendering);
    voice->UpdateSampleProvider(dt);
    mFrequency = int(rendering.mPitch * float(voice->mSampleRate));
    if (mFrequency <= frequency) {
      frequency = mFrequency;
    }
    voice->mApplyAll = false;
  }

  if (mDelayed) {
    mDelayTime -= dt;
    if (voice != nullptr && mDelayTime <= 0.f) {
      mDelayed = false;
      if (!mFadingOut && mFadeInTime > 0.f) {
        mFadingIn = true;
        voice->ZeroVolumeImmediately();
        mFadeInPosition = 0.f;
      } else {
        mFadingIn = false;
      }
      voice->SetPaused(false, voice->mPausedBySystem);
    }
  }
  if (dt > 0.f && !mDelayed) {
    mLifeTime += dt;
    if (!mLooping) {
      if (mRemainingSamples <= 0) {
        mPlaying = false;
      }
      mRemainingSamples -= int(float(frequency) * dt);
    }
  }
}

void CAudioMetaSampleInstance::Stop() {
  if (!mDelayed && !mPaused && !(__builtin_fabsf(0.f - mFadeOutTime) < 0.00001f)) {
    mFadingOut = true;
    mFadingIn = false;
    mFadeOutPosition = 0.f;
  } else {
    ForceStop();
  }
}

void CAudioMetaSampleInstance::ForceStop() {
  if (mDelayed) {
    mHandle.SetPaused(false);
    mDelayed = false;
  }
  if (mHandle.GetId() != -1) {
    mHandle.Stop();
    mHandle = CAxalHandle();
    mMetaSample->DecInstance();
  }
  mRemainingSamples = 0;
  mPlaying = false;
}

void CAudioMetaSampleInstance::CalculateSpatialValues(const CTransform4f& listener) {
  if (!mSoundEffect->mPositional) {
    return;
  }
  if (mSoundEffect->mWorldRelative) {
    mSpatial.Calculate(listener, mSoundEffect->mTransform, mMetaSample->mSpatialScale, mSoundEffect->mOriented);
  } else {
    mSpatial.CalculateNonSpatial(listener, mSoundEffect->mTransform, mMetaSample->mSpatialScale);
  }
}

float CAudioMetaSampleInstance::GetDistanceAttenuation(float dt) {
  if (!mSoundEffect->mAttenuated) {
    return 1.f;
  }
  float volume = NAxal::EvaluateFallOffVectorTime(mDistanceFallOff, mSpatial.GetDistance());
  if (!(mDistanceVolume < 0.f) && __builtin_fabsf(volume - mDistanceVolume) > 0.25f) {
    const float change = volume - mDistanceVolume;
    volume = mDistanceVolume + change * (1.f - powf(1.f - 0.99f, dt * 4.f));
    mSmoothing = true;
  }
  mDistanceVolume = volume;
  return volume;
}

void CAudioMetaSampleInstance::SetChannelRouting(const CTransform4f& listener, float center, float pan,
                                                 float surroundPan, float surroundSend) {
  CAxalVoice* voice = mHandle.AxalVoice();
  if (voice == nullptr) {
    return;
  }
  const NAxal::SChannelInfo& info = voice->GetChannelInfo();
  if (mSoundEffect->mWorldRelative) {
    const CAxalWorldChannelRouter router;
    if (mSoundEffect->mPositional) {
      router.RouteSpatial(info, listener, mSoundEffect->mTransform, CAudioManager::Get3DPanBlend(), center, mRoutings);
    } else if (mSoundEffect->mOriented) {
      router.RouteOrientedAmbient(info, mSoundEffect->mTransform, mRoutings);
    } else {
      router.RouteHeadRelative(info, listener, pan, surroundPan, center, mRoutings);
    }
    return;
  }
  const CAxalChannelMixer& mixer = mHandle.GetSystem()->GetChannelMixer();
  if (info.mCount > 1 || (info.mMask & NAxal::SChannelInfo::kC_LowFrequency) != 0) {
    mixer.RouteAbsoluteByChannelMask(info, pan, surroundPan, surroundSend, mRoutings);
  } else {
    mixer.RouteAbsolute(pan, surroundPan, surroundSend, center, mRoutings);
  }
}

bool CAudioMetaSampleInstance::IsPlaying() const { return mPlaying && mHandle.GetAxalVoice() != nullptr; }

bool CAudioMetaSampleInstance::IsVirtual() const { return mHandle.IsVirtual(); }

void CAudioMetaSampleInstance::SetTransformVelocity(const CTransform4f& xf, const CVector3f&) {
  mHandle.SetTransform(xf);
}

void CAudioMetaSampleInstance::SetFadeOutTime(float time, float curve) {
  if (mFadingOut) {
    const float volume = NAxal::EvaluateFallOffVectorTime(mFadeOut, mFadeOutPosition);
    mFadeOut = NAxal::CalculatePartialFadeOutVector(mFadeOutPosition, volume, time, curve);
    mFadeOutTime = mFadeOutPosition + time;
  } else {
    mFadeOut = NAxal::CalculateFadeOutVector(time, curve);
    mFadeOutTime = time;
  }
}

void CAudioMetaSampleInstance::SetFadeInTime(float time, float curve) {
  if (mFadingIn) {
    const float volume = NAxal::EvaluateFallOffVectorTime(mFadeIn, mFadeInPosition);
    mFadeIn = NAxal::CalculatePartialFadeInVector(mFadeInPosition, volume, time, curve);
    mFadeInTime += time; // not from the position on, as fading out does
  } else {
    mFadeIn = NAxal::CalculateFadeInVector(time, curve);
    mFadeInTime = time;
  }
}

void CAudioMetaSampleInstance::SetPositionInSeconds(float time) { mHandle.SetPositionInSeconds(time); }

void CAudioMetaSampleInstance::SetPaused(bool paused) {
  mPaused = paused;
  if (!mDelayed) {
    mHandle.SetPaused(paused);
  }
}

void CAudioMetaSampleInstance::Set3DMinMaxDistance(float min, float max, float curve) {
  mDistanceFallOff = NAxal::CalculateFallOffVector(min, max, curve);
}

float CAudioMetaSampleInstance::GetDefault3DDistanceCurve() const { return mMetaSample->mDistanceCurve; }

float CAudioMetaSampleInstance::GetDefault3DMinDistance() const { return mMetaSample->mMinDistance; }

float CAudioMetaSampleInstance::GetDefault3DMaxDistance() const { return mMetaSample->mMaxDistance; }

float CAudioMetaSampleInstance::GetAudibility() const { return mHandle.GetAudibility(); }

float CAudioMetaSampleInstance::GetLifeTime() const { return mLifeTime; }

int CAudioMetaSampleInstance::GetSamplePriority() const { return mMetaSample->mPriority; }

float CAudioMetaSampleInstance::GetDynamicPriority() const { return mHandle.GetDynamicPriority(); }

const CAudioMetaSample* CAudioMetaSampleInstance::GetMetaSample() const { return mMetaSample; }

bool CAudioMetaSampleInstance::IsFadingIn() const { return mFadingIn; }

bool CAudioMetaSampleInstance::IsFadingOut() const { return mFadingOut; }

bool CAudioMetaSampleInstance::IsStreaming() const { return mHandle.IsStreaming(); }

void CAudioMetaSampleInstance::AllowAcoustics(bool allow) { mHandle.AllowAcoustics(allow); }

void CAudioMetaSampleInstance::SetVoiceFilter(const NAxal::SFilterSettings& filter) { mVoiceFilter = filter; }

void CAudioMetaSampleInstance::ClearVoiceFilter() { mVoiceFilter = NAxal::SFilterSettings::NoFilter(); }

void CAudioMetaSampleInstance::SetVolumeCategory(NAudioManager::EVolumeCategory category) {
  mHandle.SetIsMusic(category == NAudioManager::kVC_Unknown1 || category == NAudioManager::kVC_Unknown4);
}

rstl::single_ptr< ISlot > CAudioMetaSampleInstance::ConnectToRetronome(FRetronomeCallback callback, float offset,
                                                                       ulong events) {
  return mHandle.ConnectToRetronome(callback, offset, events);
}

float CAudioMetaSampleInstance::GetRetronomeTime() const { return mHandle.GetCurrentPlaybackTime(); }

float CAudioMetaSampleInstance::GetRemainingTime() const {
  return mHandle.GetDuration() - mHandle.GetCurrentPlaybackTime();
}

const CObjectId& CAudioMetaSampleInstance::GetSampleAreaId() const {
  return mMetaSample != nullptr ? mMetaSample->mRequesterId : CObjectId::Invalid();
}

float CAudioMetaSampleInstance::GetPlaybackSoundLevel() const {
  const CAxalVoice* voice = mHandle.GetAxalVoice();
  return voice != nullptr ? voice->GetPlaybackSoundLevel() : 0.f;
}

void CAudioMetaSampleInstance::MakeRetronomeMusicForChannel(int channel) {
  mHandle.MakeRetronomeMusicForChannel(channel);
}

void CAudioMetaSampleInstance::SetSpatialUserFactor(uint, float value) { mSpatial.SetUserFactor(value); }

void CAudioMetaSampleInstance::SetObstructionFactor(float factor) { mSpatial.SetObstruction(factor); }

void CAudioMetaSampleInstance::SetOcclusionFactor(float factor) { mSpatial.SetOcclusion(factor); }
