// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFootprintData.hpp"

SLdrFootprintData::SLdrFootprintData()
: mMaterialTypeEnum(ELdrMaterialTypeEnum(0)) {}

SLdrFootprintData::~SLdrFootprintData() {}

void SLdrFootprintData::Load(SLdrFootprintData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8108383d:
      SLdrFootprintRenderData::Load(to.mFootprintRenderData, in, context);
      break;
    case 0x43e50c21:
      SLdrFootprintFadeOutData::Load(to.mFootprintFadeOutData, in, context);
      break;
    case 0x0d5071dd:
      to.mMaterialTypeEnum = LdrToEnum_MaterialTypeEnum(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFootprintData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8108383d:
      size += SLdrFootprintRenderData::CalculateAllocatedMemorySize(in);
      break;
    case 0x43e50c21:
      size += SLdrFootprintFadeOutData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFootprintData::DeepCopyTo(const SLdrFootprintData& from, SLdrFootprintData& to) {
  SLdrFootprintRenderData::DeepCopyTo(from.mFootprintRenderData, to.mFootprintRenderData);
  SLdrFootprintFadeOutData::DeepCopyTo(from.mFootprintFadeOutData, to.mFootprintFadeOutData);
  to.mMaterialTypeEnum = from.mMaterialTypeEnum;
}

SLdrFootprintData SLdrFootprintData::MakeCopy(const SLdrFootprintData& from) {
  SLdrFootprintData copy;
  DeepCopyTo(from, copy);
  return copy;
}
