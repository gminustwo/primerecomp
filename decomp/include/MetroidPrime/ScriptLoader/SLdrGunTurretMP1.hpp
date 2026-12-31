#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrGunTurretMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mCollisionExtent;
  SLdrVector_MP1Typedef mCollisionOffset;
  SLdrAnimSet_MP1Typedef mAnimSet;
  CObjectId mProjectileRes;
  CObjectId mIdleLightRes;
  CObjectId mDeactivateLightRes;
  CObjectId mTargetingLightRes;
  CObjectId mChargingEffectRes;
  CObjectId mPanningEffectRes;
  CObjectId mVisorEffectRes;
  CObjectId mTrackingSoundId;
  CObjectId mLockOnSoundId;
  CObjectId mUnfreezeSoundId;
  CObjectId mStopClankSoundId;
  CObjectId mChargingSoundId;
  CObjectId mVisorSoundId;
  CObjectId mExtensionModelResId;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrHealth_MP1Typedef mHealth;
  SLdrVulnerability_MP1Typedef mVulnerability;
  SLdrContactDamage_MP1Typedef mProjectileDamage;
  int mComponent;
  float mIntoDeactivateDelay;
  float mIntoActivateDelay;
  float mReloadTime;
  float mReloadTimeVariance;
  float mPanStartTime;
  float mPanHoldTime;
  float mLeftMaxAngle;
  float mRightMaxAngle;
  float mDownMaxAngle;
  float mTurnSpeed;
  float mDetectionRange;
  float mDetectionZRange;
  float mFreezeDuration;
  float mFreezeVariance;
  float mExtensionDropDownDist;
  int mNumInitialShots;
  int mInitialShotTableIndex;
  int mNumSubsequentShots;
  float mFrenzyDuration;
  bool mFreezeTimeout;
  bool x321_;
  bool mScriptedStartOnly;
  bool x323_;

  SLdrGunTurretMP1();
  SLdrGunTurretMP1(SLdrGunTurretMP1&& other) = default;
  ~SLdrGunTurretMP1() override;
  SLdrGunTurretMP1& operator=(SLdrGunTurretMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGunTurretMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGunTurretMP1& from, SLdrGunTurretMP1& to);
  static SLdrGunTurretMP1 MakeCopy(const SLdrGunTurretMP1& from);
};
CHECK_SIZEOF(SLdrGunTurretMP1, 0x328);
