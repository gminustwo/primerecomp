#include "Kyoto/Audio/CAudioSoundEffectInstance.hpp"

#include "Kyoto/Audio/CAudioBusInstance.hpp"
#include "Kyoto/Audio/CAudioMetaSample.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/CAxalHandle.hpp"
#include "Kyoto/Audio/CSoundLevelListener.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

static const float kForever = 3.4028235e+38f;

CAudioSoundEffectInstance::CAudioSoundEffectInstance()
: mAreaId(CObjectId::Invalid())
, mOwnerId(0)
, mVolume(-1.f)
, mPitchBend(0.f)
, mPitchShift(1.f)
, mPan(0.f)
, mPanBend(0.f)
, mPanTime(-1.f)
, mSurroundSend(0.f)
, mSurroundPan(0.f)
, mSurroundPanBend(0.f)
, mSurroundPanTime(-1.f)
, mMinDistance(-1.f)
, mMaxDistance(-1.f)
, mEffectsVolume(1.f)
, mTransform(CTransform4f::skIdentity)
, mVelocity(CVector3f::skZeroVector)
, mStartSampleIndex(0)
, mStartTime(0.f)
, mCenterChannelUsage(-1.f)
, mSurroundAngleMultiplier(1.f)
, mEmitterRadius(0.f)
, mGameState(NAudioManager::kGS_None)
, mVolumeCategory(NAudioManager::EVolumeCategory(0))
, mBusId(0) {}

CAudioSoundEffectInstance& CAudioSoundEffectInstance::operator=(CAudioSoundEffectInstance&& other) = default;

CAudioSoundEffectInstance::~CAudioSoundEffectInstance() {}

CAudioSoundEffectInstance::CAudioSoundEffectInstance(const CAudioHandle& handle, uchar busId)
: mHandle(handle)
, mAreaId(CObjectId::Invalid())
, mOwnerId(0)
, mVolume(-1.f)
, mPitchBend(0.f)
, mPitchShift(1.f)
, mPan(0.f)
, mPanBend(0.f)
, mPanTime(-1.f)
, mSurroundSend(0.f)
, mSurroundPan(0.f)
, mSurroundPanBend(0.f)
, mSurroundPanTime(-1.f)
, mMinDistance(-1.f)
, mMaxDistance(-1.f)
, mEffectsVolume(1.f)
, mTransform(CTransform4f::skIdentity)
, mVelocity(CVector3f::skZeroVector)
, mStartSampleIndex(0)
, mStartTime(0.f)
, mCenterChannelUsage(-1.f)
, mSurroundAngleMultiplier(1.f)
, mEmitterRadius(0.f)
, mGameState(CAudioManager::GetGameState())
, mVolumeCategory(NAudioManager::EVolumeCategory(0))
, mBusId(busId)
, mWorldRelative(false)
, mPositional(false)
, mOriented(false)
, mAttenuated(false)
, mAllowAcoustics(false)
, mObstructable(false)
, mOccludable(false)
, mContinuesThroughPlayerRespawn(false)
, mHasDistances(false)
, mPausedInternal(false)
, mPaused(false)
, mAreaMuted(false)
, mMuted(false)
, mStopping(false)
, mCounted(false) {
  mActivations.reserve(2);
}

void CAudioSoundEffectInstance::InitGameState(NAudioManager::EGameState state) {
  mGameState = state != NAudioManager::kGS_None ? state : CAudioManager::GetGameState();
}

void CAudioSoundEffectInstance::InitAreaId(const CObjectId& area, uint ownerId, float radius) {
  mAreaId = area;
  mOwnerId = ownerId;
  mEmitterRadius = radius;
}

void CAudioSoundEffectInstance::InitRoutingMode(NAudioManager::ERoutingMode mode) {
  switch (mode) {
  case NAudioManager::kRM_Unknown0:
    mWorldRelative = false;
    mPositional = false;
    mOriented = false;
    mAttenuated = false;
    mAllowAcoustics = false;
    break;
  case NAudioManager::kRM_Unknown1:
    mWorldRelative = false;
    mPositional = true;
    mOriented = false;
    mAttenuated = true;
    mAllowAcoustics = false;
    break;
  case NAudioManager::kRM_Unknown2:
    mWorldRelative = true;
    mPositional = false;
    mOriented = false;
    mAttenuated = false;
    mAllowAcoustics = true;
    break;
  case NAudioManager::kRM_Unknown3:
    mWorldRelative = true;
    mPositional = false;
    mOriented = true;
    mAttenuated = false;
    mAllowAcoustics = true;
    break;
  case NAudioManager::kRM_Unknown4:
    mWorldRelative = true;
    mPositional = true;
    mOriented = true;
    mAttenuated = true;
    mAllowAcoustics = true;
    break;
  }
}

