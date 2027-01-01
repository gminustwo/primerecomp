// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAIPostCommonData.hpp"

SLdrAIPostCommonData::SLdrAIPostCommonData() {}

SLdrAIPostCommonData::~SLdrAIPostCommonData() {}

void SLdrAIPostCommonData::Load(SLdrAIPostCommonData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x83272feb:
      NScriptLoader::LoadValues(to.mTypes, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAIPostCommonData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x83272feb:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAIPostCommonData::DeepCopyTo(const SLdrAIPostCommonData& from, SLdrAIPostCommonData& to) {
  to.mTypes = from.mTypes;
}

SLdrAIPostCommonData SLdrAIPostCommonData::MakeCopy(const SLdrAIPostCommonData& from) {
  SLdrAIPostCommonData copy;
  DeepCopyTo(from, copy);
  return copy;
}
