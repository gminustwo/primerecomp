// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRippleMP1.hpp"

SLdrRippleMP1::SLdrRippleMP1()
: mMagnitude(-0.1f) {}

SLdrRippleMP1::~SLdrRippleMP1() {}

void SLdrRippleMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRippleMP1::Load(SLdrRippleMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xed1c72f6:
      to.mMagnitude = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRippleMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRippleMP1::DeepCopyTo(const SLdrRippleMP1& from, SLdrRippleMP1& to) {
  to.mMagnitude = from.mMagnitude;
}

SLdrRippleMP1 SLdrRippleMP1::MakeCopy(const SLdrRippleMP1& from) {
  SLdrRippleMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRippleMP1);
