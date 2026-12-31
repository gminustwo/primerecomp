// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlSchemeAccessor.hpp"

SLdrControlSchemeAccessor::SLdrControlSchemeAccessor() {}

SLdrControlSchemeAccessor::~SLdrControlSchemeAccessor() {}

void SLdrControlSchemeAccessor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlSchemeAccessor::Load(SLdrControlSchemeAccessor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrControlSchemeAccessor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlSchemeAccessor::DeepCopyTo(const SLdrControlSchemeAccessor& from, SLdrControlSchemeAccessor& to) {
}

SLdrControlSchemeAccessor SLdrControlSchemeAccessor::MakeCopy(const SLdrControlSchemeAccessor& from) {
  SLdrControlSchemeAccessor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlSchemeAccessor);
