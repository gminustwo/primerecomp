// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrShadowMapDepthBias.hpp"

SLdrShadowMapDepthBias::SLdrShadowMapDepthBias()
: x0_(2.0f)
, x4_(4.0f)
, x8_(0) {}

SLdrShadowMapDepthBias::~SLdrShadowMapDepthBias() {}

void SLdrShadowMapDepthBias::Load(SLdrShadowMapDepthBias& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5321dae2:
      to.x0_ = in.ReadReal32();
      break;
    case 0x706317dd:
      to.x4_ = in.ReadReal32();
      break;
    case 0xc5bd6f3a:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrShadowMapDepthBias::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrShadowMapDepthBias::DeepCopyTo(const SLdrShadowMapDepthBias& from, SLdrShadowMapDepthBias& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrShadowMapDepthBias SLdrShadowMapDepthBias::MakeCopy(const SLdrShadowMapDepthBias& from) {
  SLdrShadowMapDepthBias copy;
  DeepCopyTo(from, copy);
  return copy;
}
