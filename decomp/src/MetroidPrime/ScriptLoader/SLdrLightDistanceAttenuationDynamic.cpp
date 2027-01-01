// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightDistanceAttenuationDynamic.hpp"

SLdrLightDistanceAttenuationDynamic::SLdrLightDistanceAttenuationDynamic()
: mLightDistanceAttenuationType(ELdrLightDistanceAttenuationType(3)) {}

SLdrLightDistanceAttenuationDynamic::~SLdrLightDistanceAttenuationDynamic() {}

void SLdrLightDistanceAttenuationDynamic::Load(SLdrLightDistanceAttenuationDynamic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe15a6749:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xba147368:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0xb234567c:
      to.mLightDistanceAttenuationType = LdrToEnum_LightDistanceAttenuationType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightDistanceAttenuationDynamic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe15a6749:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xba147368:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLightDistanceAttenuationDynamic::DeepCopyTo(const SLdrLightDistanceAttenuationDynamic& from, SLdrLightDistanceAttenuationDynamic& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
  to.mLightDistanceAttenuationType = from.mLightDistanceAttenuationType;
}

SLdrLightDistanceAttenuationDynamic SLdrLightDistanceAttenuationDynamic::MakeCopy(const SLdrLightDistanceAttenuationDynamic& from) {
  SLdrLightDistanceAttenuationDynamic copy;
  DeepCopyTo(from, copy);
  return copy;
}
