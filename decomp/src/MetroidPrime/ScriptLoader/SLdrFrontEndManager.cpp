// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFrontEndManager.hpp"

SLdrFrontEndManager::SLdrFrontEndManager() {}

SLdrFrontEndManager::~SLdrFrontEndManager() {}

void SLdrFrontEndManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFrontEndManager::Load(SLdrFrontEndManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrFrontEndManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFrontEndManager::DeepCopyTo(const SLdrFrontEndManager& from, SLdrFrontEndManager& to) {
}

SLdrFrontEndManager SLdrFrontEndManager::MakeCopy(const SLdrFrontEndManager& from) {
  SLdrFrontEndManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFrontEndManager);
