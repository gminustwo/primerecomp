// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileLifetimeData.hpp"

SLdrProjectileLifetimeData::SLdrProjectileLifetimeData()
: x28_(CObjectId::Invalid())
, x38_(CVector3f(0.0f, 0.0f, 0.0f))
, x44_(CVector3f(0.0f, 0.0f, 0.0f))
, x50_(CVector3f(0.0f, 0.0f, 0.0f))
, x98_(CVector3f(1.0f, 1.0f, 1.0f))
, xa4_(3e+01f)
, xa8_(3e+01f)
, xac_(3e+01f)
, xb0_(1e+02f)
, xb4_(1e+02f)
, xb8_(0)
, mProjectileOrientation(ELdrProjectileOrientation(0))
, mProjectileOrientationDirection(ELdrProjectileOrientationDirection(2))
, xc4_(1e+02f)
, xc8_(false)
, xc9_(false)
, xca_(false)
, xcb_(false)
, xcc_(false)
, xcd_(false)
, xce_(false)
, xcf_(false)
, xd0_(false)
, xd1_(false) {}

SLdrProjectileLifetimeData::~SLdrProjectileLifetimeData() {}

void SLdrProjectileLifetimeData::Load(SLdrProjectileLifetimeData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x14e5cf51:
      NScriptLoader::LoadStructures(to.x0_, in, context);
      break;
    case 0x9d8442dc:
      to.x28_ = CObjectId(in);
      break;
    case 0xa9785d5b:
      to.x38_ = CVector3f(in);
      break;
    case 0xf3dfb351:
      to.x44_ = CVector3f(in);
      break;
    case 0xacb838a6:
      to.x50_ = CVector3f(in);
      break;
    case 0xcb573f46:
      SLdrProjectileColorFadeData::Load(to.mProjectileColorFadeData, in, context);
      break;
    case 0xf799d5cd:
      to.x98_ = CVector3f(in);
      break;
    case 0xb68fdb8d:
      to.xa4_ = in.ReadReal32();
      break;
    case 0x78ce6e99:
      to.xa8_ = in.ReadReal32();
      break;
    case 0xbd085126:
      to.xac_ = in.ReadReal32();
      break;
    case 0xfdf1f4cf:
      to.xb0_ = in.ReadReal32();
      break;
    case 0xe4a39d76:
      to.xb4_ = in.ReadReal32();
      break;
    case 0x790c4a7b:
      to.xb8_ = in.ReadUint32();
      break;
    case 0xd78cab39:
      to.mProjectileOrientation = LdrToEnum_ProjectileOrientation(in);
      break;
    case 0x56411b07:
      to.mProjectileOrientationDirection = LdrToEnum_ProjectileOrientationDirection(in);
      break;
    case 0xdb030318:
      to.xc4_ = in.ReadReal32();
      break;
    case 0xd416c65d:
      to.xc8_ = in.ReadBool();
      break;
    case 0xc588fa9b:
      to.xc9_ = in.ReadBool();
      break;
    case 0x6d1676e8:
      to.xca_ = in.ReadBool();
      break;
    case 0xb00114f7:
      to.xcb_ = in.ReadBool();
      break;
    case 0x078a3727:
      to.xcc_ = in.ReadBool();
      break;
    case 0x9b687f8b:
      to.xcd_ = in.ReadBool();
      break;
    case 0x960905e6:
      to.xce_ = in.ReadBool();
      break;
    case 0xebef249b:
      to.xcf_ = in.ReadBool();
      break;
    case 0x705db425:
      to.xd0_ = in.ReadBool();
      break;
    case 0x22e850ba:
      to.xd1_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileLifetimeData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x14e5cf51:
      NScriptLoader::AddListSize< SLdrProjectileEffectData >(size, in);
      break;
    case 0xcb573f46:
      size += SLdrProjectileColorFadeData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileLifetimeData::DeepCopyTo(const SLdrProjectileLifetimeData& from, SLdrProjectileLifetimeData& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.x28_ = from.x28_;
  to.x38_ = from.x38_;
  to.x44_ = from.x44_;
  to.x50_ = from.x50_;
  SLdrProjectileColorFadeData::DeepCopyTo(from.mProjectileColorFadeData, to.mProjectileColorFadeData);
  to.x98_ = from.x98_;
  to.xa4_ = from.xa4_;
  to.xa8_ = from.xa8_;
  to.xac_ = from.xac_;
  to.xb0_ = from.xb0_;
  to.xb4_ = from.xb4_;
  to.xb8_ = from.xb8_;
  to.mProjectileOrientation = from.mProjectileOrientation;
  to.mProjectileOrientationDirection = from.mProjectileOrientationDirection;
  to.xc4_ = from.xc4_;
  to.xc8_ = from.xc8_;
  to.xc9_ = from.xc9_;
  to.xca_ = from.xca_;
  to.xcb_ = from.xcb_;
  to.xcc_ = from.xcc_;
  to.xcd_ = from.xcd_;
  to.xce_ = from.xce_;
  to.xcf_ = from.xcf_;
  to.xd0_ = from.xd0_;
  to.xd1_ = from.xd1_;
}

SLdrProjectileLifetimeData SLdrProjectileLifetimeData::MakeCopy(const SLdrProjectileLifetimeData& from) {
  SLdrProjectileLifetimeData copy;
  DeepCopyTo(from, copy);
  return copy;
}
