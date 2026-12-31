// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSelectorRandomActionChance.hpp"

SLdrCreatureActionSelectorRandomActionChance::SLdrCreatureActionSelectorRandomActionChance()
: mWeight(1.0f) {}

SLdrCreatureActionSelectorRandomActionChance::~SLdrCreatureActionSelectorRandomActionChance() {}

void SLdrCreatureActionSelectorRandomActionChance::Load(SLdrCreatureActionSelectorRandomActionChance& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa33eb60f:
      to.mCondition = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xc2a6d3b2:
      to.mWeight = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionSelectorRandomActionChance::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa33eb60f:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionSelectorRandomActionChance::DeepCopyTo(const SLdrCreatureActionSelectorRandomActionChance& from, SLdrCreatureActionSelectorRandomActionChance& to) {
  NScriptLoader::DeepCopy(from.mCondition, to.mCondition);
  to.mWeight = from.mWeight;
}

SLdrCreatureActionSelectorRandomActionChance SLdrCreatureActionSelectorRandomActionChance::MakeCopy(const SLdrCreatureActionSelectorRandomActionChance& from) {
  SLdrCreatureActionSelectorRandomActionChance copy;
  DeepCopyTo(from, copy);
  return copy;
}
