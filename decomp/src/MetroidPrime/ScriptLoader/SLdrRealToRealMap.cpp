// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealToRealMap.hpp"

SLdrRealToRealMap::SLdrRealToRealMap() {}

SLdrRealToRealMap::~SLdrRealToRealMap() {}

void SLdrRealToRealMap::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRealToRealMap::Load(SLdrRealToRealMap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3564fbeb:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealToRealMap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3564fbeb:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRealToRealMap::DeepCopyTo(const SLdrRealToRealMap& from, SLdrRealToRealMap& to) {
  to.mSpline = from.mSpline;
}

SLdrRealToRealMap SLdrRealToRealMap::MakeCopy(const SLdrRealToRealMap& from) {
  SLdrRealToRealMap copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRealToRealMap);
