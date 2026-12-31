// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogAttenuation.hpp"

SLdrVolumetricFogAttenuation::SLdrVolumetricFogAttenuation()
: x0_(0.0f)
, x4_(0.0f)
, x8_(false) {}

SLdrVolumetricFogAttenuation::~SLdrVolumetricFogAttenuation() {}

void SLdrVolumetricFogAttenuation::Load(SLdrVolumetricFogAttenuation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x12a756f5:
      to.x0_ = in.ReadReal32();
      break;
    case 0x719bec17:
      to.x4_ = in.ReadReal32();
      break;
    case 0x95a9aa57:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVolumetricFogAttenuation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVolumetricFogAttenuation::DeepCopyTo(const SLdrVolumetricFogAttenuation& from, SLdrVolumetricFogAttenuation& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrVolumetricFogAttenuation SLdrVolumetricFogAttenuation::MakeCopy(const SLdrVolumetricFogAttenuation& from) {
  SLdrVolumetricFogAttenuation copy;
  DeepCopyTo(from, copy);
  return copy;
}
