// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightAngleAttenuationDynamic.hpp"

SLdrLightAngleAttenuationDynamic::SLdrLightAngleAttenuationDynamic() {}

SLdrLightAngleAttenuationDynamic::~SLdrLightAngleAttenuationDynamic() {}

void SLdrLightAngleAttenuationDynamic::Load(SLdrLightAngleAttenuationDynamic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa306f8b6:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xca7e1d6f:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightAngleAttenuationDynamic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa306f8b6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xca7e1d6f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLightAngleAttenuationDynamic::DeepCopyTo(const SLdrLightAngleAttenuationDynamic& from, SLdrLightAngleAttenuationDynamic& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
}

SLdrLightAngleAttenuationDynamic SLdrLightAngleAttenuationDynamic::MakeCopy(const SLdrLightAngleAttenuationDynamic& from) {
  SLdrLightAngleAttenuationDynamic copy;
  DeepCopyTo(from, copy);
  return copy;
}
