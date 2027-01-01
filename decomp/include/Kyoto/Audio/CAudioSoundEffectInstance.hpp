#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioMetaSampleInstance.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/CAudioSoundEffectEvent.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/deque.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAudioBusHierarchyInstance;
class CAxalSystem;
class CMayaSpline;

// A sound effect that plays. The names of the fields are guesses.
class CAudioSoundEffectInstance {
public:
  typedef rstl::tracked_allocator< IAllocator::ECategory(13), IAllocator::kHI_None, 8 > TAllocator;

  // A group that was started.
  struct STimelineActivation {
    inline STimelineActivation(int gob, float duration)
    : mGob(gob), mDuration(duration), mTime(0.f), mPreviousTime(0.f) {}

    int mGob;
    float mDuration; // 0: until all is played
    float mTime;
    float mPreviousTime;
  };

  // How much is between the listener and the sound.
  struct SEnvironmentalFactors {
    inline SEnvironmentalFactors() : mObstruction(0.f), mOcclusion(0.f), mChanged(false), mUsed(false) {}

    float mObstruction;
    float mOcclusion;
    bool mChanged;
    bool mUsed;
  };

  // An optional object that moves what it holds.
  class CSoundEffectToken : public rstl::optional_object< TLockedToken< CAudioSoundEffect > > {
  public:
    using rstl::optional_object< TLockedToken< CAudioSoundEffect > >::operator=;
    inline CSoundEffectToken() {}
    CSoundEffectToken(const CSoundEffectToken&) = default;
    inline CSoundEffectToken& operator=(CSoundEffectToken&& other) {
      if (this != &other) {
        if (other.valid()) {
          this->assign(static_cast< TLockedToken< CAudioSoundEffect >&& >(*other));
        } else {
          this->clear();
        }
      }
      return *this;
    }
  };

  CAudioSoundEffectInstance();
  CAudioSoundEffectInstance(const CAudioHandle& handle, uchar busId);
  ~CAudioSoundEffectInstance();
  CAudioSoundEffectInstance& operator=(CAudioSoundEffectInstance&& other);

  void InitGameState(NAudioManager::EGameState state);
  void InitAreaId(const CObjectId& area, uint ownerId, float radius);
  void InitRoutingMode(NAudioManager::ERoutingMode mode);
  void InitStartSampleIndex(int index);
  void InitStartSampleTime(float time);
  void StartSoundEffect(const CToken& sound);
  void IncrementInstance();
  void DecrementInstance();
  bool UseGlobalEffects() const;
  void ActivateGob(int gob, float duration);
  void RunActivationQueue();
  void StartSample(const CAudioMetaSample& sample, float duration);
  void AddLingeringEvent(const CAudioSoundEffectEvent& event);
  bool RemoveLingeringEvent(const CAudioSoundEffectEvent& event);
  void EmitLingeringEvents();
  bool IsObstructable() const;
  bool IsOccludable() const;
  float GetMaxDuration() const;
  void ReleaseSoundEffect();
  bool IsAllocated() const;
  void UpdateTimelines(float dt);
  void Update(CAxalSystem& system, CAudioBusHierarchyInstance* buses, float dt);
  void Stop();
  void ForceAllStopNoFadeout();
  void StopNoFadeOut();
  void SetDistanceAttenuation(bool attenuated);
  void SetTransformVelocity(const CTransform4f& xf, const CVector3f& velocity);
  void SetFadeOutTime(float time, float curve);
  void SetFadeInTime(float time, float curve);
  void SetPositionInSeconds(float time);
  bool IsLooped() const;
  bool IsStreaming() const;
  bool IsVocal() const;
  float GetVocalPriority() const;
  const CObjectId& GetSoundAreaId() const;
  float GetObstructionScale() const;
  float GetOcclusionScale() const;
  const CObjectId& GetSampleAreaId() const;
  void SetPaused(bool paused);
  void SetPausedInternal(bool paused);
  void Set3DMinMaxDistance(float min, float max);
  void Set3DMinMaxDistance(float min, float max, float curve);
  const rstl::string& GetSoundName() const;
  int GetSoundPriority() const;
  float GetDynamicPriority() const;
  float GetMaxAudibilityValue() const;
  CVector2f GetMinMaxDistance() const;
  float ComputePan(const CMayaSpline& overTime, float time) const;
  float ComputeSurroundPan(const CMayaSpline& overTime, float time) const;
  void SetMuted(bool muted);
  void SetAreaMuted(bool muted);
  bool HasVirtualSounds() const;
  bool AllSoundsVirtual() const;
  bool IsAudible() const;
  bool HasPendingActivations() const;
  void SetVoiceFilter(const NAxal::SFilterSettings& filter);
  void SetVolumeCategory(NAudioManager::EVolumeCategory category);
  rstl::single_ptr< ISlot > ConnectToRetronome(FRetronomeCallback callback, float offset, ulong events);
  float GetRetronomeTime() const;
  float GetRemainingTime() const;
  void MakeRetronomeMusicForChannel(int channel);
  void AdjustSurroundAngleMultiplier(float factor);
  void SetSpatialUserFactor(uint factor, float value);
  // The current factors get to the wanted ones in these many seconds.
  void ApplyEnvironmentalFactors(float occlusionTime, float obstructionTime, float dt);
  void ApplyOcclusionFactor(float time, float dt);
  void ApplyObstructionFactor(float time, float dt);
  bool IsPlayingObjectId(const CObjectId& id) const;

