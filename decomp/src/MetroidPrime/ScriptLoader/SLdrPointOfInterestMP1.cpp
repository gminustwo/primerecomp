// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPointOfInterestMP1.hpp"

SLdrPointOfInterestMP1::SLdrPointOfInterestMP1()
: mPointSize(0.0f) {}

SLdrPointOfInterestMP1::~SLdrPointOfInterestMP1() {}

void SLdrPointOfInterestMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPointOfInterestMP1::Load(SLdrPointOfInterestMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa77953d8:
      SLdrScannable_MP1Typedef::Load(to.mScannable, in, context);
      break;
    case 0x7220c666:
      to.mPointSize = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPointOfInterestMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa77953d8:
      size += SLdrScannable_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPointOfInterestMP1::DeepCopyTo(const SLdrPointOfInterestMP1& from, SLdrPointOfInterestMP1& to) {
  SLdrScannable_MP1Typedef::DeepCopyTo(from.mScannable, to.mScannable);
  to.mPointSize = from.mPointSize;
}

SLdrPointOfInterestMP1 SLdrPointOfInterestMP1::MakeCopy(const SLdrPointOfInterestMP1& from) {
  SLdrPointOfInterestMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPointOfInterestMP1);
