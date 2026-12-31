#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// A sound at a place, or one that is heard everywhere.
class CScriptSoundMP1 : public CActorMP1 {
public:
  CScriptSoundMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CObjectId& sound, float maxDistance,
                  float distanceCompensation, float startDelay, int minVolume, int volume, int volumeSpread,
                  int priority, int pan, int panSpread, bool looped, bool nonEmitter, bool autoStart,
                  bool occlusionTest, bool acoustics, bool worldSound, bool allowDuplicates, int pitch,
                  NAudioManager::EBooleanOverride a, NAudioManager::EBooleanOverride b, bool makesNoise);
  ~CScriptSoundMP1() override;

  void* TypesMatch(int type) const override;
  void PreThink(float dt, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  float GetAudioEmitterRadius() const override;
  void InstallAudioEmitter() override;
  void RemoveAudioEmitter() override;

  void PlaySound(CStateManager& mgr);
  void StopSound(CStateManager& mgr);
  void UpdateMaxAudibleDistance(float maxDistance, float distanceCompensation);
  void UpdatePitch(int pitch);
  void UpdateVolume(int minVolume, int volume, int volumeSpread);

  static float GetOccludedVolumeAmount(const CVector3f& pos, const CStateManager& mgr);

private:
  static bool sFirstInFrame;

  float mOcclusionTimer;
  CAudioHandle mHandle;
  short mMaxVolume;
  short mCurrentVolume;
  short mVolumeStep;
  float mStartDelay;
  CObjectId mSoundId;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mSound;
  float mMaxDistance;
  float mDistanceCompensation;
  short mMinVolume;
  short mVolume;
  short mVolumeSpread; // this and the pan's: up to as much more or less, by chance
  short mPriority;
  short mPan;
  short mPanSpread;
  int mPitch;
  NAudioManager::EBooleanOverride x240_;
  NAudioManager::EBooleanOverride x244_;
  bool mPlayRequested : 1;
  bool mLooped : 1;
  bool mNonEmitter : 1;
  bool mAutoStart : 1;
  bool mOcclusionTest : 1;
  bool mAcoustics : 1;
  bool mWorldSound : 1;
  bool mSelfFree : 1;
  bool mAllowDuplicates : 1;
  bool mProcessedThisFrame : 1;
  bool mMakesNoise : 1; // whether it has an audio emitter

  friend struct SScriptSoundMP1Layout;
};
struct SScriptSoundMP1Layout {
  CHECK_OFFSETOF(CScriptSoundMP1, mOcclusionTimer, 0x1e8);
  CHECK_OFFSETOF(CScriptSoundMP1, mSoundId, 0x1fc);
  CHECK_OFFSETOF(CScriptSoundMP1, mSound, 0x20c);
  CHECK_OFFSETOF(CScriptSoundMP1, mMaxDistance, 0x228);
  CHECK_OFFSETOF(CScriptSoundMP1, x244_, 0x244);
};
CHECK_SIZEOF(CScriptSoundMP1, 0x280);
