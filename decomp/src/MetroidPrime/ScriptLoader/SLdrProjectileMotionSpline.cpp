// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionSpline.hpp"

SLdrProjectileMotionSpline::SLdrProjectileMotionSpline()
: mProjectileSplineSpace(ELdrProjectileSplineSpace(0)) {}

SLdrProjectileMotionSpline::~SLdrProjectileMotionSpline() {}

ETypedefInterfaceType SLdrProjectileMotionSpline::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2dc4d32b); }

void SLdrProjectileMotionSpline::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileMotionSpline::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileMotionSpline > copy = rstl::make_ncrc_ptr< SLdrProjectileMotionSpline >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileMotionSpline::Load(SLdrProjectileMotionSpline& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd1fcf0c6:
      SLdrProjectileMotionCommonData::Load(to.mProjectileMotionCommonData, in, context);
      break;
    case 0x41ef4565:
      to.mXSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x8cc8da65:
      to.mYSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xccd1e5d0:
      to.mZSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xb5f21602:
      to.mProjectileSplineSpace = LdrToEnum_ProjectileSplineSpace(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileMotionSpline::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd1fcf0c6:
      size += SLdrProjectileMotionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0x41ef4565:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x8cc8da65:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xccd1e5d0:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileMotionSpline::DeepCopyTo(const SLdrProjectileMotionSpline& from, SLdrProjectileMotionSpline& to) {
  SLdrProjectileMotionCommonData::DeepCopyTo(from.mProjectileMotionCommonData, to.mProjectileMotionCommonData);
  to.mXSpline = from.mXSpline;
  to.mYSpline = from.mYSpline;
  to.mZSpline = from.mZSpline;
  to.mProjectileSplineSpace = from.mProjectileSplineSpace;
}

SLdrProjectileMotionSpline SLdrProjectileMotionSpline::MakeCopy(const SLdrProjectileMotionSpline& from) {
  SLdrProjectileMotionSpline copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileMotionSpline);
