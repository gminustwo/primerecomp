// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrJellyZapMP1.hpp"

SLdrJellyZapMP1::SLdrJellyZapMP1()
: mAttackRadius(2e+01f)
, x32c_(3e+01f)
, x330_(4.0f)
, x334_(15.0f)
, mAttackDelay(1e+01f)
, x33c_(3.0f)
, x340_(3.0f)
, x344_(1.0f)
, mPriority(0.2f)
, mRepulseRadius(5.0f)
, mAttractRadius(15.0f)
, x354_(3.0f)
, x358_(true) {}

SLdrJellyZapMP1::~SLdrJellyZapMP1() {}

void SLdrJellyZapMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrJellyZapMP1::Load(SLdrJellyZapMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc860222f:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x90becf13:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x65b7ddd8:
      SLdrContactDamage_MP1Typedef::Load(to.mAttackDamage, in, context);
      break;
    case 0xa6b98ca8:
      to.mAttackRadius = in.ReadReal32();
      break;
    case 0x1b3f9bce:
      to.x32c_ = in.ReadReal32();
      break;
    case 0xbe7ef9b1:
      to.x330_ = in.ReadReal32();
      break;
    case 0x2959fec5:
      to.x334_ = in.ReadReal32();
      break;
    case 0xf1150fe8:
      to.mAttackDelay = in.ReadReal32();
      break;
    case 0xef87f512:
      to.x33c_ = in.ReadReal32();
      break;
    case 0x107a8e6e:
      to.x340_ = in.ReadReal32();
      break;
    case 0x443b4057:
      to.x344_ = in.ReadReal32();
      break;
    case 0xb03b5537:
      to.mPriority = in.ReadReal32();
      break;
    case 0xca0e4027:
      to.mRepulseRadius = in.ReadReal32();
      break;
    case 0xa97b94aa:
      to.mAttractRadius = in.ReadReal32();
      break;
    case 0x693131e4:
      to.x354_ = in.ReadReal32();
      break;
    case 0xd09759a8:
      to.x358_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrJellyZapMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc860222f:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x90becf13:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x65b7ddd8:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrJellyZapMP1::DeepCopyTo(const SLdrJellyZapMP1& from, SLdrJellyZapMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mAttackDamage, to.mAttackDamage);
  to.mAttackRadius = from.mAttackRadius;
  to.x32c_ = from.x32c_;
  to.x330_ = from.x330_;
  to.x334_ = from.x334_;
  to.mAttackDelay = from.mAttackDelay;
  to.x33c_ = from.x33c_;
  to.x340_ = from.x340_;
  to.x344_ = from.x344_;
  to.mPriority = from.mPriority;
  to.mRepulseRadius = from.mRepulseRadius;
  to.mAttractRadius = from.mAttractRadius;
  to.x354_ = from.x354_;
  to.x358_ = from.x358_;
}

SLdrJellyZapMP1 SLdrJellyZapMP1::MakeCopy(const SLdrJellyZapMP1& from) {
  SLdrJellyZapMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrJellyZapMP1);
