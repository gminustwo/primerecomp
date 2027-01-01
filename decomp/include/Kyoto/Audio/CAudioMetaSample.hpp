#pragma once

#include "Kyoto/Audio/CAxalHandle.hpp"
#include "Kyoto/Audio/CInstanceLimit.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioMetaSampleInstance;
class CInputStream;
class CRandom16;
class IObjectStore;

namespace NAudioManager {
// When a sample of a sound plays.
struct STimelineEvent {
  explicit STimelineEvent(CInputStream& in);

  float mTime;
  float mDuration; // 0: as long as the sample
};
CHECK_SIZEOF(STimelineEvent, 0x8);
} // namespace NAudioManager

// A sample and how a sound effect plays it. The names of the fields are guesses.
class CAudioMetaSample {
public:
  CAudioMetaSample(CInputStream& in, IObjectStore& store, const CObjectId& requester);
  CAudioMetaSample(CAudioMetaSample&& other);
  CAudioMetaSample& operator=(CAudioMetaSample&& other);
  ~CAudioMetaSample();

  bool HasLowPassData() const;
  uint GetLowPassFrequency(float time) const;
  bool TryCacheDependencies() const;
  CAxalHandle PlaySampleFromTime(float time, bool loop) const;
  CAxalHandle PlaySampleFromIndex(uint index, bool loop) const;
  bool AccommodateNewInstance() const; // false when there is no room
  void ConfigureHandleForMasterMix(CAxalHandle& handle, bool positional) const;
  void ConfigureHandleForWorldMix(CAxalHandle& handle, bool positional, bool headRelative) const;
  float GetVolume_Scale(float time) const;
  void IncInstance() const;
  void DecInstance() const;
  int CalculateRandomPitch(CRandom16& random) const;
  uint CalculateRandomStartTime(CRandom16& random) const;
  float CalculateRandomVolumeScale(CRandom16& random) const;
  float CalculateRandomDelayTime(CRandom16& random) const;
  NAxal::SFilterSettings GetVoiceFilter(float time) const;
  NAxal::SFilterSettings GetAuxFilter(float time) const;
  float EvaluateFadeInTime(float time) const;
  float EvaluateFadeOutTime(float time) const;
  bool HasStreamedSampleData() const;
  float GetMaxDuration() const;

  // The game inlines these; the names are guesses.
  inline float GetMinDistance() const { return mMinDistance; }
  inline float GetMaxDistance() const { return mMaxDistance; }
  inline float GetChance() const { return mChance; }
  inline bool IsLooped() const { return mLooped; }
  inline bool AllowsAcoustics() const { return mAllowAcoustics; }
  inline int GetPriority() const { return mPriority; }
  inline const rstl::vector< NAudioManager::STimelineEvent >& GetTimeline() const { return mTimeline; }

private:
  friend class CAudioMetaSampleInstance;

  CObjectId mSampleId;
  CObjectId mRequesterId;
  CToken mSample;
  float mDistanceCurve;
  int mMaxInstances; // 0: as many as there are
  mutable int mInstanceCount;
  uint x3c_; // never set
  float mMinDistance;
  float mMaxDistance;
  float mVolume;
  float mRandomVolume; // in dB
  float mFadeInTime;
  float mFadeInCurve;
  float mFadeOutTime;
  float mFadeOutCurve;
  int mPitch; // in cents
  int mRandomPitch;
  int mPitchBendRange;
  int mStartTime; // in milliseconds
  int mRandomStartTime;
  float mChance; // among others: a weight
  float mDelayTime;
  float mRandomDelayTime;
  uint x80_;
  float mCenterChannelUsage;
  float mSendLevel; // in dB
  bool mDoppler : 1;
  bool mLooped : 1;
  bool x8c_2_ : 1;
  bool mAllowAcoustics : 1;
  bool mStopOldest : 1; // when there are too many
  CMayaSpline mVolumeOverTime;
  CMayaSpline mPitchOverTime;
  CMayaSpline mPanOverTime;
  CMayaSpline mSurroundPanOverTime;
  rstl::vector< NAudioManager::STimelineEvent > mTimeline;
  int mPriority;
  float mDopplerFactor;
  CMayaSpline mLowPassOverTime;
  CVector3f mSpatialScale;
  NAxal::SFilterSettings mVoiceFilter;
  NAxal::SFilterSettings mAuxFilter;
  NAxal::TFallOffVector mFadeIn;
  NAxal::TFallOffVector mFadeOut;
  rstl::ncrc_ptr< NAxal::CInstanceLimit > mInstanceLimit;

  friend struct CAudioMetaSampleLayout;
};
CHECK_SIZEOF(CAudioMetaSample, 0x258);

struct CAudioMetaSampleLayout {
  CHECK_OFFSETOF(CAudioMetaSample, mDistanceCurve, 0x30);
  CHECK_OFFSETOF(CAudioMetaSample, mVolumeOverTime, 0x90);
  CHECK_OFFSETOF(CAudioMetaSample, mTimeline, 0x170);
  CHECK_OFFSETOF(CAudioMetaSample, mLowPassOverTime, 0x188);
  CHECK_OFFSETOF(CAudioMetaSample, mVoiceFilter, 0x1cc);
  CHECK_OFFSETOF(CAudioMetaSample, mFadeIn, 0x1ec);
  CHECK_OFFSETOF(CAudioMetaSample, mInstanceLimit, 0x248);
};
