// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectile.hpp"

SLdrProjectile::SLdrProjectile()
: x2b0_(6.2614794e+10f)
, x2b4_(false)
, x2b5_(false)
, x2b6_(false)
, x2b7_(true)
, x2b8_(true)
, x2b9_(false) {}

SLdrProjectile::~SLdrProjectile() {}

void SLdrProjectile::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrProjectile::Load(SLdrProjectile& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xecc9b71d:
      SLdrProjectileLaunchData::Load(to.mProjectileLaunchData, in, context);
      break;
    case 0xa7948a4e:
      SLdrProjectileLifetimeData::Load(to.mProjectileLifetimeData, in, context);
      break;
    case 0xd4c4f79f:
      SLdrProjectileCollisionDataNew::Load(to.mProjectileCollisionDataNew, in, context);
      break;
    case 0xe5d6b0e5:
      NScriptLoader::LoadTypedefs(to.x248_, in, context);
      break;
    case 0x3f123d9d:
      SLdrCollisionFilters::Load(to.mCollisionFilters, in, context);
      break;
    case 0xe3343c7b:
      NScriptLoader::LoadTypedefs(to.x288_, in, context);
      break;
    case 0x82401426:
      to.x2b0_ = in.ReadReal32();
      break;
    case 0xe65a7b71:
      to.x2b4_ = in.ReadBool();
      break;
    case 0x26de2a95:
      to.x2b5_ = in.ReadBool();
      break;
    case 0x99763457:
      to.x2b6_ = in.ReadBool();
      break;
    case 0xacb54406:
      to.x2b7_ = in.ReadBool();
      break;
    case 0xf17fe82a:
      to.x2b8_ = in.ReadBool();
      break;
    case 0xfa6beca9:
      to.x2b9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectile::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xecc9b71d:
      size += SLdrProjectileLaunchData::CalculateAllocatedMemorySize(in);
      break;
    case 0xa7948a4e:
      size += SLdrProjectileLifetimeData::CalculateAllocatedMemorySize(in);
      break;
    case 0xd4c4f79f:
      size += SLdrProjectileCollisionDataNew::CalculateAllocatedMemorySize(in);
      break;
    case 0xe5d6b0e5:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    case 0x3f123d9d:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0xe3343c7b:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIProjectileMotion > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectile::DeepCopyTo(const SLdrProjectile& from, SLdrProjectile& to) {
  SLdrProjectileLaunchData::DeepCopyTo(from.mProjectileLaunchData, to.mProjectileLaunchData);
  SLdrProjectileLifetimeData::DeepCopyTo(from.mProjectileLifetimeData, to.mProjectileLifetimeData);
  SLdrProjectileCollisionDataNew::DeepCopyTo(from.mProjectileCollisionDataNew, to.mProjectileCollisionDataNew);
  NScriptLoader::DeepCopy(from.x248_, to.x248_);
  SLdrCollisionFilters::DeepCopyTo(from.mCollisionFilters, to.mCollisionFilters);
  NScriptLoader::DeepCopy(from.x288_, to.x288_);
  to.x2b0_ = from.x2b0_;
  to.x2b4_ = from.x2b4_;
  to.x2b5_ = from.x2b5_;
  to.x2b6_ = from.x2b6_;
  to.x2b7_ = from.x2b7_;
  to.x2b8_ = from.x2b8_;
  to.x2b9_ = from.x2b9_;
}

SLdrProjectile SLdrProjectile::MakeCopy(const SLdrProjectile& from) {
  SLdrProjectile copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrProjectile);
