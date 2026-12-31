// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOrbitTarget.hpp"

SLdrOrbitTarget::SLdrOrbitTarget()
: x8_(CVector3f(0.0f, 0.0f, 0.0f))
, xe8_(2e+01f)
, xec_(true) {}

SLdrOrbitTarget::~SLdrOrbitTarget() {}

void SLdrOrbitTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrOrbitTarget::Load(SLdrOrbitTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6dfe9a41:
      to.x8_ = CVector3f(in);
      break;
    case 0x8d8a3c37:
      to.x18_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x5d825263:
      SLdrOrbitLockOn::Load(to.mOrbitLockOn, in, context);
      break;
    case 0xa9e8b806:
      to.x78_.AssignFromStream(in, context.GetArena());
      break;
    case 0x56f0280b:
      to.xb0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x6ff01b39:
      to.xe8_ = in.ReadReal32();
      break;
    case 0xae2f69e3:
      to.xec_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOrbitTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8d8a3c37:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x5d825263:
      size += SLdrOrbitLockOn::CalculateAllocatedMemorySize(in);
      break;
    case 0xa9e8b806:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x56f0280b:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrOrbitTarget::DeepCopyTo(const SLdrOrbitTarget& from, SLdrOrbitTarget& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  SLdrOrbitLockOn::DeepCopyTo(from.mOrbitLockOn, to.mOrbitLockOn);
  to.x78_ = from.x78_;
  to.xb0_ = from.xb0_;
  to.xe8_ = from.xe8_;
  to.xec_ = from.xec_;
}

SLdrOrbitTarget SLdrOrbitTarget::MakeCopy(const SLdrOrbitTarget& from) {
  SLdrOrbitTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrOrbitTarget);
