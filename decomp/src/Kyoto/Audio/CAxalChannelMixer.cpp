#include "Kyoto/Audio/CAxalChannelMixer.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/ISampleDataProvider.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "nn/audio.hpp"

static const float kFull = 1.f;
static const float kHalfPower = 0.70710677f; // on two speakers, as loud as in full on one
static float sLFEVolume;

typedef NAxal::SChannelInfo SInfo;

// What is left of a side when the balance moves to the other one.
static inline float GetVolumeBelow(float balance) { return balance > 0.f ? 1.f - balance : 1.f; }
static inline float GetVolumeAbove(float balance) { return balance < 0.f ? balance + 1.f : 1.f; }

static inline void MakeRoom(TChannelRoutings& routings, int count) {
  const int capacity = routings.capacity();
  if (uint(routings.size() + 1) > uint(capacity)) {
    routings.reserve(ulong(long(capacity) + count));
  }
}

void CAxalChannelMixer::EnableLFE(bool enable) { sLFEVolume = enable ? kHalfPower : 0.f; }

int CAxalChannelMixer5_1::RouteAbsoluteByChannelMask(const NAxal::SChannelInfo& info, float pan, float fade,
                                                     float rear, TChannelRoutings& routings) const {
  const uint mask = info.mMask;
  pan = CMath::Clamp(-1.f, pan, 1.f);
  fade = CMath::Clamp(-1.f, fade, 1.f);
  routings.clear();
  routings.reserve(6);

  const float leftVolume = GetVolumeBelow(pan);
  const float rightVolume = GetVolumeAbove(pan);
  const float rearVolume = GetVolumeBelow(fade);
  const float frontVolume = GetVolumeAbove(fade);
  float toRear;
  float toFront;
  NAxal::ComputeEqualPowerCrossfadeGains(fade * 0.5f + 0.5f, toRear, toFront);
  toRear = CMath::FastMin(1.f, toRear + rear);

  int source = 0;
  if (mask & SInfo::kC_FrontLeft) {
    if (mask & SInfo::kC_RearLeft) {
      routings.emplace_back(source, nn::audio::ChannelMapping_FrontLeft, leftVolume * frontVolume);
    } else {
      routings.emplace_back(source, nn::audio::ChannelMapping_FrontLeft, leftVolume * toFront);
      routings.emplace_back(source, nn::audio::ChannelMapping_RearLeft, leftVolume * toRear);
    }
    ++source;
  }
  if (mask & SInfo::kC_FrontRight) {
    if (mask & SInfo::kC_RearRight) {
      routings.emplace_back(source, nn::audio::ChannelMapping_FrontRight, rightVolume * frontVolume);
    } else {
      routings.emplace_back(source, nn::audio::ChannelMapping_FrontRight, rightVolume * toFront);
      routings.emplace_back(source, nn::audio::ChannelMapping_RearRight, rightVolume * toRear);
    }
    ++source;
  }
  if (mask & SInfo::kC_Center) {
    routings.emplace_back(source, nn::audio::ChannelMapping_FrontCenter, kFull);
    ++source;
  }
  if (mask & SInfo::kC_LowFrequency) {
    routings.emplace_back(source, nn::audio::ChannelMapping_LowFrequency, kFull);
    ++source;
  }
  if (mask & SInfo::kC_RearLeft) {
    routings.emplace_back(source, nn::audio::ChannelMapping_RearLeft, leftVolume * rearVolume);
    ++source;
  }
  if (mask & SInfo::kC_RearRight) {
    routings.emplace_back(source, nn::audio::ChannelMapping_RearRight, rightVolume * rearVolume);
    ++source;
  }
  return source;
}