void CAudioSoundEffectInstance::InitStartSampleIndex(int index) {
  mStartSampleIndex = index;
  mStartTime = 0.f;
}

void CAudioSoundEffectInstance::InitStartSampleTime(float time) {
  if (time > 0.f) {
    mStartSampleIndex = -1;
    mStartTime = time;
  } else {
    mStartSampleIndex = 0;
    mStartTime = 0.f;
  }
}

void CAudioSoundEffectInstance::StartSoundEffect(const CToken& sound) {
  mSoundEffect.emplace(sound);
  IncrementInstance();
  if (UseGlobalEffects()) {
    mEffectsVolume = CAudioManager::GetModifiedSoundEffectsVolume();
  }
  ActivateGob((*mSoundEffect)->GetGobs().size() - 1, 0.f);
}

void CAudioSoundEffectInstance::IncrementInstance() {
  if (!mCounted) {
    if (mSoundEffect.valid()) {
      (*mSoundEffect)->IncInstance();
    }
    mCounted = true;
  }
}

bool CAudioSoundEffectInstance::UseGlobalEffects() const {
  return mSoundEffect.valid() && (*mSoundEffect)->UsesGlobalEffects();
}

void CAudioSoundEffectInstance::ActivateGob(int gob, float duration) {
  if ((*mSoundEffect)->GetGobs()[gob].mTimed) {
    rstl::reserve_by_doubling(mTimelines, ulong(long(mTimelines.size()) + 1), 1);
    mTimelines.emplace_back(gob, duration);
  } else {
    mActivations.emplace_back(gob, duration);
  }
}

void CAudioSoundEffectInstance::RunActivationQueue() {
  const rstl::vector< CAudioSoundEffect::CGobData >& gobs = (*mSoundEffect)->GetGobs();
  while (!mActivations.empty()) {
    const STimelineActivation& activation = mActivations.front();
    const float duration = activation.mDuration;
    const CAudioSoundEffect::CGobData& gob = gobs[activation.mGob];
    const int last = gob.mAllowRepeat ? -1 : gob.GetLastChosenIndex();
    const int sampleCount = gob.mSamples.size();
    const int lastSample = last < sampleCount ? last : -1;
    const int lastGob = last < sampleCount ? -1 : last - sampleCount;
    float total = 0.f;
    for (int i = 0; i < gob.mSamples.size(); ++i) {
      if (i != lastSample) {
        total += gob.mSamples[i].GetChance();
      }
    }
    for (int i = 0; i < gob.mGobs.size(); ++i) {
      if (i != lastGob) {
        total += gobs[gob.mGobs[i].mGob].mChance;
      }
    }

    int chosen = -1;
    if (last != -1 && total == 0.f) {
      // Nothing else to choose.
      chosen = last;
      if (last < sampleCount) {
        StartSample(gob.mSamples[last], duration);
      } else {
        ActivateGob(gob.mGobs[last - sampleCount].mGob, duration);
      }
    } else {
      total *= CAudioManager::AudioRandom().Float();
      for (int i = 0; i < gob.mSamples.size(); ++i) {
        if (i != lastSample) {
          total -= gob.mSamples[i].GetChance();
          if (total < 0.f) {
            chosen = i;
            StartSample(gob.mSamples[i], duration);
            break;
          }
        }
      }
      if (chosen == -1) {
        for (int i = 0; i < gob.mGobs.size(); ++i) {
          if (i != lastGob) {
            const int other = gob.mGobs[i].mGob;
            total -= gobs[other].mChance;
            if (total < 0.f) {
              chosen = gob.mSamples.size() + i;
              ActivateGob(other, duration);
              break;
            }
          }
        }
      }
    }
    gob.SetLastChosenIndex(chosen);
    mActivations.pop_front();
  }
}

