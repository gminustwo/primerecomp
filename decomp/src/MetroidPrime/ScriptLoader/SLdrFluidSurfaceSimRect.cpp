// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFluidSurfaceSimRect.hpp"

SLdrFluidSurfaceSimRect::SLdrFluidSurfaceSimRect()
: x0_(0)
, x4_(0)
, x8_(0)
, xc_(0) {}

SLdrFluidSurfaceSimRect::~SLdrFluidSurfaceSimRect() {}

void SLdrFluidSurfaceSimRect::Load(SLdrFluidSurfaceSimRect& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xee56ff1b:
      to.x0_ = in.ReadUint32();
      break;
    case 0xb2fa8d0f:
      to.x4_ = in.ReadUint32();
      break;
    case 0xf3269e92:
      to.x8_ = in.ReadUint32();
      break;
    case 0x5ba51981:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFluidSurfaceSimRect::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFluidSurfaceSimRect::DeepCopyTo(const SLdrFluidSurfaceSimRect& from, SLdrFluidSurfaceSimRect& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrFluidSurfaceSimRect SLdrFluidSurfaceSimRect::MakeCopy(const SLdrFluidSurfaceSimRect& from) {
  SLdrFluidSurfaceSimRect copy;
  DeepCopyTo(from, copy);
  return copy;
}
