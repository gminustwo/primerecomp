#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioMetaSample.hpp"
#include "Kyoto/Audio/CAudioSoundEffectEvent.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class IObjectStore;

// A sound from the game's files: groups of samples and of other groups. The last group is what plays. The names of
// the fields are guesses.
class CAudioSoundEffect {
public:
  // Another group in a group.
  struct CGobRefData {
    explicit CGobRefData(CInputStream& in);

    int mGob;
    rstl::vector< NAudioManager::STimelineEvent > mTimeline;
  };

  struct CEventData {
    CEventData(CInputStream& in, const CAudioSoundEffect& sound);
    ~CEventData();

    CAudioSoundEffectEvent mEvent;
    rstl::vector< NAudioManager::STimelineEvent > mTimeline;
  };

  // Plays all it has, each at its times, or one of them by chance.
  class CGobData {
  public:
    CGobData(bool timed, bool allowRepeat, float chance);
    CGobData(CInputStream& in, IObjectStore& store, const CAudioSoundEffect& sound);
    CGobData(CGobData&& other);
    CGobData& operator=(CGobData&& other);

    bool TryCacheDependencies() const;
    int GetLastChosenIndex() const; // -1 for none
    void SetLastChosenIndex(int index) const;

    bool mTimed;
    bool mAllowRepeat; // of the one chosen last
    float mChance;
    mutable int mLastChosen;
    mutable int mPlaybackSet; // of mLastChosen
    rstl::vector< CAudioMetaSample > mSamples;
    rstl::vector< CGobRefData > mGobs;
    rstl::vector< CEventData > mEvents;
  };

  CAudioSoundEffect(CInputStream& in, IObjectStore& store, const CObjectTag& tag);
  CAudioSoundEffect(CAudioSoundEffect&& other);
  CAudioSoundEffect& operator=(CAudioSoundEffect&& other);

  void FinishConstructing(CInputStream& in, IObjectStore& store, const CObjectTag& tag);
  bool TryCacheDependencies() const;
  CAudioHandle AllocateAudioHandle() const;
  CAudioHandle AllocateAudioHandleIgnoreChance() const;
  CAudioHandle AllocateAudioHandleIgnoreChanceAndInstances() const;
  CAudioHandle Play(const NAudioManager::SSoundParameters& parms) const;
  CAudioHandle Play2dSound() const;
  void IncInstance() const;
  void DecInstance() const;
  static uint ResType();

  // The game inlines these; the names are guesses.
  inline const CObjectTag& GetObjectTag() const { return mTag; }
  inline bool IsLooped() const { return mLooped; }
  inline bool IsVocal() const { return mVocal; }
  inline float GetPriority() const { return mVocalPriority; }
  inline bool UsesGlobalEffects() const { return mUsesGlobalEffects; }
  inline bool EndsEventsWhenStopped() const { return mEndsEventsWhenStopped; }
  inline float GetObstructionScale() const { return mObstructionScale; }
  inline float GetOcclusionScale() const { return mOcclusionScale; }
  inline const rstl::string& GetName() const { return mName; }
  inline const rstl::vector< CGobData >& GetGobs() const { return mGobs; }
  inline float GetMaxDuration() const {
    float result = 0.f;
    for (const CGobData& gob : mGobs) {
      for (const CAudioMetaSample& sample : gob.mSamples) {
        const float duration = sample.GetMaxDuration();
        result = result > duration ? result : duration;
      }
    }
    return result;
  }

private:
  uint x0_;
  int x4_;
  float mVocalPriority;
  float mObstructionScale;
  float mOcclusionScale;
  rstl::string mName;
  bool mLooped : 1;
  bool mVocal : 1;
  bool mOccludable : 1;
  bool mObstructable : 1;
  bool mUsesGlobalEffects : 1;
  bool mStopsOldest : 1; // when there are too many
  bool mLimited : 1;
  bool mEndsEventsWhenStopped : 1;
  int mMaxInstances;
  rstl::vector< CGobData > mGobs;
  CObjectId mBusHierarchyId;
  uchar mBusId;
  CObjectTag mTag;
  int mStoreId;
  mutable int mInstanceCount;

  friend struct SAudioSoundEffectLayout;
};
CHECK_SIZEOF(CAudioSoundEffect::CGobRefData, 0x18);
CHECK_SIZEOF(CAudioSoundEffect::CEventData, 0x28);
CHECK_SIZEOF(CAudioSoundEffect::CGobData, 0x40);
CHECK_SIZEOF(CAudioSoundEffect, 0x98);

struct SAudioSoundEffectLayout {
  CHECK_OFFSETOF(CAudioSoundEffect, mName, 0x18);
  CHECK_OFFSETOF(CAudioSoundEffect, mMaxInstances, 0x34);
  CHECK_OFFSETOF(CAudioSoundEffect, mBusHierarchyId, 0x48);
  CHECK_OFFSETOF(CAudioSoundEffect, mTag, 0x60);
  CHECK_OFFSETOF(CAudioSoundEffect, mStoreId, 0x90);
};
