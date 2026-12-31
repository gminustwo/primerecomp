// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogRegionTransitionOptions.hpp"

SLdrVolumetricFogRegionTransitionOptions::SLdrVolumetricFogRegionTransitionOptions()
: x0_(false)
, x1_(false) {}

SLdrVolumetricFogRegionTransitionOptions::~SLdrVolumetricFogRegionTransitionOptions() {}

void SLdrVolumetricFogRegionTransitionOptions::Load(SLdrVolumetricFogRegionTransitionOptions& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1e50d67f:
      to.x0_ = in.ReadBool();
      break;
    case 0xf6ff0b7b:
      to.x1_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVolumetricFogRegionTransitionOptions::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVolumetricFogRegionTransitionOptions::DeepCopyTo(const SLdrVolumetricFogRegionTransitionOptions& from, SLdrVolumetricFogRegionTransitionOptions& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
}

SLdrVolumetricFogRegionTransitionOptions SLdrVolumetricFogRegionTransitionOptions::MakeCopy(const SLdrVolumetricFogRegionTransitionOptions& from) {
  SLdrVolumetricFogRegionTransitionOptions copy;
  DeepCopyTo(from, copy);
  return copy;
}
