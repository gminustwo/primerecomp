// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAThardusRockProjectileMP1.hpp"

SLdrAThardusRockProjectileMP1::SLdrAThardusRockProjectileMP1()
: x300_(CObjectId::Invalid())
, x310_(CObjectId::Invalid())
, x320_(5.0f)
, x324_(true)
, x325_(true) {}

SLdrAThardusRockProjectileMP1::~SLdrAThardusRockProjectileMP1() {}

void SLdrAThardusRockProjectileMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAThardusRockProjectileMP1::Load(SLdrAThardusRockProjectileMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xda3ddf9f:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x75480240:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xb86c1610:
      to.x300_ = CObjectId(in);
      break;
    case 0xa98621fb:
      to.x310_ = CObjectId(in);
      break;
    case 0x74517f98:
      to.x320_ = in.ReadReal32();
      break;
    case 0x3dab7fd2:
      to.x324_ = in.ReadBool();
      break;
    case 0x20a2a858:
      to.x325_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAThardusRockProjectileMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xda3ddf9f:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x75480240:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAThardusRockProjectileMP1::DeepCopyTo(const SLdrAThardusRockProjectileMP1& from, SLdrAThardusRockProjectileMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.x300_ = from.x300_;
  to.x310_ = from.x310_;
  to.x320_ = from.x320_;
  to.x324_ = from.x324_;
  to.x325_ = from.x325_;
}

SLdrAThardusRockProjectileMP1 SLdrAThardusRockProjectileMP1::MakeCopy(const SLdrAThardusRockProjectileMP1& from) {
  SLdrAThardusRockProjectileMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAThardusRockProjectileMP1);
