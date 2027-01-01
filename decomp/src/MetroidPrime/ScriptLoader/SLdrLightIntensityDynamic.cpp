// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightIntensityDynamic.hpp"

SLdrLightIntensityDynamic::SLdrLightIntensityDynamic() {}

SLdrLightIntensityDynamic::~SLdrLightIntensityDynamic() {}

void SLdrLightIntensityDynamic::Load(SLdrLightIntensityDynamic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xef7256b5:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightIntensityDynamic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xef7256b5:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLightIntensityDynamic::DeepCopyTo(const SLdrLightIntensityDynamic& from, SLdrLightIntensityDynamic& to) {
  to.mSpline = from.mSpline;
}

SLdrLightIntensityDynamic SLdrLightIntensityDynamic::MakeCopy(const SLdrLightIntensityDynamic& from) {
  SLdrLightIntensityDynamic copy;
  DeepCopyTo(from, copy);
  return copy;
}
