// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDistanceCompareGroup.hpp"

SLdrDistanceCompareGroup::SLdrDistanceCompareGroup() {}

SLdrDistanceCompareGroup::~SLdrDistanceCompareGroup() {}

void SLdrDistanceCompareGroup::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDistanceCompareGroup::Load(SLdrDistanceCompareGroup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDistanceCompareGroup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDistanceCompareGroup::DeepCopyTo(const SLdrDistanceCompareGroup& from, SLdrDistanceCompareGroup& to) {
}

SLdrDistanceCompareGroup SLdrDistanceCompareGroup::MakeCopy(const SLdrDistanceCompareGroup& from) {
  SLdrDistanceCompareGroup copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDistanceCompareGroup);
