// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBabygothMP1.hpp"

SLdrBabygothMP1::SLdrBabygothMP1()
: mFireballWeapon(CObjectId::Invalid())
, x310_(CObjectId::Invalid())
, x320_(CObjectId::Invalid())
, x330_(CObjectId::Invalid())
, x340_(CObjectId::Invalid())
, x350_(CObjectId::Invalid())
, x360_(CObjectId::Invalid())
, mIntermediateCrackParticle(CObjectId::Invalid())
, mCrackOneParticle(CObjectId::Invalid())
, mCrackTwoParticle(CObjectId::Invalid())
, mDestroyShellParticle(CObjectId::Invalid())
, x3b0_(CObjectId::Invalid())
, mCrackOneSfx(CObjectId::Invalid())
, mCrackTwoSfx(CObjectId::Invalid())
, mDestroyShellSfx(CObjectId::Invalid())
, x3f0_(CObjectId::Invalid())
, x400_(CObjectId::Invalid())
, x410_(CObjectId::Invalid())
, x420_(CObjectId::Invalid())
, x590_(CObjectId::Invalid())
, mShellHitPoints(CObjectId::Invalid())
, mFireballAttackTime(7.0f)
, mFireballAttackTimeVariance(3.0f)
, mShellCrackSfx(9e+01f)
, mTimeUntilAttack(4.0f)
, mAttackCooldownTime(1e+01f)
, mInterestTime(2e+01f) {}

SLdrBabygothMP1::~SLdrBabygothMP1() {}

void SLdrBabygothMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBabygothMP1::Load(SLdrBabygothMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5d03c51a:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x7d2b1d49:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x3b65f8a9:
      to.mFireballWeapon = CObjectId(in);
      break;
    case 0xa2629560:
      to.x310_ = CObjectId(in);
      break;
    case 0x8f276277:
      to.x320_ = CObjectId(in);
      break;
    case 0xf53cdd2c:
      to.x330_ = CObjectId(in);
      break;
    case 0x2c135293:
      to.x340_ = CObjectId(in);
      break;
    case 0x3abbd310:
      to.x350_ = CObjectId(in);
      break;
    case 0xcef5e364:
      to.x360_ = CObjectId(in);
      break;
    case 0x38e246f6:
      to.mIntermediateCrackParticle = CObjectId(in);
      break;
    case 0x381f9f94:
      to.mCrackOneParticle = CObjectId(in);
      break;
    case 0x6460c8ef:
      to.mCrackTwoParticle = CObjectId(in);
      break;
    case 0x4575a7de:
      to.mDestroyShellParticle = CObjectId(in);
      break;
    case 0x22b49f07:
      to.x3b0_ = CObjectId(in);
      break;
    case 0x47416b90:
      to.mCrackOneSfx = CObjectId(in);
      break;
    case 0x197473e5:
      to.mCrackTwoSfx = CObjectId(in);
      break;
    case 0xaac715fa:
      to.mDestroyShellSfx = CObjectId(in);
      break;
    case 0x4134bf4e:
      to.x3f0_ = CObjectId(in);
      break;
    case 0xa57bf368:
      to.x400_ = CObjectId(in);
      break;
    case 0xd0419110:
      to.x410_ = CObjectId(in);
      break;
    case 0xe0db9e59:
      to.x420_ = CObjectId(in);
      break;
    case 0xd1bf1a31:
      SLdrContactDamage_MP1Typedef::Load(to.mFireballDamage, in, context);
      break;
    case 0xe7676162:
      SLdrContactDamage_MP1Typedef::Load(to.mAttackContactDamage, in, context);
      break;
    case 0xcc26f48a:
      SLdrContactDamage_MP1Typedef::Load(to.mFireBreathDamage, in, context);
      break;
    case 0x5ccea66c:
      SLdrVulnerability_MP1Typedef::Load(to.mMouthVulnerabilities, in, context);
      break;
    case 0x24d07e7b:
      SLdrVulnerability_MP1Typedef::Load(to.mShellVulnerabilities, in, context);
      break;
    case 0xe181ddb1:
      to.x590_ = CObjectId(in);
      break;
    case 0xf90a87f2:
      to.mShellHitPoints = CObjectId(in);
      break;
    case 0x9490dfa9:
      to.mFireballAttackTime = in.ReadReal32();
      break;
    case 0x488c7c7d:
      to.mFireballAttackTimeVariance = in.ReadReal32();
      break;
    case 0xa5352600:
      to.mShellCrackSfx = in.ReadReal32();
      break;
    case 0xa21a29db:
      to.mTimeUntilAttack = in.ReadReal32();
      break;
    case 0xbbdd4048:
      to.mAttackCooldownTime = in.ReadReal32();
      break;
    case 0xeac78570:
      to.mInterestTime = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBabygothMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5d03c51a:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7d2b1d49:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd1bf1a31:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe7676162:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xcc26f48a:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5ccea66c:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x24d07e7b:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBabygothMP1::DeepCopyTo(const SLdrBabygothMP1& from, SLdrBabygothMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mFireballWeapon = from.mFireballWeapon;
  to.x310_ = from.x310_;
  to.x320_ = from.x320_;
  to.x330_ = from.x330_;
  to.x340_ = from.x340_;
  to.x350_ = from.x350_;
  to.x360_ = from.x360_;
  to.mIntermediateCrackParticle = from.mIntermediateCrackParticle;
  to.mCrackOneParticle = from.mCrackOneParticle;
  to.mCrackTwoParticle = from.mCrackTwoParticle;
  to.mDestroyShellParticle = from.mDestroyShellParticle;
  to.x3b0_ = from.x3b0_;
  to.mCrackOneSfx = from.mCrackOneSfx;
  to.mCrackTwoSfx = from.mCrackTwoSfx;
  to.mDestroyShellSfx = from.mDestroyShellSfx;
  to.x3f0_ = from.x3f0_;
  to.x400_ = from.x400_;
  to.x410_ = from.x410_;
  to.x420_ = from.x420_;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mFireballDamage, to.mFireballDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mAttackContactDamage, to.mAttackContactDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mFireBreathDamage, to.mFireBreathDamage);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mMouthVulnerabilities, to.mMouthVulnerabilities);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mShellVulnerabilities, to.mShellVulnerabilities);
  to.x590_ = from.x590_;
  to.mShellHitPoints = from.mShellHitPoints;
  to.mFireballAttackTime = from.mFireballAttackTime;
  to.mFireballAttackTimeVariance = from.mFireballAttackTimeVariance;
  to.mShellCrackSfx = from.mShellCrackSfx;
  to.mTimeUntilAttack = from.mTimeUntilAttack;
  to.mAttackCooldownTime = from.mAttackCooldownTime;
  to.mInterestTime = from.mInterestTime;
}

SLdrBabygothMP1 SLdrBabygothMP1::MakeCopy(const SLdrBabygothMP1& from) {
  SLdrBabygothMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBabygothMP1);
