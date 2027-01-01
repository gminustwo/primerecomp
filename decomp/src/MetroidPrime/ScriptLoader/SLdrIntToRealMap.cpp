// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIntToRealMap.hpp"

SLdrIntToRealMap::SLdrIntToRealMap() {}

SLdrIntToRealMap::~SLdrIntToRealMap() {}

void SLdrIntToRealMap::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrIntToRealMap::Load(SLdrIntToRealMap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x12d4fa2e:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIntToRealMap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x12d4fa2e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrIntToRealMap::DeepCopyTo(const SLdrIntToRealMap& from, SLdrIntToRealMap& to) {
  to.mSpline = from.mSpline;
}

SLdrIntToRealMap SLdrIntToRealMap::MakeCopy(const SLdrIntToRealMap& from) {
  SLdrIntToRealMap copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrIntToRealMap);
