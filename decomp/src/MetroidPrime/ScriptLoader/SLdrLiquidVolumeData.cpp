// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLiquidVolumeData.hpp"

SLdrLiquidVolumeData::SLdrLiquidVolumeData()
: x0_(CDataEnumValue::Invalid())
, mMaterialTypeEnum(ELdrMaterialTypeEnum(0))
, x7c_(4.0f)
, x80_(false) {}

SLdrLiquidVolumeData::~SLdrLiquidVolumeData() {}

void SLdrLiquidVolumeData::Load(SLdrLiquidVolumeData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7afc9f8f:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0x0350102c:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x43f77f0a:
      to.x40_.AssignFromStream(in, context.GetArena());
      break;
    case 0x0261247e:
      to.mMaterialTypeEnum = LdrToEnum_MaterialTypeEnum(in);
      break;
    case 0x2acfc87c:
      to.x7c_ = in.ReadReal32();
      break;
    case 0x767128c8:
      to.x80_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLiquidVolumeData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0350102c:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x43f77f0a:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLiquidVolumeData::DeepCopyTo(const SLdrLiquidVolumeData& from, SLdrLiquidVolumeData& to) {
  to.x0_ = from.x0_;
  to.x8_ = from.x8_;
  to.x40_ = from.x40_;
  to.mMaterialTypeEnum = from.mMaterialTypeEnum;
  to.x7c_ = from.x7c_;
  to.x80_ = from.x80_;
}

SLdrLiquidVolumeData SLdrLiquidVolumeData::MakeCopy(const SLdrLiquidVolumeData& from) {
  SLdrLiquidVolumeData copy;
  DeepCopyTo(from, copy);
  return copy;
}
