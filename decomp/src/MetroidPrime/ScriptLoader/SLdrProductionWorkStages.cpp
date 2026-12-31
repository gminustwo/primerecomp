// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProductionWorkStages.hpp"

SLdrProductionWorkStages::SLdrProductionWorkStages()
: x0_(CDataEnumValue::Invalid())
, x4_(CDataEnumValue::Invalid())
, x8_(CDataEnumValue::Invalid())
, xc_(CDataEnumValue::Invalid())
, x10_(CDataEnumValue::Invalid())
, mProductionWorkStageEnum(ELdrProductionWorkStageEnum(0)) {}

SLdrProductionWorkStages::~SLdrProductionWorkStages() {}

void SLdrProductionWorkStages::Load(SLdrProductionWorkStages& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7b68b3a0:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xb9187c94:
      to.x4_ = CDataEnumValue(in);
      break;
    case 0x5ca42b9d:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x8333a604:
      to.xc_ = CDataEnumValue(in);
      break;
    case 0xec5d9069:
      to.x10_ = CDataEnumValue(in);
      break;
    case 0x113f9ce1:
      to.mProductionWorkStageEnum = LdrToEnum_ProductionWorkStageEnum(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProductionWorkStages::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProductionWorkStages::DeepCopyTo(const SLdrProductionWorkStages& from, SLdrProductionWorkStages& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.mProductionWorkStageEnum = from.mProductionWorkStageEnum;
}

SLdrProductionWorkStages SLdrProductionWorkStages::MakeCopy(const SLdrProductionWorkStages& from) {
  SLdrProductionWorkStages copy;
  DeepCopyTo(from, copy);
  return copy;
}
