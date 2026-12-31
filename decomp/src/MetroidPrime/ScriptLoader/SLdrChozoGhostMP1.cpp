// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChozoGhostMP1.hpp"

SLdrChozoGhostMP1::SLdrChozoGhostMP1()
: mProjectile1(CObjectId::Invalid())
, mProjectile2(CObjectId::Invalid())
, mSoundImpact(CObjectId::Invalid())
, mSfxFadeIn(CObjectId::Invalid())
, mSfxFadeOut(CObjectId::Invalid())
, mProjectileVisor(CObjectId::Invalid())
, mSoundProjectileVisor(CObjectId::Invalid())
, mHearingRadius(2e+01f)
, mFadeOutDelay(2.5f)
, mAttackDelay(1.0f)
, mFreezeTime(2.0f)
, x430_(1.5f)
, mBehaviorEnabled(0)
, x438_(8.0f)
, x43c_(0)
, mHurlRecoverTime(1.5f)
, x444_(2e+01f)
, x448_(45.0f)
, mNearChance(40)
, mMidChance(40)
, x454_(false) {}

SLdrChozoGhostMP1::~SLdrChozoGhostMP1() {}

void SLdrChozoGhostMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrChozoGhostMP1::Load(SLdrChozoGhostMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x26b94cdf:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x0dec34b2:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xb2a66655:
      to.mProjectile1 = CObjectId(in);
      break;
    case 0xb9218a46:
      to.mProjectile2 = CObjectId(in);
      break;
    case 0x5bb2164b:
      to.mSoundImpact = CObjectId(in);
      break;
    case 0x18e5c92c:
      to.mSfxFadeIn = CObjectId(in);
      break;
    case 0xedf9d5b9:
      to.mSfxFadeOut = CObjectId(in);
      break;
    case 0x9f39b782:
      to.mProjectileVisor = CObjectId(in);
      break;
    case 0x2c8a977a:
      to.mSoundProjectileVisor = CObjectId(in);
      break;
    case 0x4908ae97:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage1, in, context);
      break;
    case 0xa30a13bc:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage2, in, context);
      break;
    case 0xf9c692a2:
      SLdrFar_MP1Typedef::Load(to.mBehaveChance3, in, context);
      break;
    case 0x6322888e:
      SLdrFar_MP1Typedef::Load(to.mBehaveChance2, in, context);
      break;
    case 0x2abc3ba5:
      SLdrFar_MP1Typedef::Load(to.mBehaveChance1, in, context);
      break;
    case 0x41924973:
      to.mHearingRadius = in.ReadReal32();
      break;
    case 0x613a658f:
      to.mFadeOutDelay = in.ReadReal32();
      break;
    case 0x2fc572ea:
      to.mAttackDelay = in.ReadReal32();
      break;
    case 0x84d62eb6:
      to.mFreezeTime = in.ReadReal32();
      break;
    case 0x43910694:
      to.x430_ = in.ReadReal32();
      break;
    case 0xbdf9470d:
      to.mBehaviorEnabled = in.ReadInt32();
      break;
    case 0xa6a62c2b:
      to.x438_ = in.ReadReal32();
      break;
    case 0x6185f19b:
      to.x43c_ = in.ReadInt32();
      break;
    case 0x4bb0c951:
      to.mHurlRecoverTime = in.ReadReal32();
      break;
    case 0x2e88031f:
      to.x444_ = in.ReadReal32();
      break;
    case 0x0f4cbcd9:
      to.x448_ = in.ReadReal32();
      break;
    case 0x4766a26e:
      to.mNearChance = in.ReadInt32();
      break;
    case 0x471b1983:
      to.mMidChance = in.ReadInt32();
      break;
    case 0x16475237:
      to.x454_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChozoGhostMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x26b94cdf:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0dec34b2:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4908ae97:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa30a13bc:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf9c692a2:
      size += SLdrFar_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6322888e:
      size += SLdrFar_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2abc3ba5:
      size += SLdrFar_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrChozoGhostMP1::DeepCopyTo(const SLdrChozoGhostMP1& from, SLdrChozoGhostMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mProjectile1 = from.mProjectile1;
  to.mProjectile2 = from.mProjectile2;
  to.mSoundImpact = from.mSoundImpact;
  to.mSfxFadeIn = from.mSfxFadeIn;
  to.mSfxFadeOut = from.mSfxFadeOut;
  to.mProjectileVisor = from.mProjectileVisor;
  to.mSoundProjectileVisor = from.mSoundProjectileVisor;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage1, to.mProjectileDamage1);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage2, to.mProjectileDamage2);
  SLdrFar_MP1Typedef::DeepCopyTo(from.mBehaveChance3, to.mBehaveChance3);
  SLdrFar_MP1Typedef::DeepCopyTo(from.mBehaveChance2, to.mBehaveChance2);
  SLdrFar_MP1Typedef::DeepCopyTo(from.mBehaveChance1, to.mBehaveChance1);
  to.mHearingRadius = from.mHearingRadius;
  to.mFadeOutDelay = from.mFadeOutDelay;
  to.mAttackDelay = from.mAttackDelay;
  to.mFreezeTime = from.mFreezeTime;
  to.x430_ = from.x430_;
  to.mBehaviorEnabled = from.mBehaviorEnabled;
  to.x438_ = from.x438_;
  to.x43c_ = from.x43c_;
  to.mHurlRecoverTime = from.mHurlRecoverTime;
  to.x444_ = from.x444_;
  to.x448_ = from.x448_;
  to.mNearChance = from.mNearChance;
  to.mMidChance = from.mMidChance;
  to.x454_ = from.x454_;
}

SLdrChozoGhostMP1 SLdrChozoGhostMP1::MakeCopy(const SLdrChozoGhostMP1& from) {
  SLdrChozoGhostMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrChozoGhostMP1);
