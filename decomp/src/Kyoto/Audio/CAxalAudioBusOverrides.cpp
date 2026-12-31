#include "Kyoto/Audio/CAxalAudioBusOverrides.hpp"

#include "rstl/algorithm.hpp"

void CAxalAudioBusOverrides::CAudioBusOverride::Update(float dt) {
  switch (mState) {
  case kS_FadeIn:
    mTime += dt;
    if (mTime >= mFadeInTime) {
      mState = kS_Full;
      mTime = 0.f;
      mFade = 1.f;
    } else {
      mFade = mTime / mFadeInTime;
    }
    break;
  case kS_FadeOut:
    mTime += dt;
    if (mTime >= mFadeOutTime) {
      mState = kS_Finished;
      mTime = 0.f;
      mFade = 0.f;
    } else {
      mFade = 1.f - mTime / mFadeOutTime;
    }
    break;
  default:
    break;
  }
}

void CAxalAudioBusOverrides::CAudioBusOverride::Remove() {
  mState = mFadeOutTime > 0.f ? kS_FadeOut : kS_Finished;
  mTime = 0.f;
}

bool CAxalAudioBusOverrides::CAudioBusOverride::MatchesOverrideSignature(uint id, uint priority,
                                                                         const TBusses& busses) const {
  return mId == id && mPriority == priority && mBusses == busses;
}

const rstl::optional_object< float >& CAxalAudioBusOverrides::CAudioBusOverride::GetVolumeOverride_dB() const {
  if (mState == kS_Full) {
    return mVolume;
  }
  if (mVolume.valid()) {
    mFadedVolume = *mVolume * mFade;
  } else {
    mFadedVolume.clear();
  }
  return mFadedVolume;
}

const rstl::optional_object< float >& CAxalAudioBusOverrides::CAudioBusOverride::GetClampedVolumeOverride_dB() const {
  if (mState == kS_Full) {
    return mClampedVolume;
  }
  if (mClampedVolume.valid()) {
    mFadedClampedVolume = *mClampedVolume * mFade;
  } else {
    mFadedClampedVolume.clear();
  }
  return mFadedClampedVolume;
}

const rstl::optional_object< float >& CAxalAudioBusOverrides::CAudioBusOverride::GetEffectSendOverride_dB() const {
  if (mState == kS_Full) {
    return mEffectSend;
  }
  if (mEffectSend.valid()) {
    mFadedEffectSend = *mEffectSend * mFade;
  } else {
    mFadedEffectSend.clear();
  }
  return mFadedEffectSend;
}

const rstl::optional_object< float >& CAxalAudioBusOverrides::CAudioBusOverride::GetDryLevelOverride_dB() const {
  if (mState == kS_Full) {
    return mDryLevel;
  }
  if (mDryLevel.valid()) {
    mFadedDryLevel = *mDryLevel * mFade;
  } else {
    mFadedDryLevel.clear();
  }
  return mFadedDryLevel;
}

const rstl::optional_object< float >& CAxalAudioBusOverrides::CAudioBusOverride::GetPitchOverride() const {
  if (mState == kS_Full) {
    return mPitch;
  }
  if (mPitch.valid()) {
    mFadedPitch = (*mPitch - 1.f) * mFade + 1.f;
  } else {
    mFadedPitch.clear();
  }
  return mFadedPitch;
}

const rstl::optional_object< NAxal::SFilterSettings >&
CAxalAudioBusOverrides::CAudioBusOverride::GetVoiceFilterOverride() const {
  if (mState == kS_Full) {
    return mVoiceFilter;
  }
  if (mVoiceFilter.valid()) {
    const NAxal::SFilterSettings faded = mVoiceFilter->ComputeFade(mFade, NAxal::GetSampleRate());
    mFadedVoiceFilter = static_cast< const NAxal::SFilterSettings& >(faded);
  } else {
    mFadedVoiceFilter.clear();
  }
  return mFadedVoiceFilter;
}

const rstl::optional_object< NAxal::SFilterSettings >&
CAxalAudioBusOverrides::CAudioBusOverride::GetAuxFilterOverride() const {
  if (mState == kS_Full) {
    return mAuxFilter;
  }
  if (mAuxFilter.valid()) {
    const NAxal::SFilterSettings faded = mAuxFilter->ComputeFade(mFade, NAxal::GetSampleRate());
    mFadedAuxFilter = static_cast< const NAxal::SFilterSettings& >(faded);
  } else {
    mFadedAuxFilter.clear();
  }
  return mFadedAuxFilter;
}

CAxalAudioBusOverrides::CAxalAudioBusOverrides() { mOverrides.reserve(16); }