  // The game inlines these; the names are guesses.
  inline void InitVolume(float volume) { mVolume = volume; }
  inline void InitPitchBend(float bend) { mPitchBend = bend; }
  inline void InitPitchShift(float shift) { mPitchShift = shift; }
  inline void InitPan(float pan) { mPan = pan; }
  inline void InitSurroundPan(float pan) { mSurroundPan = pan; }
  inline void InitSurroundSend(float send) { mSurroundSend = send; }
  inline void InitObstructable(bool obstructable) { mObstructable = obstructable; }
  inline void InitOccludable(bool occludable) { mOccludable = occludable; }
  inline void SetWantedObstruction(float obstruction) {
    mWantedFactors.mObstruction = obstruction;
    mWantedFactors.mChanged = true;
  }
  inline void SetWantedFactors(float obstruction, float occlusion) {
    mWantedFactors.mObstruction = obstruction;
    mWantedFactors.mOcclusion = occlusion;
    mWantedFactors.mChanged = true;
  }
  inline bool IsInWorld() const { return mWorldRelative && mPositional; }
  inline bool IsPaused() const { return mPaused || mPausedInternal; }
  inline float GetVolume() const { return mVolume * mEffectsVolume; }

private:
  friend class CAudioMetaSampleInstance;
  friend class CAudioManager;
  friend class CAudioHandle;

  CSoundEffectToken mSoundEffect;
  CAudioHandle mHandle;
  CObjectId mAreaId;
  uint mOwnerId;
  float mVolume;
  float mPitchBend;
  float mPitchShift; // a factor
  float mPan;
  float mPanBend;
  float mPanTime; // below 0: the sample's
  float mSurroundSend;
  float mSurroundPan;
  float mSurroundPanBend;
  float mSurroundPanTime; // below 0: the sample's
  float mMinDistance;
  float mMaxDistance;
  rstl::optional_object< float > mDistanceCurve;
  float mEffectsVolume; // the player's setting
  CTransform4f mTransform;
  CVector3f mVelocity;
  int mStartSampleIndex; // -1: by the time
  float mStartTime;
  float mCenterChannelUsage; // below 0: the sample's own
  float mSurroundAngleMultiplier;
  float mEmitterRadius;
  NAudioManager::EGameState mGameState;
  NAudioManager::EVolumeCategory mVolumeCategory;
  rstl::deque< STimelineActivation, TAllocator > mActivations; // of groups that choose what they play
  rstl::growable_reserved_vector< STimelineActivation, 4, TAllocator > mTimelines;
  rstl::growable_reserved_vector< rstl::ncrc_ptr< CAudioMetaSampleInstance >, 4, TAllocator > mSamples;
  NAxal::SFilterSettings mVoiceFilter;
  SEnvironmentalFactors mWantedFactors;
  SEnvironmentalFactors mFactors;
  rstl::vector< CAudioSoundEffectEvent, TAllocator > mLingeringEvents;
  uchar mBusId;
  bool mWorldRelative : 1;
  bool mPositional : 1;
  bool mOriented : 1;
  bool mAttenuated : 1; // by the distance
  bool mAllowAcoustics : 1;
  bool mObstructable : 1;
  bool mOccludable : 1;
  bool mObstructOnce : 1;
  bool mContinuesThroughPlayerRespawn : 1;
  bool mHasDistances : 1; // its own ones
  bool mPausedInternal : 1;
  bool mPaused : 1;
  bool mAreaMuted : 1;
  bool mMuted : 1;
  bool mStopping : 1;
  bool mCounted : 1; // among the sound effect's instances
  bool mMoved : 1;

  friend struct CAudioSoundEffectInstanceLayout;
};
CHECK_SIZEOF(CAudioSoundEffectInstance, 0x1f8);

struct CAudioSoundEffectInstanceLayout {
  CHECK_OFFSETOF(CAudioSoundEffectInstance, mHandle, 0x1c);
  CHECK_OFFSETOF(CAudioSoundEffectInstance, mSurroundSend, 0x4c);
  CHECK_OFFSETOF(CAudioSoundEffectInstance, mTransform, 0x70);
  CHECK_OFFSETOF(CAudioSoundEffectInstance, mCenterChannelUsage, 0xb4);
  CHECK_OFFSETOF(CAudioSoundEffectInstance, mVolumeCategory, 0xc4);
  CHECK_OFFSETOF(CAudioSoundEffectInstance, mTimelines, 0xe8);
  CHECK_OFFSETOF(CAudioSoundEffectInstance, mSamples, 0x150);
  CHECK_OFFSETOF(CAudioSoundEffectInstance, mVoiceFilter, 0x1b8);
  CHECK_OFFSETOF(CAudioSoundEffectInstance, mLingeringEvents, 0x1e0);
};
