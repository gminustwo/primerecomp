// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMetareeMP1.hpp"

SLdrMetareeMP1::SLdrMetareeMP1()
: mDropHeight(3.0f)
, mAttackSpeed(5.0f)
, mDelay(0.0f)
, mHaltDelay(0.0f) {}

SLdrMetareeMP1::~SLdrMetareeMP1() {}

void SLdrMetareeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMetareeMP1::Load(SLdrMetareeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x05d97d76:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x14aa3017:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xb572d5d4:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0xd3b9976c:
      SLdrVector_MP1Typedef::Load(to.mOffset, in, context);
      break;
    case 0x0f25c20b:
      to.mDropHeight = in.ReadReal32();
      break;
    case 0x064510ea:
      to.mAttackSpeed = in.ReadReal32();
      break;
    case 0x8bfe302a:
      to.mDelay = in.ReadReal32();
      break;
    case 0xc9e9d242:
      to.mHaltDelay = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMetareeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x05d97d76:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x14aa3017:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb572d5d4:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd3b9976c:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMetareeMP1::DeepCopyTo(const SLdrMetareeMP1& from, SLdrMetareeMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mOffset, to.mOffset);
  to.mDropHeight = from.mDropHeight;
  to.mAttackSpeed = from.mAttackSpeed;
  to.mDelay = from.mDelay;
  to.mHaltDelay = from.mHaltDelay;
}

SLdrMetareeMP1 SLdrMetareeMP1::MakeCopy(const SLdrMetareeMP1& from) {
  SLdrMetareeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMetareeMP1);
