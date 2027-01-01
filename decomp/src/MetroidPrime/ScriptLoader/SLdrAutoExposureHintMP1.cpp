// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAutoExposureHintMP1.hpp"

SLdrAutoExposureHintMP1::SLdrAutoExposureHintMP1() {}

SLdrAutoExposureHintMP1::~SLdrAutoExposureHintMP1() {}

void SLdrAutoExposureHintMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAutoExposureHintMP1::Load(SLdrAutoExposureHintMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAutoExposureHintMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAutoExposureHintMP1::DeepCopyTo(const SLdrAutoExposureHintMP1& from, SLdrAutoExposureHintMP1& to) {
}

SLdrAutoExposureHintMP1 SLdrAutoExposureHintMP1::MakeCopy(const SLdrAutoExposureHintMP1& from) {
  SLdrAutoExposureHintMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAutoExposureHintMP1);
