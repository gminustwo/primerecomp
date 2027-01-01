// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightDistanceAttenuation.hpp"

SLdrLightDistanceAttenuation::SLdrLightDistanceAttenuation()
: mLightDistanceAttenuationType(ELdrLightDistanceAttenuationType(3))
, x4_(0.25f)
, x8_(1.0f) {}

SLdrLightDistanceAttenuation::~SLdrLightDistanceAttenuation() {}

void SLdrLightDistanceAttenuation::Load(SLdrLightDistanceAttenuation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x174c8abc:
      to.mLightDistanceAttenuationType = LdrToEnum_LightDistanceAttenuationType(in);
      break;
    case 0xe5ceaf7c:
      to.x4_ = in.ReadReal32();
      break;
    case 0x68ac20b3:
      to.x8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightDistanceAttenuation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightDistanceAttenuation::DeepCopyTo(const SLdrLightDistanceAttenuation& from, SLdrLightDistanceAttenuation& to) {
  to.mLightDistanceAttenuationType = from.mLightDistanceAttenuationType;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrLightDistanceAttenuation SLdrLightDistanceAttenuation::MakeCopy(const SLdrLightDistanceAttenuation& from) {
  SLdrLightDistanceAttenuation copy;
  DeepCopyTo(from, copy);
  return copy;
}
