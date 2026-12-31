// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAdapterManager.hpp"

SLdrAdapterManager::SLdrAdapterManager() {}

SLdrAdapterManager::~SLdrAdapterManager() {}

void SLdrAdapterManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAdapterManager::Load(SLdrAdapterManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAdapterManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAdapterManager::DeepCopyTo(const SLdrAdapterManager& from, SLdrAdapterManager& to) {
}

SLdrAdapterManager SLdrAdapterManager::MakeCopy(const SLdrAdapterManager& from) {
  SLdrAdapterManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAdapterManager);
