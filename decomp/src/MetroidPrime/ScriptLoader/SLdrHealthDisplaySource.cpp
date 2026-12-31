// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHealthDisplaySource.hpp"

SLdrHealthDisplaySource::SLdrHealthDisplaySource() {}

SLdrHealthDisplaySource::~SLdrHealthDisplaySource() {}

void SLdrHealthDisplaySource::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHealthDisplaySource::Load(SLdrHealthDisplaySource& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrHealthDisplaySource::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHealthDisplaySource::DeepCopyTo(const SLdrHealthDisplaySource& from, SLdrHealthDisplaySource& to) {
}

SLdrHealthDisplaySource SLdrHealthDisplaySource::MakeCopy(const SLdrHealthDisplaySource& from) {
  SLdrHealthDisplaySource copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrHealthDisplaySource);
