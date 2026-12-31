#include "Kyoto/Audio/CAudioSoundEffect.hpp"

#include "Kyoto/Audio/CAudioSoundEffectInstance.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

CAudioSoundEffect::CAudioSoundEffect(CInputStream& in, IObjectStore& store, const CObjectTag& tag)
: x0_(0)
, x4_(0)
, mVocalPriority(0.f)
, mObstructionScale(1.f)
, mOcclusionScale(1.f)
, mBusHierarchyId(CObjectId::Invalid())
, mBusId(0)
, mTag(tag)
, mStoreId(store.GetStoreId())
, mInstanceCount(0) {
  mName = rstl::string(in);
  x0_ = in.ReadUint32();
  FinishConstructing(in, store, tag);
}

void CAudioSoundEffect::FinishConstructing(CInputStream& in, IObjectStore& store, const CObjectTag&) {
  mVocalPriority = in.ReadReal32();
  const uint flags = in.ReadUint32();
  mLooped = (flags & (1 << 0)) != 0;
  mVocal = (flags & (1 << 1)) != 0;
  mOccludable = (flags & (1 << 2)) != 0;
  mUsesGlobalEffects = (flags & (1 << 3)) != 0;
  mObstructable = (flags & (1 << 4)) != 0;
  mLimited = (flags & (1 << 5)) != 0;
  mStopsOldest = (flags & (1 << 6)) != 0;
  mEndsEventsWhenStopped = (flags & (1 << 7)) != 0;
  if (mLimited) {
    const signed char max = in.ReadInt8();
    mMaxInstances = max > 1 ? max : 1;
  } else {
    mMaxInstances = 0x7fffffff;
  }
  if (mOccludable) {
    mOcclusionScale = in.ReadReal32();
  }
  if (mObstructable) {
    mObstructionScale = in.ReadReal32();
  }
  mBusId = in.ReadUint8();
  if (mBusId != 0) {
    mBusHierarchyId = CObjectId(in);
  }
  const int count = in.ReadInt32();
  mGobs.reserve(ulong(long(count)));
  for (int i = 0; i < count; ++i) {
    mGobs.emplace_back(in, store, *this);
  }
}

CAudioSoundEffect::CAudioSoundEffect(CAudioSoundEffect&& other) = default;

CAudioSoundEffect& CAudioSoundEffect::operator=(CAudioSoundEffect&& other) = default;

bool CAudioSoundEffect::TryCacheDependencies() const {
  for (const CGobData& gob : mGobs) {
    if (!gob.TryCacheDependencies()) {
      return false;
    }
  }
  return true;
}

bool CAudioSoundEffect::CGobData::TryCacheDependencies() const {
  for (const CAudioMetaSample& sample : mSamples) {
    if (!sample.TryCacheDependencies()) {
      return false;
    }
  }
  return true;
}

CAudioSoundEffect::CEventData::CEventData(CInputStream& in, const CAudioSoundEffect& sound)
: mEvent(in, sound.mTag.GetId()), mTimeline(in) {}

CAudioSoundEffect::CEventData::~CEventData() {}

CAudioSoundEffect::CGobRefData::CGobRefData(CInputStream& in) : mGob(in.ReadInt32()), mTimeline(in) {}

CAudioSoundEffect::CGobData::CGobData(bool timed, bool allowRepeat, float chance)
: mTimed(timed)
, mAllowRepeat(allowRepeat)
, mChance(chance)
, mLastChosen(-1)
, mPlaybackSet(CAudioManager::GetPlaybackSet()) {}

CAudioSoundEffect::CGobData::CGobData(CInputStream& in, IObjectStore& store, const CAudioSoundEffect& sound)
: mTimed(in.ReadBool())
, mAllowRepeat(in.ReadBool())
, mChance(in.ReadReal32())
, mLastChosen(-1)
, mPlaybackSet(CAudioManager::GetPlaybackSet()) {
  const uint sampleCount = in.ReadUint32();
  mSamples.reserve(sampleCount);
  for (uint i = 0; i < sampleCount; ++i) {
    mSamples.emplace_back(in, store, sound.mTag.GetRequester());
  }
  const uint gobCount = in.ReadUint32();
  mGobs.reserve(gobCount);
  for (uint i = 0; i < gobCount; ++i) {
    mGobs.emplace_back(in);
  }
  if (mTimed) {
    const uint eventCount = in.ReadUint32();
    mEvents.reserve(eventCount);
    for (uint i = 0; i < eventCount; ++i) {
      mEvents.emplace_back(in, sound);
    }
  }
}