void CAudioSoundEffectInstance::StartSample(const CAudioMetaSample& sample, float duration) {
  CAxalHandle handle = mStartSampleIndex >= 0 ? sample.PlaySampleFromIndex(mStartSampleIndex, sample.IsLooped())
                                              : sample.PlaySampleFromTime(mStartTime, sample.IsLooped());
  if (handle.GetId() == -1) {
    return;
  }
  int priority = sample.GetPriority();
  if (const CAudioBusInstance* bus = CAudioManager::GetAudioBusById(mBusId)) {
    const float busPriority = bus->GetData().mPriority;
    if (busPriority >= 0.f && busPriority <= 100.f) {
      priority = 255 - int(busPriority);
    }
  }
  handle.SetPriority(priority);
  if (mWorldRelative) {
    sample.ConfigureHandleForWorldMix(handle, mPositional, mOriented);
  } else {
    sample.ConfigureHandleForMasterMix(handle, mPositional);
  }
  handle.SetTransform(mTransform);

  const rstl::ncrc_ptr< CAudioMetaSampleInstance > instance = rstl::allocate_ncrc_ptr< CAudioMetaSampleInstance >(
      TAllocator(), handle, sample, this, duration, uint(mStartSampleIndex), mBusId);
  if (mStartTime > 0.f) {
    instance->SetPositionInSeconds(mStartTime);
  }
  rstl::reserve_by_doubling(mSamples, ulong(long(mSamples.size()) + 1), 1);
  mSamples.push_back(instance);
  if (mHasDistances) {
    instance->Set3DMinMaxDistance(mMinDistance, mMaxDistance,
                                  mDistanceCurve.valid() ? *mDistanceCurve : instance->GetDefault3DDistanceCurve());
  } else {
    instance->Set3DMinMaxDistance(instance->GetDefault3DMinDistance(), instance->GetDefault3DMaxDistance(),
                                  instance->GetDefault3DDistanceCurve());
  }
  if (mVoiceFilter.mType != NAxal::kFT_None) {
    instance->SetVoiceFilter(mVoiceFilter);
  }
  instance->AllowAcoustics(mAllowAcoustics && sample.AllowsAcoustics());
  if (mWantedFactors.mChanged) {
    if (IsObstructable()) {
      instance->SetObstructionFactor(mWantedFactors.mObstruction);
    }
    if (IsOccludable()) {
      instance->SetOcclusionFactor(mWantedFactors.mOcclusion);
    }
  }
  mMoved = true;
  if (mSoundEffect.valid()) {
    CAudioManager::TryRequestSubtitle(mSoundEffect->GetObjectTag().GetId(), GetMaxDuration());
  }
}

void CAudioSoundEffectInstance::AddLingeringEvent(const CAudioSoundEffectEvent& event) {
  rstl::reserve_by_doubling(mLingeringEvents, ulong(long(mLingeringEvents.size()) + 1), 1);
  mLingeringEvents.push_back(event);
}

bool CAudioSoundEffectInstance::RemoveLingeringEvent(const CAudioSoundEffectEvent& event) {
  const auto at = rstl::find(mLingeringEvents.begin(), mLingeringEvents.end(), event);
  if (at == mLingeringEvents.end()) {
    return false;
  }
  mLingeringEvents.erase(at);
  return true;
}

bool CAudioSoundEffectInstance::IsObstructable() const { return mPositional && mObstructable; }

bool CAudioSoundEffectInstance::IsOccludable() const { return mOccludable && mAreaId != CObjectId::Invalid(); }

float CAudioSoundEffectInstance::GetMaxDuration() const { return (*mSoundEffect)->GetMaxDuration(); }

void CAudioSoundEffectInstance::EmitLingeringEvents() {
  for (const CAudioSoundEffectEvent& event : mLingeringEvents) {
    CAudioManager::EmitSoundEffectEvent(event, CAudioManager::kSEE_LingeringEnded, *this);
  }
  mLingeringEvents.clear();
}

void CAudioSoundEffectInstance::ReleaseSoundEffect() {
  EmitLingeringEvents();
  mTimelines.clear();
  rstl::deque< STimelineActivation, TAllocator >().swap(mActivations);
  if (mSoundEffect.valid()) {
    DecrementInstance();
    mSoundEffect.clear();
  }
  if (mHandle.IsValid()) {
    const CAudioHandle handle = mHandle;
    mHandle.SetNull();
    CAudioManager::ReleaseAudioHandle(handle);
  }
}

