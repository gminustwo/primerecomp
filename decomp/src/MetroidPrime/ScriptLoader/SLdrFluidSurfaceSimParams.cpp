// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFluidSurfaceSimParams.hpp"

SLdrFluidSurfaceSimParams::SLdrFluidSurfaceSimParams()
: x28_(0.2f)
, x2c_(0.5f)
, x30_(6e+01f) {}

SLdrFluidSurfaceSimParams::~SLdrFluidSurfaceSimParams() {}

void SLdrFluidSurfaceSimParams::Load(SLdrFluidSurfaceSimParams& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf8bed071:
      NScriptLoader::LoadStructures(to.x0_, in, context);
      break;
    case 0x54c1ad83:
      to.x28_ = in.ReadReal32();
      break;
    case 0x8e9d06a4:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x851b5ca5:
      to.x30_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFluidSurfaceSimParams::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf8bed071:
      NScriptLoader::AddListSize< SLdrFluidSurfaceSimRect >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFluidSurfaceSimParams::DeepCopyTo(const SLdrFluidSurfaceSimParams& from, SLdrFluidSurfaceSimParams& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
}

SLdrFluidSurfaceSimParams SLdrFluidSurfaceSimParams::MakeCopy(const SLdrFluidSurfaceSimParams& from) {
  SLdrFluidSurfaceSimParams copy;
  DeepCopyTo(from, copy);
  return copy;
}
