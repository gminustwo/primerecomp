// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPendulumJumpMomentumOverride.hpp"

SLdrPendulumJumpMomentumOverride::SLdrPendulumJumpMomentumOverride() {}

SLdrPendulumJumpMomentumOverride::~SLdrPendulumJumpMomentumOverride() {}

ETypedefInterfaceType SLdrPendulumJumpMomentumOverride::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6f0ca389); }

void SLdrPendulumJumpMomentumOverride::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPendulumJumpMomentumOverride::Clone() const {
  rstl::ncrc_ptr< SLdrPendulumJumpMomentumOverride > copy = rstl::make_ncrc_ptr< SLdrPendulumJumpMomentumOverride >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPendulumJumpMomentumOverride::Load(SLdrPendulumJumpMomentumOverride& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0b030fc5:
      to.mRightSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xcfaf27b4:
      to.mLeftSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPendulumJumpMomentumOverride::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0b030fc5:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xcfaf27b4:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPendulumJumpMomentumOverride::DeepCopyTo(const SLdrPendulumJumpMomentumOverride& from, SLdrPendulumJumpMomentumOverride& to) {
  to.mRightSpline = from.mRightSpline;
  to.mLeftSpline = from.mLeftSpline;
}

SLdrPendulumJumpMomentumOverride SLdrPendulumJumpMomentumOverride::MakeCopy(const SLdrPendulumJumpMomentumOverride& from) {
  SLdrPendulumJumpMomentumOverride copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPendulumJumpMomentumOverride);
