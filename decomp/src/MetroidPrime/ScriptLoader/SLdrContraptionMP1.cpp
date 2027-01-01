// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrContraptionMP1.hpp"

SLdrContraptionMP1::SLdrContraptionMP1()
: x60_(CObjectId::Invalid())
, x70_(CObjectId::Invalid())
, mMass(1.0f)
, mZMomentum(0.0f) {}

SLdrContraptionMP1::~SLdrContraptionMP1() {}

void SLdrContraptionMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrContraptionMP1::Load(SLdrContraptionMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x72548c47:
      SLdrVector_MP1Typedef::Load(to.mCollisionExtent, in, context);
      break;
    case 0x77b6b82e:
      SLdrVector_MP1Typedef::Load(to.mCollisionOffset, in, context);
      break;
    case 0xaba8a6e4:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0x5448a9a7:
      to.x60_ = CObjectId(in);
      break;
    case 0xb09da438:
      to.x70_ = CObjectId(in);
      break;
    case 0xf8f4839b:
      SLdrHealth_MP1Typedef::Load(to.mHealth, in, context);
      break;
    case 0xb72e6ffb:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0x19c6da70:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xb100445a:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0xa40175d9:
      to.mMass = in.ReadReal32();
      break;
    case 0xec994348:
      to.mZMomentum = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrContraptionMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x72548c47:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x77b6b82e:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xaba8a6e4:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf8f4839b:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb72e6ffb:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x19c6da70:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb100445a:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrContraptionMP1::DeepCopyTo(const SLdrContraptionMP1& from, SLdrContraptionMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionExtent, to.mCollisionExtent);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionOffset, to.mCollisionOffset);
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  to.x60_ = from.x60_;
  to.x70_ = from.x70_;
  SLdrHealth_MP1Typedef::DeepCopyTo(from.mHealth, to.mHealth);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  to.mMass = from.mMass;
  to.mZMomentum = from.mZMomentum;
}

SLdrContraptionMP1 SLdrContraptionMP1::MakeCopy(const SLdrContraptionMP1& from) {
  SLdrContraptionMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrContraptionMP1);
