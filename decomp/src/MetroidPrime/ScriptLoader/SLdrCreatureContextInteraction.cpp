// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureContextInteraction.hpp"

SLdrCreatureContextInteraction::SLdrCreatureContextInteraction() {}

SLdrCreatureContextInteraction::~SLdrCreatureContextInteraction() {}

void SLdrCreatureContextInteraction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureContextInteraction::Load(SLdrCreatureContextInteraction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1fe775c2:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureContextInteraction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1fe775c2:
      NScriptLoader::AddListSize< SLdrCreatureContextInteractionDefinition >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureContextInteraction::DeepCopyTo(const SLdrCreatureContextInteraction& from, SLdrCreatureContextInteraction& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrCreatureContextInteraction SLdrCreatureContextInteraction::MakeCopy(const SLdrCreatureContextInteraction& from) {
  SLdrCreatureContextInteraction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureContextInteraction);
