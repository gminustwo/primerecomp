// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGunTurretMP1.hpp"

SLdrGunTurretMP1::SLdrGunTurretMP1()
: mProjectileRes(CObjectId::Invalid())
, mIdleLightRes(CObjectId::Invalid())
, mDeactivateLightRes(CObjectId::Invalid())
, mTargetingLightRes(CObjectId::Invalid())
, mChargingEffectRes(CObjectId::Invalid())
, mPanningEffectRes(CObjectId::Invalid())
, mVisorEffectRes(CObjectId::Invalid())
, mTrackingSoundId(CObjectId::Invalid())
, mLockOnSoundId(CObjectId::Invalid())
, mUnfreezeSoundId(CObjectId::Invalid())
, mStopClankSoundId(CObjectId::Invalid())
, mChargingSoundId(CObjectId::Invalid())
, mVisorSoundId(CObjectId::Invalid())
, mExtensionModelResId(CObjectId::Invalid())
, mComponent(0)
, mIntoDeactivateDelay(3.0f)
, mIntoActivateDelay(3.0f)
, mReloadTime(1.0f)
, mReloadTimeVariance(1.0f)
, mPanStartTime(2.0f)
, mPanHoldTime(5.0f)
, mLeftMaxAngle(1.8e+02f)
, mRightMaxAngle(1.8e+02f)
, mDownMaxAngle(45.0f)
, mTurnSpeed(9e+01f)
, mDetectionRange(3e+01f)
, mDetectionZRange(0.0f)
, mFreezeDuration(4.0f)
, mFreezeVariance(2.0f)
, mExtensionDropDownDist(1.5f)
, mNumInitialShots(4)
, mInitialShotTableIndex(1)
, mNumSubsequentShots(4)
, mFrenzyDuration(3.0f)
, mFreezeTimeout(false)
, x321_(true)
, mScriptedStartOnly(false)
, x323_(false) {}

SLdrGunTurretMP1::~SLdrGunTurretMP1() {}

void SLdrGunTurretMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGunTurretMP1::Load(SLdrGunTurretMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xae420b89:
      SLdrVector_MP1Typedef::Load(to.mCollisionExtent, in, context);
      break;
    case 0x447c619c:
      SLdrVector_MP1Typedef::Load(to.mCollisionOffset, in, context);
      break;
    case 0x97e8da78:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0x7bf4cf18:
      to.mProjectileRes = CObjectId(in);
      break;
    case 0x72151d8c:
      to.mIdleLightRes = CObjectId(in);
      break;
    case 0xdfdca845:
      to.mDeactivateLightRes = CObjectId(in);
      break;
    case 0x8648f4bd:
      to.mTargetingLightRes = CObjectId(in);
      break;
    case 0x87cf241f:
      to.mChargingEffectRes = CObjectId(in);
      break;
    case 0x2107615d:
      to.mPanningEffectRes = CObjectId(in);
      break;
    case 0xde43a94b:
      to.mVisorEffectRes = CObjectId(in);
      break;
    case 0x0dce352a:
      to.mTrackingSoundId = CObjectId(in);
      break;
    case 0x70bb5095:
      to.mLockOnSoundId = CObjectId(in);
      break;
    case 0x4482dd74:
      to.mUnfreezeSoundId = CObjectId(in);
      break;
    case 0x1b8e6f24:
      to.mStopClankSoundId = CObjectId(in);
      break;
    case 0x0c75a4bf:
      to.mChargingSoundId = CObjectId(in);
      break;
    case 0x0b9bc88c:
      to.mVisorSoundId = CObjectId(in);
      break;
    case 0x4fd47688:
      to.mExtensionModelResId = CObjectId(in);
      break;
    case 0x47111cc2:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x68752d33:
      SLdrHealth_MP1Typedef::Load(to.mHealth, in, context);
      break;
    case 0xa406fb92:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0xce726658:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    case 0x50d07477:
      to.mComponent = in.ReadInt32();
      break;
    case 0x286e814a:
      to.mIntoDeactivateDelay = in.ReadReal32();
      break;
    case 0x4c3c395f:
      to.mIntoActivateDelay = in.ReadReal32();
      break;
    case 0xa1fc825c:
      to.mReloadTime = in.ReadReal32();
      break;
    case 0x628c06cd:
      to.mReloadTimeVariance = in.ReadReal32();
      break;
    case 0x93a36fd0:
      to.mPanStartTime = in.ReadReal32();
      break;
    case 0x2a57f248:
      to.mPanHoldTime = in.ReadReal32();
      break;
    case 0x34f53b3d:
      to.mLeftMaxAngle = in.ReadReal32();
      break;
    case 0x659d1075:
      to.mRightMaxAngle = in.ReadReal32();
      break;
    case 0xe7af128f:
      to.mDownMaxAngle = in.ReadReal32();
      break;
    case 0x69f68cb5:
      to.mTurnSpeed = in.ReadReal32();
      break;
    case 0xd4dcb95e:
      to.mDetectionRange = in.ReadReal32();
      break;
    case 0x75e30eba:
      to.mDetectionZRange = in.ReadReal32();
      break;
    case 0x1ef458ff:
      to.mFreezeDuration = in.ReadReal32();
      break;
    case 0xc13220be:
      to.mFreezeVariance = in.ReadReal32();
      break;
    case 0x69ed1d79:
      to.mExtensionDropDownDist = in.ReadReal32();
      break;
    case 0xea19370d:
      to.mNumInitialShots = in.ReadInt32();
      break;
    case 0xca184d19:
      to.mInitialShotTableIndex = in.ReadInt32();
      break;
    case 0xf8c44b10:
      to.mNumSubsequentShots = in.ReadInt32();
      break;
    case 0xf6b281fb:
      to.mFrenzyDuration = in.ReadReal32();
      break;
    case 0x39cfc728:
      to.mFreezeTimeout = in.ReadBool();
      break;
    case 0x3081ccc6:
      to.x321_ = in.ReadBool();
      break;
    case 0x5077200e:
      to.mScriptedStartOnly = in.ReadBool();
      break;
    case 0x9c5a7009:
      to.x323_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGunTurretMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xae420b89:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x447c619c:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x97e8da78:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x47111cc2:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x68752d33:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa406fb92:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xce726658:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGunTurretMP1::DeepCopyTo(const SLdrGunTurretMP1& from, SLdrGunTurretMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionExtent, to.mCollisionExtent);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionOffset, to.mCollisionOffset);
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  to.mProjectileRes = from.mProjectileRes;
  to.mIdleLightRes = from.mIdleLightRes;
  to.mDeactivateLightRes = from.mDeactivateLightRes;
  to.mTargetingLightRes = from.mTargetingLightRes;
  to.mChargingEffectRes = from.mChargingEffectRes;
  to.mPanningEffectRes = from.mPanningEffectRes;
  to.mVisorEffectRes = from.mVisorEffectRes;
  to.mTrackingSoundId = from.mTrackingSoundId;
  to.mLockOnSoundId = from.mLockOnSoundId;
  to.mUnfreezeSoundId = from.mUnfreezeSoundId;
  to.mStopClankSoundId = from.mStopClankSoundId;
  to.mChargingSoundId = from.mChargingSoundId;
  to.mVisorSoundId = from.mVisorSoundId;
  to.mExtensionModelResId = from.mExtensionModelResId;
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrHealth_MP1Typedef::DeepCopyTo(from.mHealth, to.mHealth);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
  to.mComponent = from.mComponent;
  to.mIntoDeactivateDelay = from.mIntoDeactivateDelay;
  to.mIntoActivateDelay = from.mIntoActivateDelay;
  to.mReloadTime = from.mReloadTime;
  to.mReloadTimeVariance = from.mReloadTimeVariance;
  to.mPanStartTime = from.mPanStartTime;
  to.mPanHoldTime = from.mPanHoldTime;
  to.mLeftMaxAngle = from.mLeftMaxAngle;
  to.mRightMaxAngle = from.mRightMaxAngle;
  to.mDownMaxAngle = from.mDownMaxAngle;
  to.mTurnSpeed = from.mTurnSpeed;
  to.mDetectionRange = from.mDetectionRange;
  to.mDetectionZRange = from.mDetectionZRange;
  to.mFreezeDuration = from.mFreezeDuration;
  to.mFreezeVariance = from.mFreezeVariance;
  to.mExtensionDropDownDist = from.mExtensionDropDownDist;
  to.mNumInitialShots = from.mNumInitialShots;
  to.mInitialShotTableIndex = from.mInitialShotTableIndex;
  to.mNumSubsequentShots = from.mNumSubsequentShots;
  to.mFrenzyDuration = from.mFrenzyDuration;
  to.mFreezeTimeout = from.mFreezeTimeout;
  to.x321_ = from.x321_;
  to.mScriptedStartOnly = from.mScriptedStartOnly;
  to.x323_ = from.x323_;
}

SLdrGunTurretMP1 SLdrGunTurretMP1::MakeCopy(const SLdrGunTurretMP1& from) {
  SLdrGunTurretMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGunTurretMP1);
