// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMaterialType.hpp"

SLdrMaterialType::SLdrMaterialType()
: mMaterialTypeEnum(ELdrMaterialTypeEnum(0)) {}

SLdrMaterialType::~SLdrMaterialType() {}

void SLdrMaterialType::Load(SLdrMaterialType& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf088536e:
      to.mMaterialTypeEnum = LdrToEnum_MaterialTypeEnum(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMaterialType::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMaterialType::DeepCopyTo(const SLdrMaterialType& from, SLdrMaterialType& to) {
  to.mMaterialTypeEnum = from.mMaterialTypeEnum;
}

SLdrMaterialType SLdrMaterialType::MakeCopy(const SLdrMaterialType& from) {
  SLdrMaterialType copy;
  DeepCopyTo(from, copy);
  return copy;
}
