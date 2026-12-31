// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSeedlingMP1.hpp"

SLdrSeedlingMP1::SLdrSeedlingMP1()
: mNeedleModel(CObjectId::Invalid())
, mWeaponId(CObjectId::Invalid())
, x370_(2.5f)
, x374_(1.08e+03f)
, x378_(0.4f)
, x37c_(4e+01f) {}

SLdrSeedlingMP1::~SLdrSeedlingMP1() {}

void SLdrSeedlingMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSeedlingMP1::Load(SLdrSeedlingMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7cfba30d:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x337f0fb0:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x87a8c40b:
      to.mNeedleModel = CObjectId(in);
      break;
    case 0xb536feb4:
      to.mWeaponId = CObjectId(in);
      break;
    case 0xb446dfae:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    case 0xd394548d:
      SLdrContactDamage_MP1Typedef::Load(to.mDeathDamage, in, context);
      break;
    case 0x716bec9e:
      to.x370_ = in.ReadReal32();
      break;
    case 0x8d14407c:
      to.x374_ = in.ReadReal32();
      break;
    case 0xa1f612ff:
      to.x378_ = in.ReadReal32();
      break;
    case 0x52e0baf7:
      to.x37c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSeedlingMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7cfba30d:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x337f0fb0:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb446dfae:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd394548d:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSeedlingMP1::DeepCopyTo(const SLdrSeedlingMP1& from, SLdrSeedlingMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mNeedleModel = from.mNeedleModel;
  to.mWeaponId = from.mWeaponId;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mDeathDamage, to.mDeathDamage);
  to.x370_ = from.x370_;
  to.x374_ = from.x374_;
  to.x378_ = from.x378_;
  to.x37c_ = from.x37c_;
}

SLdrSeedlingMP1 SLdrSeedlingMP1::MakeCopy(const SLdrSeedlingMP1& from) {
  SLdrSeedlingMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSeedlingMP1);
