// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightReflectionProbeInfluence.hpp"

SLdrLightReflectionProbeInfluence::SLdrLightReflectionProbeInfluence()
: x0_(1.0f)
, x4_(1.0f)
, x8_(0.0f)
, xc_(0.0f)
, x10_(false) {}

SLdrLightReflectionProbeInfluence::~SLdrLightReflectionProbeInfluence() {}

void SLdrLightReflectionProbeInfluence::Load(SLdrLightReflectionProbeInfluence& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8fafb11f:
      to.x0_ = in.ReadReal32();
      break;
    case 0x21ae6030:
      to.x4_ = in.ReadReal32();
      break;
    case 0xf8211b2e:
      to.x8_ = in.ReadReal32();
      break;
    case 0xbe478604:
      to.xc_ = in.ReadReal32();
      break;
    case 0xf7944a2a:
      to.x10_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightReflectionProbeInfluence::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightReflectionProbeInfluence::DeepCopyTo(const SLdrLightReflectionProbeInfluence& from, SLdrLightReflectionProbeInfluence& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrLightReflectionProbeInfluence SLdrLightReflectionProbeInfluence::MakeCopy(const SLdrLightReflectionProbeInfluence& from) {
  SLdrLightReflectionProbeInfluence copy;
  DeepCopyTo(from, copy);
  return copy;
}
