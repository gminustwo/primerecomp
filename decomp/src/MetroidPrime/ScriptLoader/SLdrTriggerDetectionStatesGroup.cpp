// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerDetectionStatesGroup.hpp"

SLdrTriggerDetectionStatesGroup::SLdrTriggerDetectionStatesGroup()
: mUseWantedStates(false)
, mUseUnwantedStates(false) {}

SLdrTriggerDetectionStatesGroup::~SLdrTriggerDetectionStatesGroup() {}

void SLdrTriggerDetectionStatesGroup::Load(SLdrTriggerDetectionStatesGroup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4711b306:
      to.mWantedStates = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xacee33a3:
      to.mUnwantedStates = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x9c0358ca:
      to.mUseWantedStates = in.ReadBool();
      break;
    case 0x5e7ea9a7:
      to.mUseUnwantedStates = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerDetectionStatesGroup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4711b306:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xacee33a3:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTriggerDetectionStatesGroup::DeepCopyTo(const SLdrTriggerDetectionStatesGroup& from, SLdrTriggerDetectionStatesGroup& to) {
  NScriptLoader::DeepCopy(from.mWantedStates, to.mWantedStates);
  NScriptLoader::DeepCopy(from.mUnwantedStates, to.mUnwantedStates);
  to.mUseWantedStates = from.mUseWantedStates;
  to.mUseUnwantedStates = from.mUseUnwantedStates;
}

SLdrTriggerDetectionStatesGroup SLdrTriggerDetectionStatesGroup::MakeCopy(const SLdrTriggerDetectionStatesGroup& from) {
  SLdrTriggerDetectionStatesGroup copy;
  DeepCopyTo(from, copy);
  return copy;
}
