// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRoomOcclusionOverrideMP1.hpp"

SLdrRoomOcclusionOverrideMP1::SLdrRoomOcclusionOverrideMP1() {}

SLdrRoomOcclusionOverrideMP1::~SLdrRoomOcclusionOverrideMP1() {}

void SLdrRoomOcclusionOverrideMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRoomOcclusionOverrideMP1::Load(SLdrRoomOcclusionOverrideMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrRoomOcclusionOverrideMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRoomOcclusionOverrideMP1::DeepCopyTo(const SLdrRoomOcclusionOverrideMP1& from, SLdrRoomOcclusionOverrideMP1& to) {
}

SLdrRoomOcclusionOverrideMP1 SLdrRoomOcclusionOverrideMP1::MakeCopy(const SLdrRoomOcclusionOverrideMP1& from) {
  SLdrRoomOcclusionOverrideMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRoomOcclusionOverrideMP1);
