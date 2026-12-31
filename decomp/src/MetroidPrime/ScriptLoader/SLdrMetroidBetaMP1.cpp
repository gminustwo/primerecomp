// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMetroidBetaMP1.hpp"

SLdrMetroidBetaMP1::SLdrMetroidBetaMP1()
: mElectricParticleId(CObjectId::Invalid())
, mElectricSwooshEffectId(CObjectId::Invalid())
, mElectricMorphBallHitEffectId(CObjectId::Invalid())
, mElectricGunHitEffectId(CObjectId::Invalid())
, mElectricGunFeedbackId(CObjectId::Invalid())
, mEnergyDrainPerSec(1e+01f)
, mMaxEnergyDrainAllowed(5e+01f)
, mBreakLeashEnergyDrain(2e+01f)
, mTelegraphAttackTime(1.0f)
, mSpecialAttackTime(4.0f)
, x44c_(1e+01f)
, mMaxGrowthScale(1.75f)
, mStage2GrowthEnergy(1.2e+02f)
, mStage3GrowthEnergy(2.4e+02f)
, mStartsInWall(false) {}

SLdrMetroidBetaMP1::~SLdrMetroidBetaMP1() {}

void SLdrMetroidBetaMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMetroidBetaMP1::Load(SLdrMetroidBetaMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcb316644:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x19ca6f21:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x29ed4133:
      SLdrVulnerability_MP1Typedef::Load(to.mFrozenVulnerability, in, context);
      break;
    case 0x9ad6e2d0:
      SLdrVulnerability_MP1Typedef::Load(to.mEnergyDrainVulnerability, in, context);
      break;
    case 0x4a60c1ab:
      to.mElectricParticleId = CObjectId(in);
      break;
    case 0x55e32683:
      to.mElectricSwooshEffectId = CObjectId(in);
      break;
    case 0xd74656b0:
      to.mElectricMorphBallHitEffectId = CObjectId(in);
      break;
    case 0x3cd7fa4d:
      to.mElectricGunHitEffectId = CObjectId(in);
      break;
    case 0xe4168360:
      to.mElectricGunFeedbackId = CObjectId(in);
      break;
    case 0xc0e1367d:
      to.mEnergyDrainPerSec = in.ReadReal32();
      break;
    case 0x4da429c7:
      to.mMaxEnergyDrainAllowed = in.ReadReal32();
      break;
    case 0xde8d3b65:
      to.mBreakLeashEnergyDrain = in.ReadReal32();
      break;
    case 0x4b6b8e81:
      to.mTelegraphAttackTime = in.ReadReal32();
      break;
    case 0xc8d812d2:
      to.mSpecialAttackTime = in.ReadReal32();
      break;
    case 0x4d59fd00:
      to.x44c_ = in.ReadReal32();
      break;
    case 0xbe65e6f5:
      to.mMaxGrowthScale = in.ReadReal32();
      break;
    case 0x9d7a59af:
      to.mStage2GrowthEnergy = in.ReadReal32();
      break;
    case 0x8d57f0f0:
      to.mStage3GrowthEnergy = in.ReadReal32();
      break;
    case 0xf5ab48f7:
      to.mStartsInWall = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMetroidBetaMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcb316644:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x19ca6f21:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x29ed4133:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9ad6e2d0:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMetroidBetaMP1::DeepCopyTo(const SLdrMetroidBetaMP1& from, SLdrMetroidBetaMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mFrozenVulnerability, to.mFrozenVulnerability);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mEnergyDrainVulnerability, to.mEnergyDrainVulnerability);
  to.mElectricParticleId = from.mElectricParticleId;
  to.mElectricSwooshEffectId = from.mElectricSwooshEffectId;
  to.mElectricMorphBallHitEffectId = from.mElectricMorphBallHitEffectId;
  to.mElectricGunHitEffectId = from.mElectricGunHitEffectId;
  to.mElectricGunFeedbackId = from.mElectricGunFeedbackId;
  to.mEnergyDrainPerSec = from.mEnergyDrainPerSec;
  to.mMaxEnergyDrainAllowed = from.mMaxEnergyDrainAllowed;
  to.mBreakLeashEnergyDrain = from.mBreakLeashEnergyDrain;
  to.mTelegraphAttackTime = from.mTelegraphAttackTime;
  to.mSpecialAttackTime = from.mSpecialAttackTime;
  to.x44c_ = from.x44c_;
  to.mMaxGrowthScale = from.mMaxGrowthScale;
  to.mStage2GrowthEnergy = from.mStage2GrowthEnergy;
  to.mStage3GrowthEnergy = from.mStage3GrowthEnergy;
  to.mStartsInWall = from.mStartsInWall;
}

SLdrMetroidBetaMP1 SLdrMetroidBetaMP1::MakeCopy(const SLdrMetroidBetaMP1& from) {
  SLdrMetroidBetaMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMetroidBetaMP1);
