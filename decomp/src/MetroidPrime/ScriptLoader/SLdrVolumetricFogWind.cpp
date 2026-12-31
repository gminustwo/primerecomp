// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogWind.hpp"

SLdrVolumetricFogWind::SLdrVolumetricFogWind()
: x0_(CVector3f(0.0f, 0.0f, 0.0f))
, xc_(false) {}

SLdrVolumetricFogWind::~SLdrVolumetricFogWind() {}

void SLdrVolumetricFogWind::Load(SLdrVolumetricFogWind& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0ad3c808:
      to.x0_ = CVector3f(in);
      break;
    case 0x33c69fd5:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVolumetricFogWind::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVolumetricFogWind::DeepCopyTo(const SLdrVolumetricFogWind& from, SLdrVolumetricFogWind& to) {
  to.x0_ = from.x0_;
  to.xc_ = from.xc_;
}

SLdrVolumetricFogWind SLdrVolumetricFogWind::MakeCopy(const SLdrVolumetricFogWind& from) {
  SLdrVolumetricFogWind copy;
  DeepCopyTo(from, copy);
  return copy;
}
