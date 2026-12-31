// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRuleSetData.hpp"

SLdrRuleSetData::SLdrRuleSetData() {}

SLdrRuleSetData::~SLdrRuleSetData() {}

void SLdrRuleSetData::Load(SLdrRuleSetData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfc22ad62:
      NScriptLoader::LoadValues(to.x0_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRuleSetData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfc22ad62:
      NScriptLoader::AddValuesSize< CObjectId >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRuleSetData::DeepCopyTo(const SLdrRuleSetData& from, SLdrRuleSetData& to) {
  to.x0_ = from.x0_;
}

SLdrRuleSetData SLdrRuleSetData::MakeCopy(const SLdrRuleSetData& from) {
  SLdrRuleSetData copy;
  DeepCopyTo(from, copy);
  return copy;
}
