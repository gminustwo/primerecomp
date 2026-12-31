// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

SLdrPatterned_MP1Typedef::SLdrPatterned_MP1Typedef()
: xc_(CVector3f(0.0f, 0.0f, 0.0f))
, mDeathSfx(CObjectId::Invalid())
, mStateMachineId(CObjectId::Invalid())
, x88_(rstl::string_l(""))
, mParticle1(CObjectId::Invalid())
, mElectric(CObjectId::Invalid())
, mParticle2(CObjectId::Invalid())
, mIceShatterSfx(CObjectId::Invalid())
, mMass(1.5e+02f)
, mSpeed(1.0f)
, mTurnSpeed(1.2e+02f)
, mDetectionRange(1e+02f)
, mDetectionHeightRange(0.0f)
, mDetectionAngle(6e+01f)
, mMinAttackRange(6.0f)
, mMaxAttackRange(11.0f)
, mAverageAttackTime(2.0f)
, mAttackTimeVariation(1.0f)
, mLeashRadius(5e+01f)
, mPlayerLeashRadius(25.0f)
, mPlayerLeashTime(5.0f)
, mDamageWaitTime(2.0f)
, mHalfExtent(1.0f)
, mHeight(2.0f)
, x1d4_(1.0f)
, x1d8_(2.0f)
, mStepUpHeight(0.3f)
, mXDamage(1e+03f)
, mFrozenXDamage(1e+03f)
, mXDamageDelay(0.0f)
, mIntoFreezeDur(0.1f)
, mOutOfFreezeDur(0.1f)
, mFreezeDur(2.0f)
, mPathfindingIndex(0)
, mShadowStrength(0.7f)
, x200_(true)
, x201_(false)
, x202_(false)
, x203_(false)
, mActive(true)
, x205_(true)
, x206_(false)
, x207_(false)
, x208_(false)
, x209_(false) {}

SLdrPatterned_MP1Typedef::~SLdrPatterned_MP1Typedef() {}

