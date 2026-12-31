// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCommonAimTargetingData.hpp"

SLdrCommonAimTargetingData::SLdrCommonAimTargetingData()
: x0_(CDataEnumValue::Invalid()) {}

SLdrCommonAimTargetingData::~SLdrCommonAimTargetingData() {}

void SLdrCommonAimTargetingData::Load(SLdrCommonAimTargetingData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3ccf5a72:
      to.x0_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCommonAimTargetingData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCommonAimTargetingData::DeepCopyTo(const SLdrCommonAimTargetingData& from, SLdrCommonAimTargetingData& to) {
  to.x0_ = from.x0_;
}

SLdrCommonAimTargetingData SLdrCommonAimTargetingData::MakeCopy(const SLdrCommonAimTargetingData& from) {
  SLdrCommonAimTargetingData copy;
  DeepCopyTo(from, copy);
  return copy;
}
