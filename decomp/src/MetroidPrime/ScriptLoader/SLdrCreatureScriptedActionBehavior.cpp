// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureScriptedActionBehavior.hpp"

SLdrCreatureScriptedActionBehavior::SLdrCreatureScriptedActionBehavior() {}

SLdrCreatureScriptedActionBehavior::~SLdrCreatureScriptedActionBehavior() {}

void SLdrCreatureScriptedActionBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureScriptedActionBehavior::Load(SLdrCreatureScriptedActionBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCreatureScriptedActionBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureScriptedActionBehavior::DeepCopyTo(const SLdrCreatureScriptedActionBehavior& from, SLdrCreatureScriptedActionBehavior& to) {
}

SLdrCreatureScriptedActionBehavior SLdrCreatureScriptedActionBehavior::MakeCopy(const SLdrCreatureScriptedActionBehavior& from) {
  SLdrCreatureScriptedActionBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureScriptedActionBehavior);
