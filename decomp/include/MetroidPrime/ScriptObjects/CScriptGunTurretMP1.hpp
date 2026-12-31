#pragma once

#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/Enemies/CBurstFireMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElementGen;
class CGenDescription;
class CParticleElectric2Description;
class CRandom16;

// What the script object says about one.
class CScriptGunTurretDataMP1 {
public:
  CScriptGunTurretDataMP1(float intoDeactivateDelay, float intoActivateDelay, float reloadTime,
                          float reloadTimeVariance, float panStartTime, float panHoldTime, float totalPanSearchTime,
                          float leftMaxAngle, float rightMaxAngle, float downMaxAngle, float turnSpeed,
                          float detectionRange, float detectionZRange, float freezeDuration, float freezeVariance,
                          bool freezeTimeout, CObjectId projectile, CDamageInfoMP1 projectileDamage,
                          CObjectId idleLight, CObjectId deactivateLight, CObjectId targetingLight,
                          CObjectId chargingEffect, CObjectId panningEffect, CObjectId visorEffect,
                          CObjectId trackingSound, CObjectId lockOnSound, CObjectId unfreezeSound,
                          CObjectId stopClankSound, CObjectId chargingSound, CObjectId visorSound,
                          CObjectId extensionModel, float extensionDropDownDist, int numInitialShots,
                          int initialShotTableIndex, int numSubsequentShots, float frenzyDuration,
                          bool scriptedStartOnly, bool particleLights, bool b3);

  // By value, as the calls with them show.
  inline CObjectId GetProjectile() const { return mProjectile; }
  inline CObjectId GetIdleLight() const { return mIdleLight; }
  inline CObjectId GetDeactivateLight() const { return mDeactivateLight; }
  inline CObjectId GetTargetingLight() const { return mTargetingLight; }
  inline CObjectId GetChargingEffect() const { return mChargingEffect; }
  inline CObjectId GetPanningEffect() const { return mPanningEffect; }
  inline CObjectId GetVisorEffect() const { return mVisorEffect; }

  float mIntoDeactivateDelay;
  float mIntoActivateDelay;
  float mReloadTime;
  float mReloadTimeVariance;
  float mPanStartTime;
  float mPanHoldTime;
  float mTotalPanSearchTime;
  float mLeftMaxAngle;
  float mRightMaxAngle;
  float mDownMaxAngle;
  float mTurnSpeed;
  float mDetectionRange;
  float mDetectionZRange;
  float mFreezeDuration;
  float mFreezeVariance;
  bool mFreezeTimeout;
  CObjectId mProjectile;
  CDamageInfoMP1 mProjectileDamage;
  CObjectId mIdleLight;
  CObjectId mDeactivateLight;
  CObjectId mTargetingLight;
  CObjectId mChargingEffect;
  CObjectId mPanningEffect;
  CObjectId mVisorEffect;
  CObjectId mTrackingSound;
  CObjectId mLockOnSound;
  CObjectId mUnfreezeSound;
  CObjectId mStopClankSound;
  CObjectId mChargingSound;
  CObjectId mVisorSound;
  CObjectId mExtensionModel;
  float mExtensionDropDownDist;
  int mNumInitialShots;
  int mInitialShotTableIndex;
  int mNumSubsequentShots;
  float mFrenzyDuration;
  bool mScriptedStartOnly;
  bool mParticleLights; // guess: whether the effects light the room
  bool x166_;
};
CHECK_SIZEOF(CScriptGunTurretDataMP1, 0x168);

// A turret is two of these: a base that turns and thinks, and the gun it holds.
class CScriptGunTurretMP1 : public CPhysicsActorMP1 {
public:
  enum ETurretComponent { kTC_Base, kTC_Gun };
  enum ETurretState {
    kTS_Invalid = -1,
    kTS_Destroyed,
    kTS_Deactivate,
    kTS_DeactivateFromReady,
    kTS_Deactivating,
    kTS_DeactivatingFromReady,
    kTS_Inactive,
    kTS_Ready,
    kTS_PanningA,
    kTS_PanningB,
    kTS_Targeting,
    kTS_Firing,
    kTS_ExitTargeting,
    kTS_Frenzy
  };
  enum EStateMsg { kStateMsg_Activate, kStateMsg_Update, kStateMsg_Deactivate };

  CScriptGunTurretMP1(CStateManager& mgr, ETurretComponent component, const CEntityInfoMP1& info,
                      const CTransform4f& xf, const CModelDataMP1& model, const CAABox& box,
                      const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability,
                      const CActorParametersMP1& actor, const CScriptGunTurretDataMP1& data);
  ~CScriptGunTurretMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  CHealthInfoMP1* HealthInfo(CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  float GetScanObjectIndicatorOffset(const CStateManager& mgr) const override;

private:
  void UpdateGunParticles(float dt, CStateManager& mgr);
  void UpdateHealthInfo(CStateManager& mgr);
  void ProcessGunStateMachine(float dt, CStateManager& mgr);
  void UpdateTurretAnimation(CRandom16& random);
  void UpdateGunOrientation(float dt, CStateManager& mgr);
  CVector3f UpdateExtensionModelState(float dt);
  void UpdateTargettingSound(const CStateManager& mgr, float dt);
  void UpdateGunCollisionManager(float dt, CStateManager& mgr);
  void UpdateFrozenState(float dt, CStateManager& mgr);
  bool IsPlayerInFirstPerson(const CStateManager& mgr) const;
  void SetupCollisionManager(CStateManager& mgr);
  void SetTurretState(ETurretState state, CStateManager& mgr);
  void LaunchProjectile(CStateManager& mgr);
  void PlayAdditiveFlinchAnimation(CStateManager& mgr);
  void ProcessState(EStateMsg msg, float dt, CStateManager& mgr);
  void PlayAdditiveChargingAnimation(CStateManager& mgr);
  void ProcessDeactivatingState(EStateMsg msg, float dt, CStateManager& mgr);
  void ProcessInactiveState(EStateMsg msg, float dt, CStateManager& mgr);
  void ProcessReadyState(EStateMsg msg, float dt, CStateManager& mgr);
  void ProcessPanningState(EStateMsg msg, float dt, CStateManager& mgr);
  void ProcessTargettingState(EStateMsg msg, float dt, CStateManager& mgr);
  void ProcessExitTargettingState(EStateMsg msg, float dt, CStateManager& mgr);
  void ProcessHaywireState(EStateMsg msg, float dt, CStateManager& mgr);
  bool InDetectionRange(CStateManager& mgr) const;
  bool IsPlayerInFiringRange(CStateManager& mgr) const;
  TUniqueId GetGunAudioEmitterId() const;
  CTransform4f GetGunAudioEmitterTransform(const CStateManager& mgr) const;
  void UpdateTargettingMode(float dt, CStateManager& mgr);
  bool ShouldFire(CStateManager& mgr) const;
  void StopTurretChargeEffect();
  CTransform4f GetGunLocatorTransform(const CStateManager& mgr, const char* locator) const;
  void UpdateBurstType(CStateManager& mgr);
  bool IsPlayerTooClose(const CStateManager& mgr) const;
  bool IsStopped(float dt) const;
  bool LineOfSightTest(CStateManager& mgr) const;

  static const int skStateToLocoTypeLookup[];
  static const SBurst skBurst2InfoTemplate[];
  static const SBurst skBurst3InfoTemplate[];
  static const SBurst skBurst4InfoTemplate[];
  static const SBurst skOOVBurst2InfoTemplate[];
  static const SBurst skOOVBurst3InfoTemplate[];
  static const SBurst skOOVBurst4InfoTemplate[];
  static const SBurst* skBursts[];
  static const char* const skGunLCTRName;
  static const char* const skBlastLCTRName;
  static const char* const skLightLCTRName;
  static const char* const skLockonLCTRName;
  static const int skMinBurstShots;
  static const int skExtraBurstShots;
  static const float skMinTrackSoundTime;
  static const float skStoppedTrackSpeedRadPerSec;
  static const float skExitTargettingRadDiff;
  static const float skFireProjectileRadThreshold;
  static const float skExitTargetTurnPer;
  static const float skExtensionUpdatePer;
  static const float skExtensionOverlapMaxPer;
  static const float skGunTipCollisionRadius;
  static const float skCollisionActorRadiusMB;
  static const float skCollisionActorRadiusFP;
  static const float skCollisionActorSpacing;
  static const float skCollisionActorMass;
  static const float skShotErrorCompensationRange;
  static const float skPlayerTooCloseDist;
  static const float skExitTargettingTime;
  static const float skHaywireBurstTime;

  NEffectUtils::SExternalDataHelper mExternalData;
  ETurretComponent mType;
  TUniqueId mGunId;
  float mLastGunHP;
  CHealthInfoMP1 mHealthInfo;
  CDamageVulnerabilityMP1 mDamageVulnerability;
  CScriptGunTurretDataMP1 mData;
  TUniqueId x5d8_;
  CProjectileInfoMP1 mProjectileInfo;
  CBurstFireMP1 mBurstFire;
  CVector3f mTargetPosition;
  TLockedToken< CGenDescription > mIdleLightDesc;
  TLockedToken< CGenDescription > mDeactivateLightDesc;
  TLockedToken< CGenDescription > mTargetingLightDesc;
  TLockedToken< CGenDescription > mChargingEffectDesc;
  TLockedToken< CGenDescription > mPanningEffectDesc;
  rstl::optional_object< TLockedToken< CGenDescription > > mVisorEffectDesc;
  rstl::optional_object< TLockedToken< CParticleElectric2Description > > mVisorElectricDesc;
  rstl::auto_ptr< CElementGen > mIdleLight;
  rstl::auto_ptr< CElementGen > mDeactivateLight;
  rstl::auto_ptr< CElementGen > mTargetingLight;
  rstl::auto_ptr< CElementGen > mChargingEffect;
  rstl::auto_ptr< CElementGen > mPanningEffect;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionManager;
  rstl::single_ptr< CCollisionActorManagerMP1 > mBallCollisionManager; // while the player is a ball
  TUniqueId mCollisionActor;
  rstl::optional_object< CModelDataMP1 > mExtensionModel;
  float mExtensionRange;
  float mExtensionT;
  CVector3f mExtensionOffset;
  CSegId mGunSegment;
  CAudioHandle mTargetingSound;
  float mTimeSinceLastTargetingSound;
  CVector3f mLastFrontVector;
  ETurretState mState;
  float mCurStateTime;
  float mCurInactiveTime;
  float mCurActiveTime;
  float mCurPanTime;
  float mFireCycleRemainingTime;
  float mHalfFireCycleDuration;
  float x908_;
  float mFreezeRemainingTime;
  int mTurretAnim;
  CVector3f mOriginalFront;
  CVector3f mOriginalRight;
  int mAdditiveChargeAnim;
  bool mDead : 1;
  bool mFrozen : 1;
  bool mFiredWithSetBurst : 1;
  bool mBurstSet : 1;
  bool mHasBeenActivated : 1;
  bool mScriptedStart : 1;
  bool mNeedsStopClankSound : 1;
  bool mFrenzyReverse : 1;

  friend struct SScriptGunTurretMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptGunTurretMP1Layout {
  CHECK_OFFSETOF(CScriptGunTurretMP1, mExternalData, 0x3b8);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mType, 0x3f0);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mData, 0x470);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mProjectileInfo, 0x5e0);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mTargetPosition, 0x6d0);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mVisorEffectDesc, 0x758);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mVisorElectricDesc, 0x774);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mIdleLight, 0x790);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mCollisionManager, 0x7e0);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mCollisionActor, 0x7f0);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mExtensionRange, 0x8c0);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mGunSegment, 0x8d4);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mState, 0x8ec);
  CHECK_OFFSETOF(CScriptGunTurretMP1, mOriginalFront, 0x914);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CScriptGunTurretMP1, 0x940);
