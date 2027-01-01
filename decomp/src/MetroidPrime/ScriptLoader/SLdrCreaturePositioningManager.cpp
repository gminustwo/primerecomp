// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreaturePositioningManager.hpp"

SLdrCreaturePositioningManager::SLdrCreaturePositioningManager() {}

SLdrCreaturePositioningManager::~SLdrCreaturePositioningManager() {}

void SLdrCreaturePositioningManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreaturePositioningManager::Load(SLdrCreaturePositioningManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCreaturePositioningManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreaturePositioningManager::DeepCopyTo(const SLdrCreaturePositioningManager& from, SLdrCreaturePositioningManager& to) {
}

SLdrCreaturePositioningManager SLdrCreaturePositioningManager::MakeCopy(const SLdrCreaturePositioningManager& from) {
  SLdrCreaturePositioningManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreaturePositioningManager);
