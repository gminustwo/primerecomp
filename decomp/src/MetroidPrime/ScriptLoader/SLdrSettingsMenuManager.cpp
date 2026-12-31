// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSettingsMenuManager.hpp"

SLdrSettingsMenuManager::SLdrSettingsMenuManager() {}

SLdrSettingsMenuManager::~SLdrSettingsMenuManager() {}

void SLdrSettingsMenuManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSettingsMenuManager::Load(SLdrSettingsMenuManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrSettingsMenuManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSettingsMenuManager::DeepCopyTo(const SLdrSettingsMenuManager& from, SLdrSettingsMenuManager& to) {
}

SLdrSettingsMenuManager SLdrSettingsMenuManager::MakeCopy(const SLdrSettingsMenuManager& from) {
  SLdrSettingsMenuManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSettingsMenuManager);
