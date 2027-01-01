// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileCollisionResponseData.hpp"

SLdrProjectileCollisionResponseData::SLdrProjectileCollisionResponseData()
: mProjectileCollisionEntityTypeFilter(ELdrProjectileCollisionEntityTypeFilter(0))
, x3c_(true) {}

SLdrProjectileCollisionResponseData::~SLdrProjectileCollisionResponseData() {}

void SLdrProjectileCollisionResponseData::Load(SLdrProjectileCollisionResponseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3441aa04:
      SLdrExplosionData::Load(to.mExplosionData, in, context);
      break;
    case 0x5bb37c51:
      to.mProjectileCollisionEntityTypeFilter = LdrToEnum_ProjectileCollisionEntityTypeFilter(in);
      break;
    case 0x95507586:
      to.x3c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileCollisionResponseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3441aa04:
      size += SLdrExplosionData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileCollisionResponseData::DeepCopyTo(const SLdrProjectileCollisionResponseData& from, SLdrProjectileCollisionResponseData& to) {
  SLdrExplosionData::DeepCopyTo(from.mExplosionData, to.mExplosionData);
  to.mProjectileCollisionEntityTypeFilter = from.mProjectileCollisionEntityTypeFilter;
  to.x3c_ = from.x3c_;
}

SLdrProjectileCollisionResponseData SLdrProjectileCollisionResponseData::MakeCopy(const SLdrProjectileCollisionResponseData& from) {
  SLdrProjectileCollisionResponseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
