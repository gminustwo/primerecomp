#pragma once

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAxalHandle.hpp"
#include "Kyoto/Audio/CAxalVoice.hpp"
#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "Kyoto/Audio/CVoiceSpatialParameters.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAudioBusHierarchyInstance;
class CAudioMetaSample;
class CAudioSoundEffectInstance;
class CAxalSystem;
class CObjectId;
class CTransform4f;
class CVector3f;

// A sample that plays for a sound effect. The names of the fields are guesses.
class CAudioMetaSampleInstance {
public:
  CAudioMetaSampleInstance(const CAxalHandle& handle, const CAudioMetaSample& metaSample,
                           const CAudioSoundEffectInstance* soundEffect, float duration, uint startSample, uchar busId);
  ~CAudioMetaSampleInstance();

  void Set3DMinMaxDistance(float min, float max);
  void Set3DMinMaxDistance(float min, float max, float curve);
  float PitchToScale(float bend) const;
  uint PitchToFrequency(float bend) const;
  float GetFinalVolume(float time, float volume, float attenuation) const;
  float GetFinalPitchScale(float time) const;
  float GetFinalSendLevel(float time) const;
  void Update(CAxalSystem& system, CAudioBusHierarchyInstance* buses, float dt);
  void Stop();
  void ForceStop();
  void CalculateSpatialValues(const CTransform4f& listener);
  float GetDistanceAttenuation(float dt);
  void SetChannelRouting(const CTransform4f& listener, float center, float pan, float surroundPan, float surroundSend);
  bool IsPlaying() const;
  bool IsVirtual() const;
  void SetTransformVelocity(const CTransform4f& xf, const CVector3f& velocity);
  void SetFadeOutTime(float time, float curve);
  void SetFadeInTime(float time, float curve);
  void SetPositionInSeconds(float time);
  void SetPaused(bool paused);
  float GetDefault3DDistanceCurve() const;
  float GetDefault3DMinDistance() const;
  float GetDefault3DMaxDistance() const;
  float GetAudibility() const;
  float GetLifeTime() const;
  int GetSamplePriority() const;
  float GetDynamicPriority() const;
  const CAudioMetaSample* GetMetaSample() const;
  bool IsFadingIn() const;
  bool IsFadingOut() const;
  bool IsStreaming() const;
  void AllowAcoustics(bool allow);
  void SetVoiceFilter(const NAxal::SFilterSettings& filter);
  void ClearVoiceFilter();
  void SetVolumeCategory(NAudioManager::EVolumeCategory category);
  rstl::single_ptr< ISlot > ConnectToRetronome(FRetronomeCallback callback, float offset, ulong events);
  float GetRetronomeTime() const;
  float GetRemainingTime() const;
  const CObjectId& GetSampleAreaId() const;
  float GetPlaybackSoundLevel() const;
  void MakeRetronomeMusicForChannel(int channel);
  void SetSpatialUserFactor(uint factor, float value);
  void SetObstructionFactor(float factor);
  void SetOcclusionFactor(float factor);

  inline bool IsDelayed() const { return mDelayed; } // a guess

private:
  CAxalHandle mHandle;
  const CAudioMetaSample* mMetaSample;
  const CAudioSoundEffectInstance* mSoundEffect;
  uchar mBusId;
  float mDuration; // 0: until it is over
  int mRemainingSamples;
  int mFrequency;
  float mFadeInTime;
  float mFadeOutTime;
  NAxal::TFallOffVector mFadeIn;
  NAxal::TFallOffVector mFadeOut;
  NAxal::TFallOffVector mDistanceFallOff;
  float mVolume;
  float mCenterChannelUsage;
  float mSendLevel; // in dB
  NAxal::SFilterSettings mVoiceFilter; // none: the sample's own
  int mPitch;       // in cents
  float mDelayTime; // what is left of it
  float mStartTime;
  NAxal::CVoiceSpatialParameters mSpatial;
  float mLifeTime;
  float mFadeInPosition;
  float mFadeOutPosition;
  float mDistanceVolume; // below 0 before the first one
  TChannelRoutings mRoutings;
  bool mDelayed : 1;
  bool mPaused : 1;
  bool mFadingIn : 1;
  bool mFadingOut : 1;
  bool mPlaying : 1;
  bool mSmoothing : 1; // the volume, after a jump
  bool mLooping : 1;

  friend struct CAudioMetaSampleInstanceLayout;
};
CHECK_SIZEOF(CAudioMetaSampleInstance, 0x180);

struct CAudioMetaSampleInstanceLayout {
  CHECK_OFFSETOF(CAudioMetaSampleInstance, mFadeIn, 0x38);
  CHECK_OFFSETOF(CAudioMetaSampleInstance, mVolume, 0xbc);
  CHECK_OFFSETOF(CAudioMetaSampleInstance, mSpatial, 0xe4);
  CHECK_OFFSETOF(CAudioMetaSampleInstance, mLifeTime, 0x10c);
  CHECK_OFFSETOF(CAudioMetaSampleInstance, mRoutings, 0x120);
};
