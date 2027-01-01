#include "Kyoto/Audio/CAxalVoiceEffect.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

CAxalVoiceEffect::CAxalVoiceEffect(uint id, const NAxal::SAcousticBounds& bounds,
                                   const NAxal::SVoiceEffectModulation& modulation,
                                   const NAxal::SVoiceEffectSettings& settings)
: mId(id)
, mBounds(bounds)
, mModulation(modulation)
, mSettings(settings)
, mFadedSettings(settings)
, mFade(0.f)
, mTargetTime(0.f)
, mTargetDuration(0.f)
, mNextDuration(0.f)
, mShuttingDown(false) {}

void CAxalVoiceEffect::FadeInAndContinue() { mShuttingDown = false; }

void CAxalVoiceEffect::FadeOutAndShutdown() { mShuttingDown = true; }

void CAxalVoiceEffect::UpdateModulation(const NAxal::SVoiceEffectModulation& modulation) {
  mModulation = modulation;
}

void CAxalVoiceEffect::UpdateSettings(const NAxal::SVoiceEffectSettings& settings, float duration) {
  mNextSettings = settings;
  mNextDuration = duration;
}

void CAxalVoiceEffect::Update(float dt, bool* changed, bool* finished) {
  const float oldFade = mFade;
  bool recalculate = false;
  if (mShuttingDown) {
    if (mFade > 0.f) {
      mFade = CMath::NeonMax(mFade + dt * -4.f, 0.f);
    }
  } else {
    bool ready = true;
    if (mTargetSettings.valid()) {
      recalculate = true;
      mTargetTime += dt;
      if (mTargetTime >= mTargetDuration) {
        mSettings = *mTargetSettings;
        mTargetSettings.clear();
      } else {
        ready = false;
      }
    }
    if (ready && mNextSettings.valid()) {
      mTargetSettings = *mNextSettings;
      mNextSettings.clear();
      mTargetDuration = mNextDuration;
      mNextDuration = 0.f;
      mTargetTime = 0.f;
    }
    mFade = CMath::NeonMin(dt * 4.f + mFade, 1.f);
  }

  bool different = false;
  if (recalculate || oldFade != mFade) {
    different = RecalcFadedSettings();
  }
  if (changed != nullptr) {
    *changed = different || mModulation.mParameter != NAxal::kVSP_None;
  }
  if (finished != nullptr) {
    *finished = mShuttingDown && mFade <= 0.f;
  }
}

bool CAxalVoiceEffect::RecalcFadedSettings() {
  NAxal::SVoiceEffectSettings settings;
  if (mFade < 1.1920929e-7f) {
    settings = NAxal::SVoiceEffectSettings();
    mFade = 0.f;
  } else {
    if (mTargetSettings.valid()) {
      const float t = CMath::Clamp(0.f, mTargetTime * FastReciprocalF(mTargetDuration), 1.f);
      const NAxal::SVoiceEffectSettings& target = *mTargetSettings;
      settings.mVoiceFilter =
          NAxal::SFilterSettings::Interpolate(mSettings.mVoiceFilter, target.mVoiceFilter, t);
      settings.mAuxFilter =
          NAxal::SFilterSettings::Interpolate(mSettings.mAuxFilter, target.mAuxFilter, t);
      settings.mVolumeScale =
          mSettings.mVolumeScale + (target.mVolumeScale - mSettings.mVolumeScale) * t;
      settings.mEffectSend =
          mSettings.mEffectSend + t * (target.mEffectSend - mSettings.mEffectSend);
    } else {
      settings = mSettings;
    }
    if (mFade < 1.f) {
      settings.mVoiceFilter = settings.mVoiceFilter.ComputeFade(mFade, NAxal::GetSampleRate());
      settings.mAuxFilter = settings.mAuxFilter.ComputeFade(mFade, NAxal::GetSampleRate());
      settings.mVolumeScale = (settings.mVolumeScale - 1.f) * mFade + 1.f;
      settings.mEffectSend = NAxal::LogFadeRelativeDb(settings.mEffectSend, mFade);
    }
  }

  if (settings.mVolumeScale == mFadedSettings.mVolumeScale &&
      settings.mEffectSend == mFadedSettings.mEffectSend &&
      settings.mVoiceFilter == mFadedSettings.mVoiceFilter &&
      settings.mAuxFilter == mFadedSettings.mAuxFilter) {
    return false;
  }
  mFadedSettings = settings;
  return true;
}

float CAxalVoiceEffect::GetFadedVolumeScale(float usage) const {
  return CMath::FastMax(0.f, (mFadedSettings.mVolumeScale - 1.f) * usage + 1.f);
}

float CAxalVoiceEffect::GetFadedEffectSend(float usage) const {
  return CMath::Clamp(-96.f, NAxal::LogFadeRelativeDb(mFadedSettings.mEffectSend, usage), 96.f);
}

NAxal::SFilterSettings CAxalVoiceEffect::GetFadedVoiceFilter(float usage, uint sampleRate) const {
  return mFadedSettings.mVoiceFilter.ComputeFade(usage, sampleRate);
}

NAxal::SFilterSettings CAxalVoiceEffect::GetFadedAuxFilter(float usage, uint sampleRate) const {
  return mFadedSettings.mAuxFilter.ComputeFade(usage, sampleRate);
}

float CAxalVoiceEffect::ModulateUsageByBounds(float usage, const CVector3f* listener,
                                              const CVector3f& source) const {
  if (!(usage > 0.f)) {
    return usage;
  }
  switch (mBounds.mVoiceMode) {
  case NAxal::SAcousticBounds::kVM_Ignore:
    break;
  case NAxal::SAcousticBounds::kVM_Fade:
    usage = mBounds.GetFadeForPosition(source) * usage;
    break;
  default:
    return usage;
  }
  if (listener != nullptr) {
    return usage * mBounds.GetFadeForPosition(*listener);
  }
  return usage * (mBounds.mMode == NAxal::SAcousticBounds::kM_Shapes ? 0.f : 1.f);
}
