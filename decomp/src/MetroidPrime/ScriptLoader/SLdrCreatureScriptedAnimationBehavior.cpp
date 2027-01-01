// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureScriptedAnimationBehavior.hpp"

SLdrCreatureScriptedAnimationBehavior::SLdrCreatureScriptedAnimationBehavior() {}

SLdrCreatureScriptedAnimationBehavior::~SLdrCreatureScriptedAnimationBehavior() {}

void SLdrCreatureScriptedAnimationBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureScriptedAnimationBehavior::Load(SLdrCreatureScriptedAnimationBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCreatureScriptedAnimationBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureScriptedAnimationBehavior::DeepCopyTo(const SLdrCreatureScriptedAnimationBehavior& from, SLdrCreatureScriptedAnimationBehavior& to) {
}

SLdrCreatureScriptedAnimationBehavior SLdrCreatureScriptedAnimationBehavior::MakeCopy(const SLdrCreatureScriptedAnimationBehavior& from) {
  SLdrCreatureScriptedAnimationBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureScriptedAnimationBehavior);
