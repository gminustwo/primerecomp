#include "Kyoto/Audio/CAudioMetaSample.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSample.hpp"
#include "Kyoto/Audio/CAudioSampleTokenProvider.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/CAxalVoice.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/tracked_allocator.hpp"

typedef rstl::tracked_allocator< IAllocator::ECategory(13), IAllocator::kHI_None, 8 > TAudioAllocator;

static inline CObjectTag GetSampleTag(const IObjectStore& store, const CObjectId& id, const CObjectId& requester) {
  uint type = store.GetFactory()->GetTypeById(id);
  if (type == '----') {
    type = 'CSMP';
  }
  return CObjectTag(type, id, requester, nullptr);
}

CAudioMetaSample::CAudioMetaSample(CInputStream& in, IObjectStore& store, const CObjectId& requester)
: mSampleId(in)
, mRequesterId(requester)
, mSample(store.GetObj(GetSampleTag(store, mSampleId, mRequesterId)))
, mDistanceCurve(in.ReadReal32())
, mMaxInstances(in.ReadInt32())
, mInstanceCount(0)
, mMinDistance(in.ReadReal32())
, mMaxDistance(in.ReadReal32())
, mVolume(in.ReadReal32())
, mRandomVolume(in.ReadReal32())
, mFadeInTime(in.ReadReal32())
, mFadeInCurve(in.ReadReal32())
, mFadeOutTime(in.ReadReal32())
, mFadeOutCurve(in.ReadReal32())
, mPitch(in.ReadInt32())
, mRandomPitch(in.ReadInt32())
, mPitchBendRange(in.ReadInt32())
, mStartTime(in.ReadInt32())
, mRandomStartTime(in.ReadInt32())
, mChance(in.ReadReal32())
, mDelayTime(in.ReadReal32())
, mRandomDelayTime(in.ReadReal32())
, x80_(in.ReadUint32())
, mCenterChannelUsage(in.ReadReal32())
, mSendLevel(in.ReadReal32())
, mDoppler(in.ReadBool())
, mLooped(in.ReadBool())
, x8c_2_(in.ReadBool())
, mAllowAcoustics(in.ReadBool())
, mStopOldest(in.ReadBool())
, mVolumeOverTime(in, nullptr)
, mPitchOverTime(in, nullptr)
, mPanOverTime(in, nullptr)
, mSurroundPanOverTime(in, nullptr)
, mTimeline(in)
, mPriority(in.ReadInt32())
, mDopplerFactor(in.ReadReal32())
, mLowPassOverTime(in, nullptr)
, mSpatialScale(in)
, mVoiceFilter(in)
, mAuxFilter(in)
, mFadeIn(NAxal::CalculateFadeInVector(mFadeInTime, mFadeInCurve))
, mFadeOut(NAxal::CalculateFadeOutVector(mFadeOutTime, mFadeOutCurve)) {
  mLowPassOverTime.SetClampMode(CMayaSpline::EClampMode(1));
  mLowPassOverTime.SetAmplitudeRange(0.f, float(NAxal::GetSampleRate()));
  if (mSurroundPanOverTime.GetKnotCount() == 0) {
    mSurroundPanOverTime = CMayaSpline::BuildConstantSpline(1.f);
  }
  if (mMaxInstances != 0 && !mStopOldest) {
    mInstanceLimit = rstl::allocate_ncrc_ptr< NAxal::CInstanceLimit >(TAudioAllocator(), mMaxInstances);
  }
  mSample.Lock();
  if (HasLowPassData()) {
    if (mVoiceFilter.mType == NAxal::kFT_None) {
      const uint frequency = GetLowPassFrequency(0.f);
      if (frequency != uint(-1)) {
        mVoiceFilter = NAxal::SFilterSettings(NAxal::kFT_LowPassOnePole, frequency, 0.f, 0.f);
      } else {
        mVoiceFilter = NAxal::SFilterSettings();
      }
    } else {
      mLowPassOverTime = CMayaSpline();
    }
  }
}

bool CAudioMetaSample::HasLowPassData() const { return mLowPassOverTime.GetKnotCount() != 0; }

uint CAudioMetaSample::GetLowPassFrequency(float time) const {
  return int(mLowPassOverTime.EvaluateAt(time, nullptr));
}

CAudioMetaSample::CAudioMetaSample(CAudioMetaSample&& other) = default;

CAudioMetaSample& CAudioMetaSample::operator=(CAudioMetaSample&& other) = default;

CAudioMetaSample::~CAudioMetaSample() {}

bool CAudioMetaSample::TryCacheDependencies() const { return mSample.HasLoaded(); }

CAxalHandle CAudioMetaSample::PlaySampleFromTime(float time, bool loop) const {
  CAxalSystem* system = CAudioManager::mpAxalSystem;
  CAxalHandle handle;
  if (system == nullptr) {
    return handle;
  }
  const bool limited = loop && mInstanceLimit;
  if (!limited && !AccommodateNewInstance()) {
    return handle;
  }
  rstl::single_ptr< ISampleDataProvider > provider = CreateTokenSampleProvider(mSample);
  handle = system->PlaySoundFX(rstl::move(provider), time, loop);
  if (limited) {
    handle.SetInstanceLimit(mInstanceLimit);
  }
  return handle;
}

