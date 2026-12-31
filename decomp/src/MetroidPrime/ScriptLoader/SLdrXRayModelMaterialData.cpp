// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrXRayModelMaterialData.hpp"

SLdrXRayModelMaterialData::SLdrXRayModelMaterialData()
: x0_(CObjectId::Invalid()) {}

SLdrXRayModelMaterialData::~SLdrXRayModelMaterialData() {}

void SLdrXRayModelMaterialData::Load(SLdrXRayModelMaterialData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xff0c5bf8:
      to.x0_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrXRayModelMaterialData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrXRayModelMaterialData::DeepCopyTo(const SLdrXRayModelMaterialData& from, SLdrXRayModelMaterialData& to) {
  to.x0_ = from.x0_;
}

SLdrXRayModelMaterialData SLdrXRayModelMaterialData::MakeCopy(const SLdrXRayModelMaterialData& from) {
  SLdrXRayModelMaterialData copy;
  DeepCopyTo(from, copy);
  return copy;
}
