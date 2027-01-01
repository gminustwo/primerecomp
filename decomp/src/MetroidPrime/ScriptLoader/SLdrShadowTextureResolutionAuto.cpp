// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrShadowTextureResolutionAuto.hpp"

SLdrShadowTextureResolutionAuto::SLdrShadowTextureResolutionAuto()
: x0_(0.05f)
, x4_(ELdrShadowTextureResolution(0))
, x5_(ELdrShadowTextureResolution(4)) {}

SLdrShadowTextureResolutionAuto::~SLdrShadowTextureResolutionAuto() {}

void SLdrShadowTextureResolutionAuto::Load(SLdrShadowTextureResolutionAuto& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc4dc3bbc:
      to.x0_ = in.ReadReal32();
      break;
    case 0x762851d8:
      to.x4_ = LdrToEnum_ShadowTextureResolution(in);
      break;
    case 0x4e33fb57:
      to.x5_ = LdrToEnum_ShadowTextureResolution(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrShadowTextureResolutionAuto::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrShadowTextureResolutionAuto::DeepCopyTo(const SLdrShadowTextureResolutionAuto& from, SLdrShadowTextureResolutionAuto& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
}

SLdrShadowTextureResolutionAuto SLdrShadowTextureResolutionAuto::MakeCopy(const SLdrShadowTextureResolutionAuto& from) {
  SLdrShadowTextureResolutionAuto copy;
  DeepCopyTo(from, copy);
  return copy;
}