void CAudioSoundEffectInstance::DecrementInstance() {
  if (mCounted) {
    if (mSoundEffect.valid()) {
      (*mSoundEffect)->DecInstance();
    }
    mCounted = false;
  }
}

bool CAudioSoundEffectInstance::IsAllocated() const { return mSoundEffect.valid() && mHandle.IsValid(); }

// Whether some of them are still to come or go on.
// Kept whole, as in the game, so that it can be compared on its own.
[[gnu::noinline, gnu::used]] static bool UpdateEvents(CAudioSoundEffectInstance* instance,
                         const CAudioSoundEffectInstance::STimelineActivation& activation,
                         const rstl::vector< CAudioSoundEffect::CEventData >& events) {
  bool active = false;
  for (const CAudioSoundEffect::CEventData& data : events) {
    for (const NAudioManager::STimelineEvent& event : data.mTimeline) {
      if (activation.mTime <= event.mTime) {
        active = true;
      } else if (activation.mPreviousTime <= event.mTime) {
        CAudioManager::EmitSoundEffectEvent(data.mEvent, CAudioManager::kSEE_Started, *instance);
        if (event.mDuration > 0.f) {
          active = true;
        }
        if (event.mDuration > 0.f || event.mDuration < 0.f) {
          CAudioManager::EmitSoundEffectEvent(data.mEvent, CAudioManager::kSEE_LingeringStarted, *instance);
          instance->AddLingeringEvent(data.mEvent);
        }
      } else {
        const float left = activation.mDuration == 0.f ? kForever : activation.mDuration - activation.mTime;
        const float end = event.mTime + CMath::FastMin(event.mDuration, left);
        if (activation.mTime < end) {
          active = true;
        } else if (event.mDuration > 0.f && activation.mPreviousTime < end) {
          instance->RemoveLingeringEvent(data.mEvent);
          CAudioManager::EmitSoundEffectEvent(data.mEvent, CAudioManager::kSEE_LingeringEnded, *instance);
        }
      }
    }
  }
  return active;
}

void CAudioSoundEffectInstance::UpdateTimelines(float dt) {
  const rstl::vector< CAudioSoundEffect::CGobData >& gobs = (*mSoundEffect)->GetGobs();
  for (int i = 0; i < mTimelines.size();) {
    mTimelines[i].mPreviousTime = mTimelines[i].mTime;
    mTimelines[i].mTime += dt;
    const STimelineActivation activation = mTimelines[i];
    const CAudioSoundEffect::CGobData& gob = gobs[activation.mGob];
    bool active = false;
    if (activation.mDuration > 0.f && activation.mTime >= activation.mDuration) {
      UpdateEvents(this, activation, gob.mEvents);
    } else {
      const float left = activation.mDuration == 0.f ? kForever : activation.mDuration - activation.mTime;
      for (const CAudioSoundEffect::CGobRefData& ref : gob.mGobs) {
        for (const NAudioManager::STimelineEvent& event : ref.mTimeline) {
          if (activation.mTime <= event.mTime) {
            active = true;
          } else if (activation.mPreviousTime <= event.mTime) {
            const int other = ref.mGob;
            if (CAudioManager::AudioRandom().Float() < gobs[other].mChance) {
              ActivateGob(other, CMath::FastMin(event.mDuration, left));
            }
          }
        }
      }
      for (const CAudioMetaSample& sample : gob.mSamples) {
        for (const NAudioManager::STimelineEvent& event : sample.GetTimeline()) {
          if (activation.mTime <= event.mTime) {
            active = true;
          } else if (activation.mPreviousTime <= event.mTime) {
            if (CAudioManager::AudioRandom().Float() < sample.GetChance()) {
              StartSample(sample, CMath::FastMin(event.mDuration, left));
            }
          }
        }
      }
      if (UpdateEvents(this, activation, gob.mEvents)) {
        active = true;
      }
    }
    if (active) {
      ++i;
    } else {
      mTimelines.erase(mTimelines.begin() + i, mTimelines.begin() + i + 1);
    }
  }
}

