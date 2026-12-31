// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterMaterials.hpp"

SLdrCollisionFilterMaterials::SLdrCollisionFilterMaterials() {}

SLdrCollisionFilterMaterials::~SLdrCollisionFilterMaterials() {}

void SLdrCollisionFilterMaterials::Load(SLdrCollisionFilterMaterials& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3bd163bf:
      SLdrCollisionFilters::Load(to.mCollisionFilters, in, context);
      break;
    case 0xe533a6eb:
      SLdrCollisionBehaviors::Load(to.mCollisionBehaviors, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionFilterMaterials::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3bd163bf:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0xe533a6eb:
      size += SLdrCollisionBehaviors::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCollisionFilterMaterials::DeepCopyTo(const SLdrCollisionFilterMaterials& from, SLdrCollisionFilterMaterials& to) {
  SLdrCollisionFilters::DeepCopyTo(from.mCollisionFilters, to.mCollisionFilters);
  SLdrCollisionBehaviors::DeepCopyTo(from.mCollisionBehaviors, to.mCollisionBehaviors);
}

SLdrCollisionFilterMaterials SLdrCollisionFilterMaterials::MakeCopy(const SLdrCollisionFilterMaterials& from) {
  SLdrCollisionFilterMaterials copy;
  DeepCopyTo(from, copy);
  return copy;
}