void CAxalAudioBusOverrides::Update(float dt) {
  bool removed = false;
  for (auto it = mOverrides.begin(); it != mOverrides.end();) {
    CAudioBusOverride& override = *it;
    const CAudioBusOverride::EState last = override.mState;
    override.Update(dt);
    if (last != CAudioBusOverride::kS_Full || override.mState != CAudioBusOverride::kS_Full) {
      mChangedBusses |= override.mBusses;
      if (override.mState == CAudioBusOverride::kS_Finished) {
        it = mOverrides.erase(it);
        removed = true;
        continue;
      }
    }
    ++it;
  }
  if (removed) {
    CalculateOverriddenAudioBusses();
  }
}

void CAxalAudioBusOverrides::CalculateOverriddenAudioBusses() {
  mBusses.clear();
  for (const CAudioBusOverride& override : mOverrides) {
    mBusses |= override.mBusses;
  }
}

template < typename T >
static inline bool Clear(rstl::optional_object< T >& value) {
  const bool had = value.valid();
  value.clear();
  return had;
}

static inline bool IsBefore(const CAxalAudioBusOverrides::CAudioBusOverride& a,
                            const CAxalAudioBusOverrides::CAudioBusOverride& b) {
  return a.GetSortKey() > b.GetSortKey();
}

void CAxalAudioBusOverrides::AddOverride(const CAudioBusOverride& override) {
  auto it = mOverrides.begin();
  for (; it != mOverrides.end(); ++it) {
    if ((*it).MatchesOverrideSignature(override.mId, override.mPriority, override.mBusses)) {
      break;
    }
  }
  if (it == mOverrides.end()) {
    mOverrides.insert_into(rstl::lower_bound(mOverrides.begin(), mOverrides.end(), override, IsBefore), 1,
                           rstl::const_counting_iterator< CAudioBusOverride >(&override, 0));
  }
  mChangedBusses |= override.mBusses;
  CalculateOverriddenAudioBusses();
}

void CAxalAudioBusOverrides::RemoveOverride(uint id) {
  bool removed = false;
  for (auto it = mOverrides.begin(); it != mOverrides.end();) {
    CAudioBusOverride& override = *it;
    if (override.mId == id) {
      mChangedBusses |= override.mBusses;
      override.Remove();
      if (override.mState == CAudioBusOverride::kS_Finished) {
        it = mOverrides.erase(it);
        removed = true;
        continue;
      }
    }
    ++it;
  }
  if (removed) {
    CalculateOverriddenAudioBusses();
  }
}

bool CAxalAudioBusOverrides::HasAudioBusOverride(uchar bus) const {
  return mBusses.test(bus) || mChangedBusses.test(bus);
}

void CAxalAudioBusOverrides::UpdateOverrideVolume_dB(uint id, uint priority, const TBusses& busses, float value) {
  mChangedBusses |= busses;
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses)) {
      override.mVolume = value;
    }
  }
}

void CAxalAudioBusOverrides::UpdateOverrideClampedVolume_dB(uint id, uint priority, const TBusses& busses, float value) {
  mChangedBusses |= busses;
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses)) {
      override.mClampedVolume = value;
    }
  }
}

void CAxalAudioBusOverrides::UpdateOverrideSend_dB(uint id, uint priority, const TBusses& busses, float value) {
  mChangedBusses |= busses;
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses)) {
      override.mEffectSend = value;
    }
  }
}

void CAxalAudioBusOverrides::UpdateOverrideDryLevel_dB(uint id, uint priority, const TBusses& busses, float value) {
  mChangedBusses |= busses;
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses)) {
      override.mDryLevel = value;
    }
  }
}

void CAxalAudioBusOverrides::UpdateOverridePitch(uint id, uint priority, const TBusses& busses, float value) {
  mChangedBusses |= busses;
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses)) {
      override.mPitch = value;
    }
  }
}

void CAxalAudioBusOverrides::UpdateOverrideVoiceFilter(uint id, uint priority, const TBusses& busses, const NAxal::SFilterSettings& filter) {
  mChangedBusses |= busses;
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses)) {
      override.mVoiceFilter = filter;
    }
  }
}

void CAxalAudioBusOverrides::UpdateOverrideAuxFilter(uint id, uint priority, const TBusses& busses, const NAxal::SFilterSettings& filter) {
  mChangedBusses |= busses;
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses)) {
      override.mAuxFilter = filter;
    }
  }
}

void CAxalAudioBusOverrides::ClearOverrideVolume(uint id, uint priority, const TBusses& busses) {
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses) && Clear(override.mVolume)) {
      mChangedBusses |= busses;
    }
  }
}

void CAxalAudioBusOverrides::ClearOverrideClampedVolume(uint id, uint priority, const TBusses& busses) {
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses) && Clear(override.mClampedVolume)) {
      mChangedBusses |= busses;
    }
  }
}

void CAxalAudioBusOverrides::ClearOverrideSend(uint id, uint priority, const TBusses& busses) {
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses) && Clear(override.mEffectSend)) {
      mChangedBusses |= busses;
    }
  }
}

void CAxalAudioBusOverrides::ClearOverrideDryLevel(uint id, uint priority, const TBusses& busses) {
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses) && Clear(override.mDryLevel)) {
      mChangedBusses |= busses;
    }
  }
}

void CAxalAudioBusOverrides::ClearOverridePitch(uint id, uint priority, const TBusses& busses) {
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses) && Clear(override.mPitch)) {
      mChangedBusses |= busses;
    }
  }
}

void CAxalAudioBusOverrides::ClearOverrideVoiceFilter(uint id, uint priority, const TBusses& busses) {
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses) && Clear(override.mVoiceFilter)) {
      mChangedBusses |= busses;
    }
  }
}

void CAxalAudioBusOverrides::ClearOverrideAuxFilter(uint id, uint priority, const TBusses& busses) {
  for (CAudioBusOverride& override : mOverrides) {
    if (override.MatchesOverrideSignature(id, priority, busses) && Clear(override.mAuxFilter)) {
      mChangedBusses |= busses;
    }
  }
}

// The two a policy is asked about: what there is so far, and the next.
static inline void Combine(float& value, float other, NAxal::EAudioBusDriverPolicy policy) {
  switch (policy) {
  case NAxal::kABDP_Highest:
    value = rstl::max_val(other, value);
    break;
  case NAxal::kABDP_Lowest:
    value = rstl::min_val(other, value);
    break;
  case NAxal::kABDP_Multiply:
    value *= other;
    break;
  case NAxal::kABDP_Mean:
    value = (value + other) * 0.5f;
    break;
  }
}

static inline void Combine(NAxal::SFilterSettings& value, const NAxal::SFilterSettings& other,
                           NAxal::EAudioBusDriverPolicy policy) {
  NAxal::SFilterSettings combined = value;
  const NAxal::SFilterSettings filter = other;
  switch (policy) {
  case NAxal::kABDP_Highest:
    combined.CombineFilterMax(filter);
    break;
  case NAxal::kABDP_Lowest:
    combined.CombineFilterMin(filter);
    break;
  case NAxal::kABDP_Multiply:
    combined.CombineFilter(filter);
    break;
  case NAxal::kABDP_Mean:
    combined.CombineFilterMean(filter);
    break;
  }
  value = combined;
}

template < typename T >
inline rstl::optional_object< T >
CAxalAudioBusOverrides::GetOverridden(const rstl::optional_object< T >& (CAudioBusOverride::*getter)() const,
                                      uchar bus) const {
  rstl::optional_object< T > result;
  uint priority = 0;
  for (const CAudioBusOverride& override : mOverrides) {
    if (!override.mBusses.test(bus)) {
      continue;
    }
    if (override.mPriority < priority) {
      break;
    }
    const rstl::optional_object< T >& value = (override.*getter)();
    if (value.valid()) {
      if (result.valid()) {
        Combine(*result, *value, override.mPolicy);
      } else {
        result = value;
      }
      priority = override.mPriority;
    }
  }
  return result;
}

float CAxalAudioBusOverrides::GetOverriddenVolume_dB(uchar bus) const {
  const rstl::optional_object< float > value = GetOverridden(&CAudioBusOverride::GetVolumeOverride_dB, bus);
  return value.valid() ? *value : 0.f;
}

float CAxalAudioBusOverrides::GetOverriddenClampedVolume_dB(uchar bus) const {
  const rstl::optional_object< float > value = GetOverridden(&CAudioBusOverride::GetClampedVolumeOverride_dB, bus);
  return value.valid() ? *value : 0.f;
}

float CAxalAudioBusOverrides::GetOverriddenEffectSend_dB(uchar bus) const {
  const rstl::optional_object< float > value = GetOverridden(&CAudioBusOverride::GetEffectSendOverride_dB, bus);
  return value.valid() ? *value : 0.f;
}

float CAxalAudioBusOverrides::GetOverriddenDryLevel_dB(uchar bus) const {
  const rstl::optional_object< float > value = GetOverridden(&CAudioBusOverride::GetDryLevelOverride_dB, bus);
  return value.valid() ? *value : 0.f;
}

float CAxalAudioBusOverrides::GetOverriddenPitchRatio(uchar bus) const {
  const rstl::optional_object< float > value = GetOverridden(&CAudioBusOverride::GetPitchOverride, bus);
  return value.valid() ? *value : 1.f;
}

NAxal::SFilterSettings CAxalAudioBusOverrides::GetOverriddenVoiceFilter(uchar bus) const {
  const rstl::optional_object< NAxal::SFilterSettings > filter =
      GetOverridden(&CAudioBusOverride::GetVoiceFilterOverride, bus);
  return filter.valid() ? *filter : NAxal::SFilterSettings::NoFilter();
}

NAxal::SFilterSettings CAxalAudioBusOverrides::GetOverriddenAuxFilter(uchar bus) const {
  const rstl::optional_object< NAxal::SFilterSettings > filter =
      GetOverridden(&CAudioBusOverride::GetAuxFilterOverride, bus);
  return filter.valid() ? *filter : NAxal::SFilterSettings::NoFilter();
}