void CAudioSoundEffectInstance::Update(CAxalSystem& system, CAudioBusHierarchyInstance* buses, float dt) {
  if (!mSoundEffect.valid()) {
    return;
  }
  if (!mHandle.IsValid()) {
    ReleaseSoundEffect();
    return;
  }
  if (!IsPaused()) {
    if (!mStopping) {
      UpdateTimelines(dt);
      RunActivationQueue();
    }
    if (!mSamples.empty()) {
      float level = 0.f;
      for (auto it = mSamples.begin(); it != mSamples.end();) {
        if ((*it)->IsPlaying()) {
          (*it)->Update(system, buses, dt);
          level += (*it)->GetPlaybackSoundLevel();
          ++it;
        } else {
          it = mSamples.erase(it, it + 1);
        }
      }
      if (level > 0.f && mBusId != 0) {
        CAudioManager::mSoundLevelListener.UpdateLevel(mBusId, level);
      }
    }
  }
  if (mSoundEffect.valid() && mSamples.empty() && (mTimelines.empty() || mStopping)) {
    ReleaseSoundEffect();
  }
  mMoved = false;
}

void CAudioSoundEffectInstance::Stop() {
  if ((*mSoundEffect)->EndsEventsWhenStopped()) {
    EmitLingeringEvents();
  }
  if (IsPaused()) {
    ForceAllStopNoFadeout();
    return;
  }
  if (!mStopping) {
    mStopping = true;
    DecrementInstance();
    for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
      sample->Stop();
    }
  }
}

void CAudioSoundEffectInstance::ForceAllStopNoFadeout() {
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->ForceStop();
  }
  mSamples.clear();
  ReleaseSoundEffect();
}

void CAudioSoundEffectInstance::StopNoFadeOut() {
  if (IsPaused()) {
    ForceAllStopNoFadeout();
    return;
  }
  if (!mStopping) {
    mStopping = true;
    DecrementInstance();
    for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
      sample->ForceStop();
    }
  }
}

void CAudioSoundEffectInstance::SetDistanceAttenuation(bool attenuated) { mAttenuated = attenuated; }

void CAudioSoundEffectInstance::SetTransformVelocity(const CTransform4f& xf, const CVector3f& velocity) {
  mTransform = xf;
  mVelocity = velocity;
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->SetTransformVelocity(xf, velocity);
  }
}

void CAudioSoundEffectInstance::SetFadeOutTime(float time, float curve) {
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->SetFadeOutTime(time, curve);
  }
}

void CAudioSoundEffectInstance::SetFadeInTime(float time, float curve) {
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->SetFadeInTime(time, curve);
  }
}

void CAudioSoundEffectInstance::SetPositionInSeconds(float time) {
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->SetPositionInSeconds(time);
  }
}

bool CAudioSoundEffectInstance::IsLooped() const { return mSoundEffect.valid() && (*mSoundEffect)->IsLooped(); }

bool CAudioSoundEffectInstance::IsStreaming() const {
  if (mSamples.empty()) {
    for (const CAudioSoundEffect::CGobData& gob : (*mSoundEffect)->GetGobs()) {
      for (const CAudioMetaSample& sample : gob.mSamples) {
        if (sample.HasStreamedSampleData()) {
          return true;
        }
      }
    }
  } else {
    for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
      if (sample->IsStreaming()) {
        return true;
      }
    }
  }
  return false;
}

bool CAudioSoundEffectInstance::IsVocal() const { return mSoundEffect.valid() && (*mSoundEffect)->IsVocal(); }

float CAudioSoundEffectInstance::GetVocalPriority() const {
  return mSoundEffect.valid() ? (*mSoundEffect)->GetPriority() : 0.f;
}

const CObjectId& CAudioSoundEffectInstance::GetSoundAreaId() const { return mAreaId; }

float CAudioSoundEffectInstance::GetObstructionScale() const {
  return mSoundEffect.valid() ? (*mSoundEffect)->GetObstructionScale() : 1.f;
}

float CAudioSoundEffectInstance::GetOcclusionScale() const {
  return mSoundEffect.valid() ? (*mSoundEffect)->GetOcclusionScale() : 1.f;
}

