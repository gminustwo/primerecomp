// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedOcclusionVolumeMP1.hpp"

SLdrScriptedOcclusionVolumeMP1::SLdrScriptedOcclusionVolumeMP1() {}

SLdrScriptedOcclusionVolumeMP1::~SLdrScriptedOcclusionVolumeMP1() {}

void SLdrScriptedOcclusionVolumeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScriptedOcclusionVolumeMP1::Load(SLdrScriptedOcclusionVolumeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrScriptedOcclusionVolumeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedOcclusionVolumeMP1::DeepCopyTo(const SLdrScriptedOcclusionVolumeMP1& from, SLdrScriptedOcclusionVolumeMP1& to) {
}

SLdrScriptedOcclusionVolumeMP1 SLdrScriptedOcclusionVolumeMP1::MakeCopy(const SLdrScriptedOcclusionVolumeMP1& from) {
  SLdrScriptedOcclusionVolumeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScriptedOcclusionVolumeMP1);
