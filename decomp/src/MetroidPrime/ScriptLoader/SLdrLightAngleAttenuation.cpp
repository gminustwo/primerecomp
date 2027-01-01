// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightAngleAttenuation.hpp"

SLdrLightAngleAttenuation::SLdrLightAngleAttenuation()
: x0_(0.0f)
, x4_(45.0f) {}

SLdrLightAngleAttenuation::~SLdrLightAngleAttenuation() {}

void SLdrLightAngleAttenuation::Load(SLdrLightAngleAttenuation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x635dfcc7:
      to.x0_ = in.ReadReal32();
      break;
    case 0xb0a71764:
      to.x4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightAngleAttenuation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightAngleAttenuation::DeepCopyTo(const SLdrLightAngleAttenuation& from, SLdrLightAngleAttenuation& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrLightAngleAttenuation SLdrLightAngleAttenuation::MakeCopy(const SLdrLightAngleAttenuation& from) {
  SLdrLightAngleAttenuation copy;
  DeepCopyTo(from, copy);
  return copy;
}
