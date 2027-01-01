// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameFlowRelay.hpp"

SLdrGameFlowRelay::SLdrGameFlowRelay() {}

SLdrGameFlowRelay::~SLdrGameFlowRelay() {}

void SLdrGameFlowRelay::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGameFlowRelay::Load(SLdrGameFlowRelay& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrGameFlowRelay::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameFlowRelay::DeepCopyTo(const SLdrGameFlowRelay& from, SLdrGameFlowRelay& to) {
}

SLdrGameFlowRelay SLdrGameFlowRelay::MakeCopy(const SLdrGameFlowRelay& from) {
  SLdrGameFlowRelay copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGameFlowRelay);
