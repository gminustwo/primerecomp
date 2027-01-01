// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSelectorRandomAction.hpp"

SLdrCreatureActionSelectorRandomAction::SLdrCreatureActionSelectorRandomAction()
: mAction(CDataEnumValue::Invalid()) {}

SLdrCreatureActionSelectorRandomAction::~SLdrCreatureActionSelectorRandomAction() {}

void SLdrCreatureActionSelectorRandomAction::Load(SLdrCreatureActionSelectorRandomAction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x080af6a0:
      to.mAction = CDataEnumValue(in);
      break;
    case 0xef1ad904:
      NScriptLoader::LoadStructures(to.mChances, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionSelectorRandomAction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xef1ad904:
      NScriptLoader::AddListSize< SLdrCreatureActionSelectorRandomActionChance >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionSelectorRandomAction::DeepCopyTo(const SLdrCreatureActionSelectorRandomAction& from, SLdrCreatureActionSelectorRandomAction& to) {
  to.mAction = from.mAction;
  NScriptLoader::DeepCopy(from.mChances, to.mChances);
}

SLdrCreatureActionSelectorRandomAction SLdrCreatureActionSelectorRandomAction::MakeCopy(const SLdrCreatureActionSelectorRandomAction& from) {
  SLdrCreatureActionSelectorRandomAction copy;
  DeepCopyTo(from, copy);
  return copy;
}
