// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMetroidMP1.hpp"

SLdrMetroidMP1::SLdrMetroidMP1()
: x4e8_(0)
, mEnergyDrainPerSecond(5.0f)
, mMaxEnergyDrainAllowed(5e+01f)
, mTelegraphAttackTime(1.0f)
, mStage2GrowthScale(1.75f)
, mStage2GrowthEnergy(1.2e+02f)
, mExplosionGrowthEnergy(2.4e+02f)
, x504_(false)
, x505_(false)
, x506_(false)
, x507_(false)
, x508_(false) {}

SLdrMetroidMP1::~SLdrMetroidMP1() {}

void SLdrMetroidMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMetroidMP1::Load(SLdrMetroidMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd8093b46:
      SLdrAnimSet_MP1Typedef::Load(to.mRedAnimation, in, context);
      break;
    case 0xbcdecb36:
      SLdrAnimSet_MP1Typedef::Load(to.mWhiteAnimation, in, context);
      break;
    case 0x14f1b8d4:
      SLdrAnimSet_MP1Typedef::Load(to.mPurpleAnimation, in, context);
      break;
    case 0xf73b5a3e:
      SLdrAnimSet_MP1Typedef::Load(to.mYellowAnimation, in, context);
      break;
    case 0xb1957416:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xe8413d7e:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xa02d67af:
      SLdrVulnerability_MP1Typedef::Load(to.mFrozenVulnerability, in, context);
      break;
    case 0xd04c1c70:
      SLdrVulnerability_MP1Typedef::Load(to.mEnergyDrainVulnerability, in, context);
      break;
    case 0x093a6296:
      to.x4e8_ = in.ReadInt32();
      break;
    case 0xef4b5287:
      to.mEnergyDrainPerSecond = in.ReadReal32();
      break;
    case 0x165b5314:
      to.mMaxEnergyDrainAllowed = in.ReadReal32();
      break;
    case 0xb98722ee:
      to.mTelegraphAttackTime = in.ReadReal32();
      break;
    case 0xd52cb8d5:
      to.mStage2GrowthScale = in.ReadReal32();
      break;
    case 0x7d546049:
      to.mStage2GrowthEnergy = in.ReadReal32();
      break;
    case 0xa3e79630:
      to.mExplosionGrowthEnergy = in.ReadReal32();
      break;
    case 0x801d08b9:
      to.x504_ = in.ReadBool();
      break;
    case 0x606655dd:
      to.x505_ = in.ReadBool();
      break;
    case 0x830e54f3:
      to.x506_ = in.ReadBool();
      break;
    case 0x6a617966:
      to.x507_ = in.ReadBool();
      break;
    case 0xb0be07c0:
      to.x508_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMetroidMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd8093b46:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xbcdecb36:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x14f1b8d4:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf73b5a3e:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb1957416:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe8413d7e:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa02d67af:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd04c1c70:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMetroidMP1::DeepCopyTo(const SLdrMetroidMP1& from, SLdrMetroidMP1& to) {
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mRedAnimation, to.mRedAnimation);
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mWhiteAnimation, to.mWhiteAnimation);
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mPurpleAnimation, to.mPurpleAnimation);
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mYellowAnimation, to.mYellowAnimation);
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mFrozenVulnerability, to.mFrozenVulnerability);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mEnergyDrainVulnerability, to.mEnergyDrainVulnerability);
  to.x4e8_ = from.x4e8_;
  to.mEnergyDrainPerSecond = from.mEnergyDrainPerSecond;
  to.mMaxEnergyDrainAllowed = from.mMaxEnergyDrainAllowed;
  to.mTelegraphAttackTime = from.mTelegraphAttackTime;
  to.mStage2GrowthScale = from.mStage2GrowthScale;
  to.mStage2GrowthEnergy = from.mStage2GrowthEnergy;
  to.mExplosionGrowthEnergy = from.mExplosionGrowthEnergy;
  to.x504_ = from.x504_;
  to.x505_ = from.x505_;
  to.x506_ = from.x506_;
  to.x507_ = from.x507_;
  to.x508_ = from.x508_;
}

SLdrMetroidMP1 SLdrMetroidMP1::MakeCopy(const SLdrMetroidMP1& from) {
  SLdrMetroidMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMetroidMP1);
