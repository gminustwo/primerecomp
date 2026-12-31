// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBoolToRealMap.hpp"

SLdrBoolToRealMap::SLdrBoolToRealMap()
: x8_(0.0f)
, xc_(1.0f) {}

SLdrBoolToRealMap::~SLdrBoolToRealMap() {}

void SLdrBoolToRealMap::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBoolToRealMap::Load(SLdrBoolToRealMap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4e040312:
      to.x8_ = in.ReadReal32();
      break;
    case 0x33f4c5fd:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBoolToRealMap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBoolToRealMap::DeepCopyTo(const SLdrBoolToRealMap& from, SLdrBoolToRealMap& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrBoolToRealMap SLdrBoolToRealMap::MakeCopy(const SLdrBoolToRealMap& from) {
  SLdrBoolToRealMap copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBoolToRealMap);
