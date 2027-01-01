// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWorldTransition.hpp"

SLdrWorldTransition::SLdrWorldTransition() {}

SLdrWorldTransition::~SLdrWorldTransition() {}

void SLdrWorldTransition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWorldTransition::Load(SLdrWorldTransition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrWorldTransition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWorldTransition::DeepCopyTo(const SLdrWorldTransition& from, SLdrWorldTransition& to) {
}

SLdrWorldTransition SLdrWorldTransition::MakeCopy(const SLdrWorldTransition& from) {
  SLdrWorldTransition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWorldTransition);
