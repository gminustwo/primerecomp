// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogRegionTransitionSelections.hpp"

SLdrVolumetricFogRegionTransitionSelections::SLdrVolumetricFogRegionTransitionSelections()
: x0_(false)
, x1_(false)
, x2_(false)
, x3_(false) {}

SLdrVolumetricFogRegionTransitionSelections::~SLdrVolumetricFogRegionTransitionSelections() {}

void SLdrVolumetricFogRegionTransitionSelections::Load(SLdrVolumetricFogRegionTransitionSelections& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x53bc68b9:
      to.x0_ = in.ReadBool();
      break;
    case 0xe744f258:
      to.x1_ = in.ReadBool();
      break;
    case 0x63f8e57f:
      to.x2_ = in.ReadBool();
      break;
    case 0x04ba6886:
      to.x3_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVolumetricFogRegionTransitionSelections::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVolumetricFogRegionTransitionSelections::DeepCopyTo(const SLdrVolumetricFogRegionTransitionSelections& from, SLdrVolumetricFogRegionTransitionSelections& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
}

SLdrVolumetricFogRegionTransitionSelections SLdrVolumetricFogRegionTransitionSelections::MakeCopy(const SLdrVolumetricFogRegionTransitionSelections& from) {
  SLdrVolumetricFogRegionTransitionSelections copy;
  DeepCopyTo(from, copy);
  return copy;
}
