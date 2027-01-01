// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionMaterial.hpp"

SLdrCollisionMaterial::SLdrCollisionMaterial()
: mMaterialTypeEnum(ELdrMaterialTypeEnum(0))
, mWorldTypeEnum(ELdrWorldTypeEnum(0)) {}

SLdrCollisionMaterial::~SLdrCollisionMaterial() {}

void SLdrCollisionMaterial::Load(SLdrCollisionMaterial& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3bf26570:
      SLdrCollisionBehaviors::Load(to.mCollisionBehaviors, in, context);
      break;
    case 0xdc700c1e:
      SLdrCollisionFilters::Load(to.mCollisionFilters, in, context);
      break;
    case 0x7c60a2ee:
      to.mMaterialTypeEnum = LdrToEnum_MaterialTypeEnum(in);
      break;
    case 0x977f9bcf:
      to.mWorldTypeEnum = LdrToEnum_WorldTypeEnum(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionMaterial::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3bf26570:
      size += SLdrCollisionBehaviors::CalculateAllocatedMemorySize(in);
      break;
    case 0xdc700c1e:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCollisionMaterial::DeepCopyTo(const SLdrCollisionMaterial& from, SLdrCollisionMaterial& to) {
  SLdrCollisionBehaviors::DeepCopyTo(from.mCollisionBehaviors, to.mCollisionBehaviors);
  SLdrCollisionFilters::DeepCopyTo(from.mCollisionFilters, to.mCollisionFilters);
  to.mMaterialTypeEnum = from.mMaterialTypeEnum;
  to.mWorldTypeEnum = from.mWorldTypeEnum;
}

SLdrCollisionMaterial SLdrCollisionMaterial::MakeCopy(const SLdrCollisionMaterial& from) {
  SLdrCollisionMaterial copy;
  DeepCopyTo(from, copy);
  return copy;
}
