// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVisorFlareMP1.hpp"

SLdrVisorFlareMP1::SLdrVisorFlareMP1()
: mBlendMode(0)
, mFadeTime(0.1f)
, mAngularFalloff(1.0f)
, mRotationScale(2.0f)
, mCombatMode(0)
, mDistanceScaled(true) {}

SLdrVisorFlareMP1::~SLdrVisorFlareMP1() {}

void SLdrVisorFlareMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrVisorFlareMP1::Load(SLdrVisorFlareMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8f89da14:
      SLdrFlare1_MP1Typedef::Load(to.mFlare1, in, context);
      break;
    case 0xa7b9e870:
      SLdrFlare1_MP1Typedef::Load(to.mFlare2, in, context);
      break;
    case 0xf5652b72:
      SLdrFlare1_MP1Typedef::Load(to.mFlare3, in, context);
      break;
    case 0xafcbb4d3:
      SLdrFlare1_MP1Typedef::Load(to.mFlare4, in, context);
      break;
    case 0x3340bff2:
      SLdrFlare1_MP1Typedef::Load(to.mFlare5, in, context);
      break;
    case 0x823bc53c:
      to.mBlendMode = in.ReadInt32();
      break;
    case 0xc369f643:
      to.mFadeTime = in.ReadReal32();
      break;
    case 0x0afdda85:
      to.mAngularFalloff = in.ReadReal32();
      break;
    case 0x7cc42ad7:
      to.mRotationScale = in.ReadReal32();
      break;
    case 0xc9950241:
      to.mCombatMode = in.ReadInt32();
      break;
    case 0xb77bd627:
      to.mDistanceScaled = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVisorFlareMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8f89da14:
      size += SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa7b9e870:
      size += SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf5652b72:
      size += SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xafcbb4d3:
      size += SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3340bff2:
      size += SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrVisorFlareMP1::DeepCopyTo(const SLdrVisorFlareMP1& from, SLdrVisorFlareMP1& to) {
  SLdrFlare1_MP1Typedef::DeepCopyTo(from.mFlare1, to.mFlare1);
  SLdrFlare1_MP1Typedef::DeepCopyTo(from.mFlare2, to.mFlare2);
  SLdrFlare1_MP1Typedef::DeepCopyTo(from.mFlare3, to.mFlare3);
  SLdrFlare1_MP1Typedef::DeepCopyTo(from.mFlare4, to.mFlare4);
  SLdrFlare1_MP1Typedef::DeepCopyTo(from.mFlare5, to.mFlare5);
  to.mBlendMode = from.mBlendMode;
  to.mFadeTime = from.mFadeTime;
  to.mAngularFalloff = from.mAngularFalloff;
  to.mRotationScale = from.mRotationScale;
  to.mCombatMode = from.mCombatMode;
  to.mDistanceScaled = from.mDistanceScaled;
}

SLdrVisorFlareMP1 SLdrVisorFlareMP1::MakeCopy(const SLdrVisorFlareMP1& from) {
  SLdrVisorFlareMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrVisorFlareMP1);