CAudioSoundEffect::CGobData::CGobData(CGobData&& other) = default;

CAudioSoundEffect::CGobData& CAudioSoundEffect::CGobData::operator=(CGobData&& other) = default;

int CAudioSoundEffect::CGobData::GetLastChosenIndex() const {
  if (mPlaybackSet != CAudioManager::GetPlaybackSet()) {
    mPlaybackSet = CAudioManager::GetPlaybackSet();
    mLastChosen = -1;
  }
  return mLastChosen;
}

void CAudioSoundEffect::CGobData::SetLastChosenIndex(int index) const {
  mPlaybackSet = CAudioManager::GetPlaybackSet();
  mLastChosen = index;
}

CAudioHandle CAudioSoundEffect::AllocateAudioHandle() const {
  if (mGobs.empty() || CAudioManager::AudioRandom().Float() > mGobs.back().mChance) {
    return CAudioHandle::NullHandle();
  }
  return AllocateAudioHandleIgnoreChance();
}

CAudioHandle CAudioSoundEffect::AllocateAudioHandleIgnoreChance() const {
  if (mLimited && mInstanceCount >= mMaxInstances) {
    CAudioSoundEffectInstance* playing =
        mStopsOldest ? CAudioManager::FindPlayingAudioSoundEffectInstance(*this) : nullptr;
    if (playing == nullptr) {
      return CAudioHandle::NullHandle();
    }
    playing->Stop();
  }
  return AllocateAudioHandleIgnoreChanceAndInstances();
}

CAudioHandle CAudioSoundEffect::AllocateAudioHandleIgnoreChanceAndInstances() const {
  return CAudioManager::AllocateSoundEffectInstance(mBusId);
}

CAudioHandle CAudioSoundEffect::Play(const NAudioManager::SSoundParameters& parms) const {
  const CAudioHandle handle = parms.mAlways ? AllocateAudioHandleIgnoreChance() : AllocateAudioHandle();
  if (!handle.IsValid()) {
    return handle;
  }
  CAudioSoundEffectInstance* instance = CAudioManager::AudioSoundEffectInstance(handle);
  if (instance == nullptr) {
    return handle;
  }
  rstl::optional_object< CToken > token = CStoreManager::GetObj(mStoreId, mTag);
  const CObjectId area = parms.mAreaAssetId != CObjectId::Invalid() ? parms.mAreaAssetId : mTag.GetRequester();
  instance->InitAreaId(area, parms.mOwnerId, parms.x40_);
  instance->InitPitchShift(parms.x28_);
  instance->InitPitchBend(parms.x2c_);
  instance->InitVolume(parms.x24_);
  if (parms.mStartSampleIndex != -1) {
    instance->InitStartSampleIndex(parms.mStartSampleIndex);
  } else {
    instance->InitStartSampleTime(parms.mStartTime);
  }
  instance->InitRoutingMode(parms.mRoutingMode);
  instance->SetTransformVelocity(parms.mTransform, CVector3f::skZeroVector);
  instance->InitPan(parms.x30_);
  instance->InitSurroundPan(parms.x34_);
  instance->AdjustSurroundAngleMultiplier(parms.mSurroundAngleMultiplier);
  instance->InitSurroundSend(parms.x3c_);
  instance->InitObstructable(instance->IsInWorld() && (parms.x74_ == 1 || (parms.x74_ != 2 && mObstructable)));
  instance->InitOccludable(parms.x78_ == 1 || (parms.x78_ != 2 && mOccludable));
  instance->StartSoundEffect(*token);
  return handle;
}

CAudioHandle CAudioSoundEffect::Play2dSound() const {
  static const NAudioManager::SSoundParameters skParameters;
  return Play(skParameters);
}

void CAudioSoundEffect::IncInstance() const { ++mInstanceCount; }

void CAudioSoundEffect::DecInstance() const { mInstanceCount = mInstanceCount > 0 ? mInstanceCount - 1 : 0; }

uint CAudioSoundEffect::ResType() { return 'CAUD'; }
