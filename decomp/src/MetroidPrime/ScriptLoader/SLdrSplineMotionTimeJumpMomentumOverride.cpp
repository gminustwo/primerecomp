// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSplineMotionTimeJumpMomentumOverride.hpp"

SLdrSplineMotionTimeJumpMomentumOverride::SLdrSplineMotionTimeJumpMomentumOverride() {}

SLdrSplineMotionTimeJumpMomentumOverride::~SLdrSplineMotionTimeJumpMomentumOverride() {}

ETypedefInterfaceType SLdrSplineMotionTimeJumpMomentumOverride::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x44d912a5); }

void SLdrSplineMotionTimeJumpMomentumOverride::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSplineMotionTimeJumpMomentumOverride::Clone() const {
  rstl::ncrc_ptr< SLdrSplineMotionTimeJumpMomentumOverride > copy = rstl::make_ncrc_ptr< SLdrSplineMotionTimeJumpMomentumOverride >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSplineMotionTimeJumpMomentumOverride::Load(SLdrSplineMotionTimeJumpMomentumOverride& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x96b9b2f7:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSplineMotionTimeJumpMomentumOverride::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x96b9b2f7:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSplineMotionTimeJumpMomentumOverride::DeepCopyTo(const SLdrSplineMotionTimeJumpMomentumOverride& from, SLdrSplineMotionTimeJumpMomentumOverride& to) {
  to.mSpline = from.mSpline;
}

SLdrSplineMotionTimeJumpMomentumOverride SLdrSplineMotionTimeJumpMomentumOverride::MakeCopy(const SLdrSplineMotionTimeJumpMomentumOverride& from) {
  SLdrSplineMotionTimeJumpMomentumOverride copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSplineMotionTimeJumpMomentumOverride);
