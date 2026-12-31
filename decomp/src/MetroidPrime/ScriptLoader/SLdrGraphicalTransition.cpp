// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGraphicalTransition.hpp"

SLdrGraphicalTransition::SLdrGraphicalTransition() {}

SLdrGraphicalTransition::~SLdrGraphicalTransition() {}

void SLdrGraphicalTransition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGraphicalTransition::Load(SLdrGraphicalTransition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcfd6ba83:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGraphicalTransition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcfd6ba83:
      NScriptLoader::AddListSize< SLdrTransitionOnTime >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGraphicalTransition::DeepCopyTo(const SLdrGraphicalTransition& from, SLdrGraphicalTransition& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrGraphicalTransition SLdrGraphicalTransition::MakeCopy(const SLdrGraphicalTransition& from) {
  SLdrGraphicalTransition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGraphicalTransition);
