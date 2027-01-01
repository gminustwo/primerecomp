// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileCollisionDataNew.hpp"

SLdrProjectileCollisionDataNew::SLdrProjectileCollisionDataNew()
: x108_(0.5f)
, mMaterialTypeEnum(ELdrMaterialTypeEnum(0))
, x110_(0)
, x114_(false)
, x115_(false)
, x116_(false)
, x117_(true)
, x118_(true)
, x119_(true)
, x11a_(false)
, x11b_(false)
, x11c_(true)
, x11d_(false)
, x11e_(false)
, x11f_(false) {}

SLdrProjectileCollisionDataNew::~SLdrProjectileCollisionDataNew() {}

void SLdrProjectileCollisionDataNew::Load(SLdrProjectileCollisionDataNew& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x75e4f248:
      SLdrProjectileBounceData::Load(to.x0_, in, context);
      break;
    case 0x75fc9efe:
      SLdrProjectileBounceData::Load(to.x60_, in, context);
      break;
    case 0x1cde296b:
      to.xc0_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x39e7285d:
      NScriptLoader::LoadStructures(to.xd0_, in, context);
      break;
    case 0x9895e1be:
      to.xf8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0xf69424b8:
      to.x108_ = in.ReadReal32();
      break;
    case 0xac8aa62d:
      to.mMaterialTypeEnum = LdrToEnum_MaterialTypeEnum(in);
      break;
    case 0x05d1d975:
      to.x110_ = in.ReadUint32();
      break;
    case 0x7f2b3192:
      to.x114_ = in.ReadBool();
      break;
    case 0xa8c2ab48:
      to.x115_ = in.ReadBool();
      break;
    case 0x136aa673:
      to.x116_ = in.ReadBool();
      break;
    case 0x0ae6506b:
      to.x117_ = in.ReadBool();
      break;
    case 0xe99b84a0:
      to.x118_ = in.ReadBool();
      break;
    case 0x39167343:
      to.x119_ = in.ReadBool();
      break;
    case 0x5f29c061:
      to.x11a_ = in.ReadBool();
      break;
    case 0x74d0eb33:
      to.x11b_ = in.ReadBool();
      break;
    case 0x1d37734a:
      to.x11c_ = in.ReadBool();
      break;
    case 0x903df14e:
      to.x11d_ = in.ReadBool();
      break;
    case 0x2370d70f:
      to.x11e_ = in.ReadBool();
      break;
    case 0x85a2e974:
      to.x11f_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileCollisionDataNew::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x75e4f248:
      size += SLdrProjectileBounceData::CalculateAllocatedMemorySize(in);
      break;
    case 0x75fc9efe:
      size += SLdrProjectileBounceData::CalculateAllocatedMemorySize(in);
      break;
    case 0x1cde296b:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x39e7285d:
      NScriptLoader::AddListSize< SLdrProjectileCollisionResponseData >(size, in);
      break;
    case 0x9895e1be:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileCollisionDataNew::DeepCopyTo(const SLdrProjectileCollisionDataNew& from, SLdrProjectileCollisionDataNew& to) {
  SLdrProjectileBounceData::DeepCopyTo(from.x0_, to.x0_);
  SLdrProjectileBounceData::DeepCopyTo(from.x60_, to.x60_);
  NScriptLoader::DeepCopy(from.xc0_, to.xc0_);
  NScriptLoader::DeepCopy(from.xd0_, to.xd0_);
  NScriptLoader::DeepCopy(from.xf8_, to.xf8_);
  to.x108_ = from.x108_;
  to.mMaterialTypeEnum = from.mMaterialTypeEnum;
  to.x110_ = from.x110_;
  to.x114_ = from.x114_;
  to.x115_ = from.x115_;
  to.x116_ = from.x116_;
  to.x117_ = from.x117_;
  to.x118_ = from.x118_;
  to.x119_ = from.x119_;
  to.x11a_ = from.x11a_;
  to.x11b_ = from.x11b_;
  to.x11c_ = from.x11c_;
  to.x11d_ = from.x11d_;
  to.x11e_ = from.x11e_;
  to.x11f_ = from.x11f_;
}

SLdrProjectileCollisionDataNew SLdrProjectileCollisionDataNew::MakeCopy(const SLdrProjectileCollisionDataNew& from) {
  SLdrProjectileCollisionDataNew copy;
  DeepCopyTo(from, copy);
  return copy;
}
