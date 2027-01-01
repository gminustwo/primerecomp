// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMetroidPrimeStage2MP1.hpp"

SLdrMetroidPrimeStage2MP1::SLdrMetroidPrimeStage2MP1()
: mParticle1(CObjectId::Invalid())
, mElectric(CObjectId::Invalid())
, mSfxId(CObjectId::Invalid())
, mParticle2(CObjectId::Invalid())
, x368_(CObjectId::Invalid())
, x378_(CObjectId::Invalid()) {}

SLdrMetroidPrimeStage2MP1::~SLdrMetroidPrimeStage2MP1() {}

void SLdrMetroidPrimeStage2MP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMetroidPrimeStage2MP1::Load(SLdrMetroidPrimeStage2MP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x137ef607:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x92be9bf1:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x0d9657a0:
      to.mParticle1 = CObjectId(in);
      break;
    case 0x8c8983c7:
      to.mElectric = CObjectId(in);
      break;
    case 0x50b7c547:
      to.mSfxId = CObjectId(in);
      break;
    case 0x51f8562e:
      to.mParticle2 = CObjectId(in);
      break;
    case 0x7ed403ca:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0x24208dde:
      to.x368_ = CObjectId(in);
      break;
    case 0x98509866:
      to.x378_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMetroidPrimeStage2MP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x137ef607:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x92be9bf1:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7ed403ca:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMetroidPrimeStage2MP1::DeepCopyTo(const SLdrMetroidPrimeStage2MP1& from, SLdrMetroidPrimeStage2MP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mParticle1 = from.mParticle1;
  to.mElectric = from.mElectric;
  to.mSfxId = from.mSfxId;
  to.mParticle2 = from.mParticle2;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  to.x368_ = from.x368_;
  to.x378_ = from.x378_;
}

SLdrMetroidPrimeStage2MP1 SLdrMetroidPrimeStage2MP1::MakeCopy(const SLdrMetroidPrimeStage2MP1& from) {
  SLdrMetroidPrimeStage2MP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMetroidPrimeStage2MP1);