const CObjectId& CAudioSoundEffectInstance::GetSampleAreaId() const {
  if (!mSamples.empty() && mSamples[0].get() != nullptr) {
    return mSamples[0]->GetSampleAreaId();
  }
  if (mSoundEffect.valid()) {
    return (*mSoundEffect)->GetObjectTag().GetRequester();
  }
  return CObjectId::Invalid();
}

void CAudioSoundEffectInstance::SetPaused(bool paused) {
  mPaused = paused;
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->SetPaused(IsPaused());
  }
}

void CAudioSoundEffectInstance::SetPausedInternal(bool paused) {
  mPausedInternal = paused;
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->SetPaused(IsPaused());
  }
}

void CAudioSoundEffectInstance::Set3DMinMaxDistance(float min, float max) {
  if (!mAttenuated) {
    return;
  }
  mMinDistance = min;
  mMaxDistance = max;
  mDistanceCurve.clear();
  if (max > 0.00001f) {
    mHasDistances = true;
    for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
      sample->Set3DMinMaxDistance(min, max);
    }
  } else {
    mHasDistances = false;
    for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
      sample->Set3DMinMaxDistance(sample->GetDefault3DMinDistance(), sample->GetDefault3DMaxDistance(),
                                  sample->GetDefault3DDistanceCurve());
    }
  }
}

void CAudioSoundEffectInstance::Set3DMinMaxDistance(float min, float max, float curve) {
  if (!mAttenuated) {
    return;
  }
  mMinDistance = min;
  mMaxDistance = max;
  mDistanceCurve = curve;
  if (max > 0.00001f) {
    mHasDistances = true;
    for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
      sample->Set3DMinMaxDistance(min, max, curve);
    }
  } else {
    mHasDistances = false;
    for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
      sample->Set3DMinMaxDistance(sample->GetDefault3DMinDistance(), sample->GetDefault3DMaxDistance(),
                                  sample->GetDefault3DDistanceCurve());
    }
  }
}

const rstl::string& CAudioSoundEffectInstance::GetSoundName() const {
  if (mSoundEffect.valid()) {
    return (*mSoundEffect)->GetName();
  }
  static const rstl::string skUnknown(rstl::string_l("unknown"));
  return skUnknown;
}

int CAudioSoundEffectInstance::GetSoundPriority() const {
  return !mSamples.empty() && mSamples[0].get() != nullptr ? mSamples[0]->GetSamplePriority() : 0;
}

float CAudioSoundEffectInstance::GetDynamicPriority() const {
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    if (sample->IsPlaying()) {
      return sample->GetDynamicPriority();
    }
  }
  return 0.f;
}

float CAudioSoundEffectInstance::GetMaxAudibilityValue() const {
  float result = 0.f;
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    result = rstl::max_val(sample->GetAudibility(), result);
  }
  return result;
}

CVector2f CAudioSoundEffectInstance::GetMinMaxDistance() const {
  if (mHasDistances) {
    return CVector2f(mMinDistance, mMaxDistance);
  }
  float max = 0.f;
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    max = CMath::FastMax(max, sample->GetMetaSample()->GetMaxDistance());
  }
  float min = max;
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    min = CMath::FastMin(min, sample->GetMetaSample()->GetMinDistance());
  }
  return CVector2f(min, max);
}

float CAudioSoundEffectInstance::ComputePan(const CMayaSpline& overTime, float time) const {
  const float pan = overTime.EvaluateAt(mPanTime < 0.f ? time : mPanTime, nullptr) + mPan + mPanBend;
  return CMath::FastMin(CMath::FastMax(-1.f, pan), 1.f);
}

float CAudioSoundEffectInstance::ComputeSurroundPan(const CMayaSpline& overTime, float time) const {
  const float pan =
      overTime.EvaluateAt(mSurroundPanTime < 0.f ? time : mSurroundPanTime, nullptr) + mSurroundPan + mSurroundPanBend;
  return CMath::FastMin(CMath::FastMax(-1.f, pan), 1.f);
}

void CAudioSoundEffectInstance::SetMuted(bool muted) { mMuted = muted; }

void CAudioSoundEffectInstance::SetAreaMuted(bool muted) { mAreaMuted = muted; }

bool CAudioSoundEffectInstance::HasVirtualSounds() const {
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    if (sample->IsVirtual()) {
      return true;
    }
  }
  return false;
}

