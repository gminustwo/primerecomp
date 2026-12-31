// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMinSpeedDistance_MP1Typedef.hpp"

SLdrMinSpeedDistance_MP1Typedef::SLdrMinSpeedDistance_MP1Typedef()
: mDistance(8.0f)
, mOverride(false) {}

SLdrMinSpeedDistance_MP1Typedef::~SLdrMinSpeedDistance_MP1Typedef() {}

void SLdrMinSpeedDistance_MP1Typedef::Load(SLdrMinSpeedDistance_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8c16e96e:
      to.mDistance = in.ReadReal32();
      break;
    case 0x6a339d20:
      to.mOverride = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMinSpeedDistance_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMinSpeedDistance_MP1Typedef::DeepCopyTo(const SLdrMinSpeedDistance_MP1Typedef& from, SLdrMinSpeedDistance_MP1Typedef& to) {
  to.mDistance = from.mDistance;
  to.mOverride = from.mOverride;
}

SLdrMinSpeedDistance_MP1Typedef SLdrMinSpeedDistance_MP1Typedef::MakeCopy(const SLdrMinSpeedDistance_MP1Typedef& from) {
  SLdrMinSpeedDistance_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
