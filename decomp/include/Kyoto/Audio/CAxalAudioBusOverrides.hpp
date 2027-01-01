#pragma once

#include "Kyoto/Audio/NAxal.hpp"
#include "rstl/bitset.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NAxal {

// What is made of two overrides of one bus with the same priority. The names are guesses.
enum EAudioBusDriverPolicy : int {
  kABDP_Highest,
  kABDP_Lowest,
  kABDP_Multiply,
  kABDP_Mean,
};

} // namespace NAxal

// Values that audio busses get instead of their own. The most important come first.
class CAxalAudioBusOverrides {
public:
  typedef rstl::bitset< 255 > TBusses; // the name is a guess

  class CAudioBusOverride {
  public:
    // The names are guesses.
    enum EState : int {
      kS_FadeIn,
      kS_FadeOut,
      kS_Full,
      kS_Finished,
    };

    inline CAudioBusOverride(uint id, uint priority, float fadeInTime, float fadeOutTime,
                             NAxal::EAudioBusDriverPolicy policy, const TBusses& busses)
    : mId(id)
    , mPriority(priority)
    , mFadeInTime(fadeInTime)
    , mFadeOutTime(fadeOutTime)
    , mPolicy(policy)
    , mBusses(busses)
    , mState(fadeInTime > 0.f ? kS_FadeIn : kS_Full)
    , mTime(0.f)
    , mFade(0.f) {}

    void Update(float dt);
    void Remove();
    bool MatchesOverrideSignature(uint id, uint priority, const TBusses& busses) const;
    // Each as far as it is faded in, or nothing.
    const rstl::optional_object< float >& GetVolumeOverride_dB() const;
    const rstl::optional_object< float >& GetClampedVolumeOverride_dB() const;
    const rstl::optional_object< float >& GetEffectSendOverride_dB() const;
    const rstl::optional_object< float >& GetDryLevelOverride_dB() const;
    const rstl::optional_object< float >& GetPitchOverride() const;
    const rstl::optional_object< NAxal::SFilterSettings >& GetVoiceFilterOverride() const;
    const rstl::optional_object< NAxal::SFilterSettings >& GetAuxFilterOverride() const;

    // The higher the more important; the ids only make the order certain.
    inline ulong GetSortKey() const { return ulong(mPriority) << 32 | mId; }

    uint mId;
    uint mPriority;
    float mFadeInTime;
    float mFadeOutTime;
    NAxal::EAudioBusDriverPolicy mPolicy;
    TBusses mBusses;
    EState mState;
    float mTime; // since the state began
    float mFade;
    rstl::optional_object< float > mVolume;
    rstl::optional_object< float > mClampedVolume;
    rstl::optional_object< float > mEffectSend;
    rstl::optional_object< float > mDryLevel;
    rstl::optional_object< float > mPitch;
    rstl::optional_object< NAxal::SFilterSettings > mVoiceFilter;
    rstl::optional_object< NAxal::SFilterSettings > mAuxFilter;
    mutable rstl::optional_object< float > mFadedVolume;
    mutable rstl::optional_object< float > mFadedClampedVolume;
    mutable rstl::optional_object< float > mFadedEffectSend;
    mutable rstl::optional_object< float > mFadedDryLevel;
    mutable rstl::optional_object< float > mFadedPitch;
    mutable rstl::optional_object< NAxal::SFilterSettings > mFadedVoiceFilter;
    mutable rstl::optional_object< NAxal::SFilterSettings > mFadedAuxFilter;
  };

  CAxalAudioBusOverrides();

  void Update(float dt);
  void CalculateOverriddenAudioBusses();
  void AddOverride(const CAudioBusOverride& override);
  void RemoveOverride(uint id);
  // Also when one just ended.
  bool HasAudioBusOverride(uchar bus) const;
  // These work on the overrides that were added with the same three things.
  void UpdateOverrideVolume_dB(uint id, uint priority, const TBusses& busses, float value);
  void UpdateOverrideClampedVolume_dB(uint id, uint priority, const TBusses& busses, float value);
  void UpdateOverrideSend_dB(uint id, uint priority, const TBusses& busses, float value);
  void UpdateOverrideDryLevel_dB(uint id, uint priority, const TBusses& busses, float value);
  void UpdateOverridePitch(uint id, uint priority, const TBusses& busses, float value);
  void UpdateOverrideVoiceFilter(uint id, uint priority, const TBusses& busses, const NAxal::SFilterSettings& filter);
  void UpdateOverrideAuxFilter(uint id, uint priority, const TBusses& busses, const NAxal::SFilterSettings& filter);
  void ClearOverrideVolume(uint id, uint priority, const TBusses& busses);
  void ClearOverrideClampedVolume(uint id, uint priority, const TBusses& busses);
  void ClearOverrideSend(uint id, uint priority, const TBusses& busses);
  void ClearOverrideDryLevel(uint id, uint priority, const TBusses& busses);
  void ClearOverridePitch(uint id, uint priority, const TBusses& busses);
  void ClearOverrideVoiceFilter(uint id, uint priority, const TBusses& busses);
  void ClearOverrideAuxFilter(uint id, uint priority, const TBusses& busses);
  float GetOverriddenVolume_dB(uchar bus) const;
  float GetOverriddenClampedVolume_dB(uchar bus) const;
  float GetOverriddenEffectSend_dB(uchar bus) const;
  float GetOverriddenDryLevel_dB(uchar bus) const;
  float GetOverriddenPitchRatio(uchar bus) const;
  NAxal::SFilterSettings GetOverriddenVoiceFilter(uchar bus) const;
  NAxal::SFilterSettings GetOverriddenAuxFilter(uchar bus) const;

  inline const TBusses& GetChangedBusses() const { return mChangedBusses; }
  inline void ClearChangedBus(uchar bus) { mChangedBusses.reset(bus); }

private:
  // Of the most important overrides of a bus that have a value.
  template < typename T >
  rstl::optional_object< T > GetOverridden(const rstl::optional_object< T >& (CAudioBusOverride::*getter)() const,
                                           uchar bus) const;

  rstl::vector< CAudioBusOverride > mOverrides;
  TBusses mBusses; // those with overrides
  TBusses mChangedBusses;
};
CHECK_SIZEOF(CAxalAudioBusOverrides, 0x50);
CHECK_SIZEOF(CAxalAudioBusOverrides::CAudioBusOverride, 0xe0);
CHECK_OFFSETOF(CAxalAudioBusOverrides::CAudioBusOverride, mVolume, 0x40);
CHECK_OFFSETOF(CAxalAudioBusOverrides::CAudioBusOverride, mFadedVolume, 0x90);