bool CAudioSoundEffectInstance::AllSoundsVirtual() const {
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    if (!sample->IsVirtual()) {
      return false;
    }
  }
  return true;
}

bool CAudioSoundEffectInstance::IsAudible() const {
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    if (!sample->IsVirtual()) {
      return true;
    }
  }
  return false;
}

bool CAudioSoundEffectInstance::HasPendingActivations() const {
  if (!mTimelines.empty() || !mActivations.empty()) {
    return true;
  }
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    if (sample->IsDelayed()) {
      return true;
    }
  }
  return false;
}

void CAudioSoundEffectInstance::SetVoiceFilter(const NAxal::SFilterSettings& filter) {
  mVoiceFilter = filter;
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->SetVoiceFilter(filter);
  }
}

void CAudioSoundEffectInstance::SetVolumeCategory(NAudioManager::EVolumeCategory category) {
  mVolumeCategory = category;
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->SetVolumeCategory(category);
  }
}

rstl::single_ptr< ISlot > CAudioSoundEffectInstance::ConnectToRetronome(FRetronomeCallback callback, float offset,
                                                                        ulong events) {
  rstl::single_ptr< ISlot > slot;
  if (!mSamples.empty()) {
    slot = mSamples[0]->ConnectToRetronome(callback, offset, events);
  }
  return slot;
}

float CAudioSoundEffectInstance::GetRetronomeTime() const {
  return !mSamples.empty() ? mSamples[0]->GetRetronomeTime() : 0.f;
}

float CAudioSoundEffectInstance::GetRemainingTime() const {
  float result = 0.f;
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    result = rstl::max_val(sample->GetRemainingTime(), result);
  }
  return result;
}

void CAudioSoundEffectInstance::MakeRetronomeMusicForChannel(int channel) {
  if (!mSamples.empty()) {
    mSamples[0]->MakeRetronomeMusicForChannel(channel);
  }
}

void CAudioSoundEffectInstance::AdjustSurroundAngleMultiplier(float factor) { mSurroundAngleMultiplier *= factor; }

void CAudioSoundEffectInstance::SetSpatialUserFactor(uint factor, float value) {
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->SetSpatialUserFactor(factor, value);
  }
}

// From one value to the other one, which takes the time from 0 to 1.
static inline float StepTowards(float from, float to, float time, float dt) {
  if (time > 1.1920929e-07f) {
    const float step = dt / time;
    if (!(__builtin_fabsf(step) < 0.00001f)) {
      if (from < to) {
        const float next = step + from;
        return next > to ? to : next;
      }
      const float next = from - step;
      return next < to ? to : next;
    }
  }
  return to;
}

void CAudioSoundEffectInstance::ApplyEnvironmentalFactors(float occlusionTime, float obstructionTime, float dt) {
  if (!mWantedFactors.mChanged) {
    return;
  }
  if (!mWantedFactors.mUsed) {
    mWantedFactors.mUsed = true;
    mFactors = mWantedFactors;
  } else {
    ApplyOcclusionFactor(occlusionTime, dt);
    ApplyObstructionFactor(obstructionTime, dt);
  }
  for (const rstl::ncrc_ptr< CAudioMetaSampleInstance >& sample : mSamples) {
    sample->SetOcclusionFactor(mFactors.mOcclusion);
    sample->SetObstructionFactor(mFactors.mObstruction);
  }
}

void CAudioSoundEffectInstance::ApplyOcclusionFactor(float time, float dt) {
  if (mFactors.mOcclusion != mWantedFactors.mOcclusion) {
    mFactors.mOcclusion = StepTowards(mFactors.mOcclusion, mWantedFactors.mOcclusion, time, dt);
    mFactors.mChanged = true;
  }
}

void CAudioSoundEffectInstance::ApplyObstructionFactor(float time, float dt) {
  if (mFactors.mObstruction != mWantedFactors.mObstruction) {
    mFactors.mObstruction = StepTowards(mFactors.mObstruction, mWantedFactors.mObstruction, time, dt);
    mFactors.mChanged = true;
  }
}

bool CAudioSoundEffectInstance::IsPlayingObjectId(const CObjectId& id) const {
  return mSoundEffect.valid() && mSoundEffect->GetObjectTag().GetId() == id;
}