void CAxalChannelMixer5_1::RouteAbsolute(float pan, float fade, float rear, const float center,
                                         TChannelRoutings& routings) const {
  float right;
  float left;
  NAxal::ComputeEqualPowerCrossfadeGains(CMath::Clamp(-1.f, pan, 1.f) * 0.5f + 0.5f, left, right);
  float toRear;
  float toFront;
  NAxal::ComputeEqualPowerCrossfadeGains(CMath::Clamp(-1.f, fade, 1.f) * 0.5f + 0.5f, toRear, toFront);
  toRear = CMath::FastMin(1.f, toRear + rear);

  routings.clear();
  routings.reserve(6);
  const int source = 0;
  if (center > 0.f) {
    routings.emplace_back(source, nn::audio::ChannelMapping_FrontCenter, center);
  }
  routings.emplace_back(source, nn::audio::ChannelMapping_FrontLeft, toFront * left);
  routings.emplace_back(source, nn::audio::ChannelMapping_FrontRight, toFront * right);
  routings.emplace_back(source, nn::audio::ChannelMapping_RearLeft, toRear * left);
  routings.emplace_back(source, nn::audio::ChannelMapping_RearRight, toRear * right);
}

int CAxalChannelMixerStereo::RouteAbsoluteByChannelMask(const NAxal::SChannelInfo& info, float pan, float fade,
                                                        float rear, TChannelRoutings& routings) const {
  const float leftVolume = GetVolumeBelow(pan);
  const float rightVolume = GetVolumeAbove(pan);
  const float rearVolume = GetVolumeBelow(fade);
  const float frontVolume = GetVolumeAbove(fade);
  const uint mask = info.mMask;
  routings.clear();
  routings.reserve(6);

  int source = 0;
  if (mask & SInfo::kC_FrontLeft) {
    const float volume = mask & SInfo::kC_RearLeft ? leftVolume * frontVolume : leftVolume;
    routings.emplace_back(source, nn::audio::ChannelMapping_FrontLeft, volume);
    ++source;
  }
  if (mask & SInfo::kC_FrontRight) {
    const float volume = mask & SInfo::kC_RearRight ? rightVolume * frontVolume : rightVolume;
    routings.emplace_back(source, nn::audio::ChannelMapping_FrontRight, volume);
    ++source;
  }
  if (mask & SInfo::kC_Center) {
    MakeRoom(routings, 2);
    routings.emplace_back(source, nn::audio::ChannelMapping_FrontLeft, kHalfPower);
    routings.emplace_back(source, nn::audio::ChannelMapping_FrontRight, kHalfPower);
    ++source;
  }
  if (mask & SInfo::kC_LowFrequency) {
    if (sLFEVolume > 0.f) {
      MakeRoom(routings, 2);
      routings.emplace_back(source, nn::audio::ChannelMapping_FrontLeft, sLFEVolume);
      routings.emplace_back(source, nn::audio::ChannelMapping_FrontRight, sLFEVolume);
    }
    ++source;
  }
  if (mask & SInfo::kC_RearLeft) {
    MakeRoom(routings, 2);
    routings.emplace_back(source, nn::audio::ChannelMapping_FrontLeft, leftVolume * rearVolume);
    ++source;
  }
  if (mask & SInfo::kC_RearRight) {
    MakeRoom(routings, 1);
    routings.emplace_back(source, nn::audio::ChannelMapping_FrontRight, rightVolume * rearVolume);
    ++source;
  }
  return source;
}

void CAxalChannelMixerStereo::RouteAbsolute(float pan, float fade, float rear, float center,
                                            TChannelRoutings& routings) const {
  float right;
  float left;
  NAxal::ComputeEqualPowerCrossfadeGains(CMath::Clamp(-1.f, pan, 1.f) * 0.5f + 0.5f, left, right);
  const int source = 0;
  routings.clear();
  routings.reserve(6);
  routings.emplace_back(source, nn::audio::ChannelMapping_FrontLeft, left);
  routings.emplace_back(source, nn::audio::ChannelMapping_FrontRight, right);
}

rstl::single_ptr< CAxalChannelMixer > CAxalChannelMixer::Create_5_1() {
  return rstl::single_ptr< CAxalChannelMixer >(NEW CAxalChannelMixer5_1());
}

rstl::single_ptr< CAxalChannelMixer > CAxalChannelMixer::Create_Stereo() {
  return rstl::single_ptr< CAxalChannelMixer >(NEW CAxalChannelMixerStereo());
}
