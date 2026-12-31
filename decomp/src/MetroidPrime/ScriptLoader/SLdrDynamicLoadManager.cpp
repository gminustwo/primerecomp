// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicLoadManager.hpp"

SLdrDynamicLoadManager::SLdrDynamicLoadManager() {}

SLdrDynamicLoadManager::~SLdrDynamicLoadManager() {}

void SLdrDynamicLoadManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDynamicLoadManager::Load(SLdrDynamicLoadManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDynamicLoadManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicLoadManager::DeepCopyTo(const SLdrDynamicLoadManager& from, SLdrDynamicLoadManager& to) {
}

SLdrDynamicLoadManager SLdrDynamicLoadManager::MakeCopy(const SLdrDynamicLoadManager& from) {
  SLdrDynamicLoadManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDynamicLoadManager);
