// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCommonPositioningData.hpp"

SLdrCommonPositioningData::SLdrCommonPositioningData()
: mLogicType(CDataEnumValue::Invalid()) {}

SLdrCommonPositioningData::~SLdrCommonPositioningData() {}

void SLdrCommonPositioningData::Load(SLdrCommonPositioningData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xea24e54a:
      to.mLogicType = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCommonPositioningData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCommonPositioningData::DeepCopyTo(const SLdrCommonPositioningData& from, SLdrCommonPositioningData& to) {
  to.mLogicType = from.mLogicType;
}

SLdrCommonPositioningData SLdrCommonPositioningData::MakeCopy(const SLdrCommonPositioningData& from) {
  SLdrCommonPositioningData copy;
  DeepCopyTo(from, copy);
  return copy;
}
