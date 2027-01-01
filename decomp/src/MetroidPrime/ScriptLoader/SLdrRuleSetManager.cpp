// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRuleSetManager.hpp"

SLdrRuleSetManager::SLdrRuleSetManager() {}

SLdrRuleSetManager::~SLdrRuleSetManager() {}

void SLdrRuleSetManager::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRuleSetManager::Load(SLdrRuleSetManager& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5d4c90cb:
      to.x8_ = NScriptLoader::LoadTypedef< SLdrCreatureRuleSetData >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRuleSetManager::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5d4c90cb:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRuleSetManager::DeepCopyTo(const SLdrRuleSetManager& from, SLdrRuleSetManager& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrRuleSetManager SLdrRuleSetManager::MakeCopy(const SLdrRuleSetManager& from) {
  SLdrRuleSetManager copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRuleSetManager);
