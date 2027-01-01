// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorActionConditionalData.hpp"

SLdrActorActionConditionalData::SLdrActorActionConditionalData()
: mActionIndex(0)
, mCondition(0) {}

SLdrActorActionConditionalData::~SLdrActorActionConditionalData() {}

void SLdrActorActionConditionalData::Load(SLdrActorActionConditionalData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf5efea01:
      to.mActionIndex = in.ReadInt32();
      break;
    case 0xc7781bbc:
      to.mCondition = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorActionConditionalData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorActionConditionalData::DeepCopyTo(const SLdrActorActionConditionalData& from, SLdrActorActionConditionalData& to) {
  to.mActionIndex = from.mActionIndex;
  to.mCondition = from.mCondition;
}

SLdrActorActionConditionalData SLdrActorActionConditionalData::MakeCopy(const SLdrActorActionConditionalData& from) {
  SLdrActorActionConditionalData copy;
  DeepCopyTo(from, copy);
  return copy;
}
