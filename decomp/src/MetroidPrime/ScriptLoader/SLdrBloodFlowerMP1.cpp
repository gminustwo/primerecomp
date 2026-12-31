// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBloodFlowerMP1.hpp"

SLdrBloodFlowerMP1::SLdrBloodFlowerMP1()
: mPodEffectDescId(CObjectId::Invalid())
, mProjectileDescId(CObjectId::Invalid())
, x320_(CObjectId::Invalid())
, x330_(CObjectId::Invalid())
, x340_(CObjectId::Invalid())
, x350_(CObjectId::Invalid())
, x360_(CObjectId::Invalid())
, mSoundId(CObjectId::Invalid())
, x3f8_(5.0f) {}

SLdrBloodFlowerMP1::~SLdrBloodFlowerMP1() {}

void SLdrBloodFlowerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBloodFlowerMP1::Load(SLdrBloodFlowerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x63620d47:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x97142d6d:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xd1391a5d:
      to.mPodEffectDescId = CObjectId(in);
      break;
    case 0xa308b453:
      to.mProjectileDescId = CObjectId(in);
      break;
    case 0x93c84a4a:
      to.x320_ = CObjectId(in);
      break;
    case 0x284b2e1c:
      to.x330_ = CObjectId(in);
      break;
    case 0x57121c1c:
      to.x340_ = CObjectId(in);
      break;
    case 0xcdf319bb:
      to.x350_ = CObjectId(in);
      break;
    case 0x8378f204:
      to.x360_ = CObjectId(in);
      break;
    case 0xc21cadad:
      to.mSoundId = CObjectId(in);
      break;
    case 0xb5019537:
      SLdrContactDamage_MP1Typedef::Load(to.x380_, in, context);
      break;
    case 0xa91ad588:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    case 0xca520545:
      SLdrContactDamage_MP1Typedef::Load(to.mPodDamage, in, context);
      break;
    case 0x46ddde25:
      to.x3f8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBloodFlowerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x63620d47:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x97142d6d:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb5019537:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa91ad588:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xca520545:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBloodFlowerMP1::DeepCopyTo(const SLdrBloodFlowerMP1& from, SLdrBloodFlowerMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mPodEffectDescId = from.mPodEffectDescId;
  to.mProjectileDescId = from.mProjectileDescId;
  to.x320_ = from.x320_;
  to.x330_ = from.x330_;
  to.x340_ = from.x340_;
  to.x350_ = from.x350_;
  to.x360_ = from.x360_;
  to.mSoundId = from.mSoundId;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x380_, to.x380_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mPodDamage, to.mPodDamage);
  to.x3f8_ = from.x3f8_;
}

SLdrBloodFlowerMP1 SLdrBloodFlowerMP1::MakeCopy(const SLdrBloodFlowerMP1& from) {
  SLdrBloodFlowerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBloodFlowerMP1);