void SLdrPatterned_MP1Typedef::Load(SLdrPatterned_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0b51cb15:
      SLdrVector_MP1Typedef::Load(to.mBodyOrigin, in, context);
      break;
    case 0x70038755:
      to.xc_ = CVector3f(in);
      break;
    case 0x13f23abf:
      to.mDeathSfx = CObjectId(in);
      break;
    case 0x988bf21a:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0xf3f69e28:
      to.mStateMachineId = CObjectId(in);
      break;
    case 0xd1de58ff:
      SLdrVector_MP1Typedef::Load(to.mParticle1Scale, in, context);
      break;
    case 0xa6923925:
      to.x88_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x88df29de:
      to.mParticle1 = CObjectId(in);
      break;
    case 0x597f511f:
      to.mElectric = CObjectId(in);
      break;
    case 0x558c7e4b:
      SLdrVector_MP1Typedef::Load(to.mParticle2Scale, in, context);
      break;
    case 0x5f145600:
      to.mParticle2 = CObjectId(in);
      break;
    case 0x78bedb9d:
      to.mIceShatterSfx = CObjectId(in);
      break;
    case 0xaecf397d:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0x7cee8c14:
      SLdrHealth_MP1Typedef::Load(to.mHealth, in, context);
      break;
    case 0x6fc8f59f:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0x7199705a:
      to.mMass = in.ReadReal32();
      break;
    case 0xd6b7efa9:
      to.mSpeed = in.ReadReal32();
      break;
    case 0x5a727cc0:
      to.mTurnSpeed = in.ReadReal32();
      break;
    case 0x3fda9aab:
      to.mDetectionRange = in.ReadReal32();
      break;
    case 0x5158816d:
      to.mDetectionHeightRange = in.ReadReal32();
      break;
    case 0xca58db9e:
      to.mDetectionAngle = in.ReadReal32();
      break;
    case 0x50ed3e4b:
      to.mMinAttackRange = in.ReadReal32();
      break;
    case 0x63306109:
      to.mMaxAttackRange = in.ReadReal32();
      break;
    case 0x7210e50a:
      to.mAverageAttackTime = in.ReadReal32();
      break;
    case 0xf2e7ec41:
      to.mAttackTimeVariation = in.ReadReal32();
      break;
    case 0xafcb400f:
      to.mLeashRadius = in.ReadReal32();
      break;
    case 0xf58d01df:
      to.mPlayerLeashRadius = in.ReadReal32();
      break;
    case 0xff6a2e37:
      to.mPlayerLeashTime = in.ReadReal32();
      break;
    case 0x095eeb5f:
      to.mDamageWaitTime = in.ReadReal32();
      break;
    case 0x8164f803:
      to.mHalfExtent = in.ReadReal32();
      break;
    case 0x890d8709:
      to.mHeight = in.ReadReal32();
      break;
    case 0xd4c51832:
      to.x1d4_ = in.ReadReal32();
      break;
    case 0x8c0ec896:
      to.x1d8_ = in.ReadReal32();
      break;
    case 0x6f698c12:
      to.mStepUpHeight = in.ReadReal32();
      break;
    case 0xaad599df:
      to.mXDamage = in.ReadReal32();
      break;
    case 0x9712117d:
      to.mFrozenXDamage = in.ReadReal32();
      break;
    case 0x5a99a318:
      to.mXDamageDelay = in.ReadReal32();
      break;
    case 0x7066a808:
      to.mIntoFreezeDur = in.ReadReal32();
      break;
    case 0x8c949834:
      to.mOutOfFreezeDur = in.ReadReal32();
      break;
    case 0x387754fd:
      to.mFreezeDur = in.ReadReal32();
      break;
    case 0x67b59b2c:
      to.mPathfindingIndex = in.ReadInt32();
      break;
    case 0x0a4e69bb:
      to.mShadowStrength = in.ReadReal32();
      break;
    case 0x7cbb77e7:
      to.x200_ = in.ReadBool();
      break;
    case 0x43486376:
      to.x201_ = in.ReadBool();
      break;
    case 0x10578ec6:
      to.x202_ = in.ReadBool();
      break;
    case 0xe477fc03:
      to.x203_ = in.ReadBool();
      break;
    case 0x79f279e0:
      to.mActive = in.ReadBool();
      break;
    case 0xf7bb46b6:
      to.x205_ = in.ReadBool();
      break;
    case 0xf5b25082:
      to.x206_ = in.ReadBool();
      break;
    case 0xe8c9e354:
      to.x207_ = in.ReadBool();
      break;
    case 0x5390cfeb:
      to.x208_ = in.ReadBool();
      break;
    case 0xf9dfc740:
      to.x209_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0b51cb15:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x988bf21a:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd1de58ff:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x558c7e4b:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xaecf397d:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7cee8c14:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6fc8f59f:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPatterned_MP1Typedef::DeepCopyTo(const SLdrPatterned_MP1Typedef& from, SLdrPatterned_MP1Typedef& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mBodyOrigin, to.mBodyOrigin);
  to.xc_ = from.xc_;
  to.mDeathSfx = from.mDeathSfx;
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  to.mStateMachineId = from.mStateMachineId;
  SLdrVector_MP1Typedef::DeepCopyTo(from.mParticle1Scale, to.mParticle1Scale);
  NScriptLoader::DeepCopy(from.x88_, to.x88_);
  to.mParticle1 = from.mParticle1;
  to.mElectric = from.mElectric;
  SLdrVector_MP1Typedef::DeepCopyTo(from.mParticle2Scale, to.mParticle2Scale);
  to.mParticle2 = from.mParticle2;
  to.mIceShatterSfx = from.mIceShatterSfx;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  SLdrHealth_MP1Typedef::DeepCopyTo(from.mHealth, to.mHealth);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  to.mMass = from.mMass;
  to.mSpeed = from.mSpeed;
  to.mTurnSpeed = from.mTurnSpeed;
  to.mDetectionRange = from.mDetectionRange;
  to.mDetectionHeightRange = from.mDetectionHeightRange;
  to.mDetectionAngle = from.mDetectionAngle;
  to.mMinAttackRange = from.mMinAttackRange;
  to.mMaxAttackRange = from.mMaxAttackRange;
  to.mAverageAttackTime = from.mAverageAttackTime;
  to.mAttackTimeVariation = from.mAttackTimeVariation;
  to.mLeashRadius = from.mLeashRadius;
  to.mPlayerLeashRadius = from.mPlayerLeashRadius;
  to.mPlayerLeashTime = from.mPlayerLeashTime;
  to.mDamageWaitTime = from.mDamageWaitTime;
  to.mHalfExtent = from.mHalfExtent;
  to.mHeight = from.mHeight;
  to.x1d4_ = from.x1d4_;
  to.x1d8_ = from.x1d8_;
  to.mStepUpHeight = from.mStepUpHeight;
  to.mXDamage = from.mXDamage;
  to.mFrozenXDamage = from.mFrozenXDamage;
  to.mXDamageDelay = from.mXDamageDelay;
  to.mIntoFreezeDur = from.mIntoFreezeDur;
  to.mOutOfFreezeDur = from.mOutOfFreezeDur;
  to.mFreezeDur = from.mFreezeDur;
  to.mPathfindingIndex = from.mPathfindingIndex;
  to.mShadowStrength = from.mShadowStrength;
  to.x200_ = from.x200_;
  to.x201_ = from.x201_;
  to.x202_ = from.x202_;
  to.x203_ = from.x203_;
  to.mActive = from.mActive;
  to.x205_ = from.x205_;
  to.x206_ = from.x206_;
  to.x207_ = from.x207_;
  to.x208_ = from.x208_;
  to.x209_ = from.x209_;
}

SLdrPatterned_MP1Typedef SLdrPatterned_MP1Typedef::MakeCopy(const SLdrPatterned_MP1Typedef& from) {
  SLdrPatterned_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
