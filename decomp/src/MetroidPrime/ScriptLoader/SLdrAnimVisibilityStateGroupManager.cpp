// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimVisibilityStateGroupManager.hpp"

SLdrAnimVisibilityStateGroupManager::SLdrAnimVisibilityStateGroupManager() {}

SLdrAnimVisibilityStateGroupManager::~SLdrAnimVisibilityStateGroupManager() {}

void SLdrAnimVisibilityStateGroupManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimVisibilityStateGroupManager::Load(SLdrAnimVisibilityStateGroupManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xebff2fec:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimVisibilityStateGroupManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xebff2fec:
      NScriptLoader::AddListSize< SLdrAnimVisibilityStateDataGroup >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnimVisibilityStateGroupManager::DeepCopyTo(const SLdrAnimVisibilityStateGroupManager& from, SLdrAnimVisibilityStateGroupManager& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrAnimVisibilityStateGroupManager SLdrAnimVisibilityStateGroupManager::MakeCopy(const SLdrAnimVisibilityStateGroupManager& from) {
  SLdrAnimVisibilityStateGroupManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimVisibilityStateGroupManager);
