// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMaterialDataOverride.hpp"

SLdrMaterialDataOverride::SLdrMaterialDataOverride()
: x0_(CObjectId::Invalid())
, x10_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x20_(CObjectId::Invalid())
, mMaterialDataOverrideType(ELdrMaterialDataOverrideType(0))
, mMaterialDataOverrideTexture2DChoice(ELdrMaterialDataOverrideTexture2DChoice(3))
, x38_(0)
, mMaterialDataOverrideColorChoice(ELdrMaterialDataOverrideColorChoice(0))
, mMaterialDataOverrideTextureCubeChoice(ELdrMaterialDataOverrideTextureCubeChoice(0)) {}

SLdrMaterialDataOverride::~SLdrMaterialDataOverride() {}

void SLdrMaterialDataOverride::Load(SLdrMaterialDataOverride& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9dc78224:
      to.x0_ = CObjectId(in);
      break;
    case 0xa68b9b68:
      to.x10_ = CColor4f(in);
      break;
    case 0xa7bb1bba:
      to.x20_ = CObjectId(in);
      break;
    case 0xe121cdef:
      to.mMaterialDataOverrideType = LdrToEnum_MaterialDataOverrideType(in);
      break;
    case 0xd08135ef:
      to.mMaterialDataOverrideTexture2DChoice = LdrToEnum_MaterialDataOverrideTexture2DChoice(in);
      break;
    case 0xcc1f256e:
      to.x38_ = in.ReadUint32();
      break;
    case 0x6440477e:
      to.mMaterialDataOverrideColorChoice = LdrToEnum_MaterialDataOverrideColorChoice(in);
      break;
    case 0x370915e1:
      to.mMaterialDataOverrideTextureCubeChoice = LdrToEnum_MaterialDataOverrideTextureCubeChoice(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMaterialDataOverride::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMaterialDataOverride::DeepCopyTo(const SLdrMaterialDataOverride& from, SLdrMaterialDataOverride& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.mMaterialDataOverrideType = from.mMaterialDataOverrideType;
  to.mMaterialDataOverrideTexture2DChoice = from.mMaterialDataOverrideTexture2DChoice;
  to.x38_ = from.x38_;
  to.mMaterialDataOverrideColorChoice = from.mMaterialDataOverrideColorChoice;
  to.mMaterialDataOverrideTextureCubeChoice = from.mMaterialDataOverrideTextureCubeChoice;
}

SLdrMaterialDataOverride SLdrMaterialDataOverride::MakeCopy(const SLdrMaterialDataOverride& from) {
  SLdrMaterialDataOverride copy;
  DeepCopyTo(from, copy);
  return copy;
}
