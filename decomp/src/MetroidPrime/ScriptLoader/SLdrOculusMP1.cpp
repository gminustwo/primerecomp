// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOculusMP1.hpp"

SLdrOculusMP1::SLdrOculusMP1()
: mAdvanceWpRadius(2.5f)
, x3a0_(3.6e+02f)
, mAlignAngVel(7.2e+02f)
, x3a8_(1.2e+02f)
, mPlayerObstructionMinDist(4e+01f)
, mHaltDelay(3.0f)
, mForwardMoveWeight(0.2f)
, x3b8_(1.0f)
, x3bc_(-0.5f) {}

SLdrOculusMP1::~SLdrOculusMP1() {}

void SLdrOculusMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrOculusMP1::Load(SLdrOculusMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x977be52e:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x08960bc0:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x9881d496:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0xe7a92325:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0x16723dfa:
      to.mAdvanceWpRadius = in.ReadReal32();
      break;
    case 0xc588f95e:
      to.x3a0_ = in.ReadReal32();
      break;
    case 0x770ca212:
      to.mAlignAngVel = in.ReadReal32();
      break;
    case 0xdee64830:
      to.x3a8_ = in.ReadReal32();
      break;
    case 0x7648a239:
      to.mPlayerObstructionMinDist = in.ReadReal32();
      break;
    case 0x4d85ada9:
      to.mHaltDelay = in.ReadReal32();
      break;
    case 0xc2041470:
      to.mForwardMoveWeight = in.ReadReal32();
      break;
    case 0x254849ed:
      to.x3b8_ = in.ReadReal32();
      break;
    case 0xb89c4ef7:
      to.x3bc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOculusMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x977be52e:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x08960bc0:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9881d496:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe7a92325:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrOculusMP1::DeepCopyTo(const SLdrOculusMP1& from, SLdrOculusMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  to.mAdvanceWpRadius = from.mAdvanceWpRadius;
  to.x3a0_ = from.x3a0_;
  to.mAlignAngVel = from.mAlignAngVel;
  to.x3a8_ = from.x3a8_;
  to.mPlayerObstructionMinDist = from.mPlayerObstructionMinDist;
  to.mHaltDelay = from.mHaltDelay;
  to.mForwardMoveWeight = from.mForwardMoveWeight;
  to.x3b8_ = from.x3b8_;
  to.x3bc_ = from.x3bc_;
}

SLdrOculusMP1 SLdrOculusMP1::MakeCopy(const SLdrOculusMP1& from) {
  SLdrOculusMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrOculusMP1);
