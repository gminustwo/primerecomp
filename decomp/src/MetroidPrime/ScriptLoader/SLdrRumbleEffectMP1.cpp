// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRumbleEffectMP1.hpp"

SLdrRumbleEffectMP1::SLdrRumbleEffectMP1()
: xc_(2e+01f)
, x10_(0) {}

SLdrRumbleEffectMP1::~SLdrRumbleEffectMP1() {}

void SLdrRumbleEffectMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRumbleEffectMP1::Load(SLdrRumbleEffectMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x09a8e303:
      SLdrFlags8_MP1Typedef::Load(to.mFlags, in, context);
      break;
    case 0x4fda5db5:
      to.xc_ = in.ReadReal32();
      break;
    case 0x5e8e191b:
      to.x10_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRumbleEffectMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x09a8e303:
      size += SLdrFlags8_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRumbleEffectMP1::DeepCopyTo(const SLdrRumbleEffectMP1& from, SLdrRumbleEffectMP1& to) {
  SLdrFlags8_MP1Typedef::DeepCopyTo(from.mFlags, to.mFlags);
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrRumbleEffectMP1 SLdrRumbleEffectMP1::MakeCopy(const SLdrRumbleEffectMP1& from) {
  SLdrRumbleEffectMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRumbleEffectMP1);
