// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIntroBossMP1.hpp"

SLdrIntroBossMP1::SLdrIntroBossMP1()
: mProjectile(CObjectId::Invalid())
, mBeamContactFxId(CObjectId::Invalid())
, mBeamPulseFxId(CObjectId::Invalid())
, mBeamTextureId(CObjectId::Invalid())
, mBeamGlowTextureId(CObjectId::Invalid())
, x378_(CObjectId::Invalid())
, x388_(CObjectId::Invalid())
, x398_(CObjectId::Invalid())
, mMinTurnAngle(22.5f) {}

SLdrIntroBossMP1::~SLdrIntroBossMP1() {}

void SLdrIntroBossMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrIntroBossMP1::Load(SLdrIntroBossMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x914fb969:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x34f3e7aa:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xc39a9d9f:
      to.mProjectile = CObjectId(in);
      break;
    case 0x5c1eeafb:
      to.mBeamContactFxId = CObjectId(in);
      break;
    case 0x57286464:
      to.mBeamPulseFxId = CObjectId(in);
      break;
    case 0xfb800403:
      to.mBeamTextureId = CObjectId(in);
      break;
    case 0x43cc16a5:
      to.mBeamGlowTextureId = CObjectId(in);
      break;
    case 0xdc8abbf8:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    case 0x489464dd:
      to.x378_ = CObjectId(in);
      break;
    case 0xf476917e:
      to.x388_ = CObjectId(in);
      break;
    case 0x37f2e9d1:
      to.x398_ = CObjectId(in);
      break;
    case 0xa256110d:
      to.mMinTurnAngle = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIntroBossMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x914fb969:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x34f3e7aa:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xdc8abbf8:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrIntroBossMP1::DeepCopyTo(const SLdrIntroBossMP1& from, SLdrIntroBossMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mProjectile = from.mProjectile;
  to.mBeamContactFxId = from.mBeamContactFxId;
  to.mBeamPulseFxId = from.mBeamPulseFxId;
  to.mBeamTextureId = from.mBeamTextureId;
  to.mBeamGlowTextureId = from.mBeamGlowTextureId;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
  to.x378_ = from.x378_;
  to.x388_ = from.x388_;
  to.x398_ = from.x398_;
  to.mMinTurnAngle = from.mMinTurnAngle;
}

SLdrIntroBossMP1 SLdrIntroBossMP1::MakeCopy(const SLdrIntroBossMP1& from) {
  SLdrIntroBossMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrIntroBossMP1);
