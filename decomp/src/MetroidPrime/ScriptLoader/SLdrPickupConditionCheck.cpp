// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupConditionCheck.hpp"

SLdrPickupConditionCheck::SLdrPickupConditionCheck() {}

SLdrPickupConditionCheck::~SLdrPickupConditionCheck() {}

void SLdrPickupConditionCheck::Load(SLdrPickupConditionCheck& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8163738a:
      NScriptLoader::LoadStructures(to.mTests, in, context);
      break;
    case 0xd4db8259:
      NScriptLoader::LoadStructures(to.mProbabilities, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupConditionCheck::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8163738a:
      NScriptLoader::AddListSize< SLdrRelayConditionalTest >(size, in);
      break;
    case 0xd4db8259:
      NScriptLoader::AddListSize< SLdrPickupProbability >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPickupConditionCheck::DeepCopyTo(const SLdrPickupConditionCheck& from, SLdrPickupConditionCheck& to) {
  NScriptLoader::DeepCopy(from.mTests, to.mTests);
  NScriptLoader::DeepCopy(from.mProbabilities, to.mProbabilities);
}

SLdrPickupConditionCheck SLdrPickupConditionCheck::MakeCopy(const SLdrPickupConditionCheck& from) {
  SLdrPickupConditionCheck copy;
  DeepCopyTo(from, copy);
  return copy;
}
