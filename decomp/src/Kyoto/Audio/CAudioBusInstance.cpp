#include "Kyoto/Audio/CAudioBusInstance.hpp"

#include "Kyoto/Audio/CAudioBus.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"

CAudioBusInstance::CAudioBusInstance(const CAudioBus& bus)
: mId(bus.GetId())
, mParentId(bus.GetParentId())
, mFlags(0)
, mData(bus.BuildHierarchicalData())
, mCommandedVolume(0.f)
, mCommandedPitchRatio(1.f)
, mSoloSpeed(1.f)
, mSoloVolume(1.f)
, mSoloTarget(1.f)
, mSoloCount(0)
, mMuteCount(0) {}

float CAudioBusInstance::GetFinalVolume_Scale() const {
  if (HasFlag(kF_Muted)) {
    return 0.f;
  }
  return NAxal::ConvertDbToScale(mData.mVolume + mCommandedVolume) * mSoloVolume;
}

float CAudioBusInstance::GetFinalSend_dB() const { return HasFlag(kF_Muted) ? -96.f : mData.mEffectSend; }

void CAudioBusInstance::SetCommandedVolume(float volume, bool mute) {
  if (mute) {
    mCommandedVolume = -96.f;
    mFlags |= kF_Muted;
  } else {
    mCommandedVolume = __builtin_fabsf(volume) < 0.00001f ? 0.f : volume;
    mFlags &= ~kF_Muted;
  }
  mFlags |= kF_Volume;
}

void CAudioBusInstance::SetCommandedFilters(const TFilters& filters) {
  mCommandedFilters = filters;
  mFlags |= kF_Filters;
}

void CAudioBusInstance::SetCommandedPitchRatio(float ratio) {
  mCommandedPitchRatio = ratio;
  mFlags |= kF_Pitch;
}

bool CAudioBusInstance::Update(float dt) {
  const float last = mSoloVolume;
  if (mSoloVolume < 1.f && mSoloTarget == 1.f) {
    mSoloVolume = CMath::FastMin(1.f, mSoloVolume + mSoloSpeed * dt);
  } else if (mSoloVolume > 0.f && mSoloTarget == 0.f) {
    mSoloVolume = CMath::FastMax(0.f, mSoloVolume - mSoloSpeed * dt);
  }
  return mSoloVolume != last;
}

void CAudioBusInstance::IncrementSoloCount(float time) {
  if (mSoloCount != 0) {
    ++mSoloCount;
    return;
  }
  mSoloCount = 1;
  if (mMuteCount > 0) {
    FadeTo(1.f, time);
  }
}

void CAudioBusInstance::DecrementSoloCount(float time) {
  --mSoloCount;
  if (mSoloCount == 0 && mMuteCount > 0) {
    FadeTo(0.f, time);
  }
}

void CAudioBusInstance::IncrementMuteCountDueToOtherSoloedBuses(float time) {
  const short last = mMuteCount++;
  if (mSoloCount == 0 && last <= 0 && mMuteCount > 0) {
    FadeTo(0.f, time);
  }
}

void CAudioBusInstance::DecrementMuteCountDueToOtherSoloedBuses(float time) {
  const short last = mMuteCount--;
  if (mSoloCount == 0 && last > 0 && mMuteCount <= 0) {
    FadeTo(1.f, time);
  }
}

float CAudioBusInstance::GetFinalSourroundSend_Scale() const {
  return NAxal::ConvertDbToSaturatedScale(mData.mSurroundSend);
}

bool CAudioBusInstance::MergeFinalFilters(TFilters& bank) {
  NAxal::MergeFilterIntoBank(bank, mData.mFilter);
  return NAxal::MergeFilterBankIntoBank(bank, mCommandedFilters);
}

int CAudioBusInstance::CalculateRandomPitch(CRandom16& random) const {
  return random.RangeI(mData.mPitch - mData.mRandomPitch, mData.mRandomPitch + mData.mPitch);
}
