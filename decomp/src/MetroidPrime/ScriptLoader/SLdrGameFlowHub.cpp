// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameFlowHub.hpp"

SLdrGameFlowHub::SLdrGameFlowHub() {}

SLdrGameFlowHub::~SLdrGameFlowHub() {}

void SLdrGameFlowHub::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGameFlowHub::Load(SLdrGameFlowHub& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrGameFlowHub::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameFlowHub::DeepCopyTo(const SLdrGameFlowHub& from, SLdrGameFlowHub& to) {
}

SLdrGameFlowHub SLdrGameFlowHub::MakeCopy(const SLdrGameFlowHub& from) {
  SLdrGameFlowHub copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGameFlowHub);