bool CAudioMetaSample::AccommodateNewInstance() const {
  if (mMaxInstances != 0 && mInstanceCount >= mMaxInstances) {
    if (!mStopOldest) {
      return false;
    }
    CAudioManager::StopOldestMetaSample(this);
  }
  return true;
}

CAxalHandle CAudioMetaSample::PlaySampleFromIndex(uint index, bool loop) const {
  CAxalSystem* system = CAudioManager::mpAxalSystem;
  CAxalHandle handle;
  if (system == nullptr) {
    return handle;
  }
  const bool limited = loop && mInstanceLimit;
  if (!limited && !AccommodateNewInstance()) {
    return handle;
  }
  rstl::single_ptr< ISampleDataProvider > provider = CreateTokenSampleProvider(mSample);
  const float time = provider->GetTimeOfSample(index);
  handle = system->PlaySoundFX(rstl::move(provider), time, loop);
  if (limited) {
    handle.SetInstanceLimit(mInstanceLimit);
  }
  return handle;
}

void CAudioMetaSample::ConfigureHandleForMasterMix(CAxalHandle& handle, bool positional) const {
  if (CAxalVoice* voice = handle.AxalVoice()) {
    voice->SetPaused(true, voice->mPausedBySystem);
    voice->mSpatial = false;
    voice->mPositional = positional;
    voice->mHeadRelative = false;
  }
}

void CAudioMetaSample::ConfigureHandleForWorldMix(CAxalHandle& handle, bool positional, bool headRelative) const {
  if (CAxalVoice* voice = handle.AxalVoice()) {
    voice->mSpatial = true;
    voice->mPositional = positional;
    voice->mHeadRelative = headRelative;
    voice->SetPaused(true, voice->mPausedBySystem);
  }
}

float CAudioMetaSample::GetVolume_Scale(float time) const {
  return mVolumeOverTime.GetKnotCount() != 0 ? mVolumeOverTime.EvaluateAt(time, nullptr) : 1.f;
}

void CAudioMetaSample::IncInstance() const { ++mInstanceCount; }

void CAudioMetaSample::DecInstance() const {
  if (mInstanceCount > 0) {
    --mInstanceCount;
  }
}

int CAudioMetaSample::CalculateRandomPitch(CRandom16& random) const {
  return random.RangeI(mPitch - mRandomPitch, mPitch + mRandomPitch);
}

uint CAudioMetaSample::CalculateRandomStartTime(CRandom16& random) const {
  return uint(random.RangeI(0, mRandomStartTime)) + uint(mStartTime);
}

float CAudioMetaSample::CalculateRandomVolumeScale(CRandom16& random) const {
  return mVolume * NAxal::ConvertDbToScale(random.RangeF(-mRandomVolume, mRandomVolume));
}

float CAudioMetaSample::CalculateRandomDelayTime(CRandom16& random) const {
  return mDelayTime + random.Float() * mRandomDelayTime;
}

NAxal::SFilterSettings CAudioMetaSample::GetVoiceFilter(float time) const {
  NAxal::SFilterSettings filter = mVoiceFilter;
  if (HasLowPassData()) {
    filter.mFrequency = GetLowPassFrequency(time);
  }
  return filter;
}

NAxal::SFilterSettings CAudioMetaSample::GetAuxFilter(float) const { return mAuxFilter; }

float CAudioMetaSample::EvaluateFadeInTime(float time) const {
  return NAxal::EvaluateFallOffVectorTime(mFadeIn, time);
}

float CAudioMetaSample::EvaluateFadeOutTime(float time) const {
  return NAxal::EvaluateFallOffVectorTime(mFadeOut, time);
}

bool CAudioMetaSample::HasStreamedSampleData() const {
  if (!mSample.HasLoaded()) {
    return false;
  }
  const TLockedToken< CAudioSample > sample(mSample);
  return sample->GetIsStreamed();
}

float CAudioMetaSample::GetMaxDuration() const {
  float sampleDuration = 0.f;
  if (mSample.HasLoaded()) {
    const TLockedToken< CAudioSample > sample(mSample);
    sampleDuration = sample->GetDuration();
  }
  float result = sampleDuration;
  if (!mTimeline.empty()) {
    result = 0.f;
    for (const NAudioManager::STimelineEvent& event : mTimeline) {
      const float duration = event.mDuration > 0.f ? event.mDuration + mFadeOutTime : sampleDuration;
      result = rstl::max_val(duration + event.mTime, result);
    }
  }
  const uint latestStart = uint(mStartTime) + uint(mRandomStartTime);
  if (latestStart != 0) {
    result += float(latestStart) * 0.001f;
  }
  return result;
}

NAudioManager::STimelineEvent::STimelineEvent(CInputStream& in)
: mTime(in.ReadReal32()), mDuration(in.ReadReal32()) {}
