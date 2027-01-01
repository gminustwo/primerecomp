// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureBase.hpp"

SLdrCreatureBase::SLdrCreatureBase() {}

SLdrCreatureBase::~SLdrCreatureBase() {}

void SLdrCreatureBase::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureBase::Load(SLdrCreatureBase& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCreatureBase::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureBase::DeepCopyTo(const SLdrCreatureBase& from, SLdrCreatureBase& to) {
}

SLdrCreatureBase SLdrCreatureBase::MakeCopy(const SLdrCreatureBase& from) {
  SLdrCreatureBase copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureBase);
