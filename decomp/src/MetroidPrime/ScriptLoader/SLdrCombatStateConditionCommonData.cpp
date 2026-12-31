// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCombatStateConditionCommonData.hpp"

SLdrCombatStateConditionCommonData::SLdrCombatStateConditionCommonData()
: x0_(CDataEnumValue::Invalid()) {}

SLdrCombatStateConditionCommonData::~SLdrCombatStateConditionCommonData() {}

void SLdrCombatStateConditionCommonData::Load(SLdrCombatStateConditionCommonData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3c228cbc:
      to.x0_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCombatStateConditionCommonData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCombatStateConditionCommonData::DeepCopyTo(const SLdrCombatStateConditionCommonData& from, SLdrCombatStateConditionCommonData& to) {
  to.x0_ = from.x0_;
}

SLdrCombatStateConditionCommonData SLdrCombatStateConditionCommonData::MakeCopy(const SLdrCombatStateConditionCommonData& from) {
  SLdrCombatStateConditionCommonData copy;
  DeepCopyTo(from, copy);
  return copy;
}
