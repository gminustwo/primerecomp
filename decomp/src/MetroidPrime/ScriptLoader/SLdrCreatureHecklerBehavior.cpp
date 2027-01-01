// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureHecklerBehavior.hpp"

SLdrCreatureHecklerBehavior::SLdrCreatureHecklerBehavior() {}

SLdrCreatureHecklerBehavior::~SLdrCreatureHecklerBehavior() {}

void SLdrCreatureHecklerBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureHecklerBehavior::Load(SLdrCreatureHecklerBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9c3b878d:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureHecklerBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9c3b878d:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureHecklerBehavior::DeepCopyTo(const SLdrCreatureHecklerBehavior& from, SLdrCreatureHecklerBehavior& to) {
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
}

SLdrCreatureHecklerBehavior SLdrCreatureHecklerBehavior::MakeCopy(const SLdrCreatureHecklerBehavior& from) {
  SLdrCreatureHecklerBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureHecklerBehavior);
