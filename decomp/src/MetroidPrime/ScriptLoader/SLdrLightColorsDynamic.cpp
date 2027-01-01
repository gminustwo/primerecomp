// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightColorsDynamic.hpp"

SLdrLightColorsDynamic::SLdrLightColorsDynamic() {}

SLdrLightColorsDynamic::~SLdrLightColorsDynamic() {}

void SLdrLightColorsDynamic::Load(SLdrLightColorsDynamic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x085586c6:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xe6222427:
      to.mColorGradient.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightColorsDynamic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x085586c6:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe6222427:
      size += CColorGradient::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLightColorsDynamic::DeepCopyTo(const SLdrLightColorsDynamic& from, SLdrLightColorsDynamic& to) {
  to.mSpline = from.mSpline;
  to.mColorGradient = from.mColorGradient;
}

SLdrLightColorsDynamic SLdrLightColorsDynamic::MakeCopy(const SLdrLightColorsDynamic& from) {
  SLdrLightColorsDynamic copy;
  DeepCopyTo(from, copy);
  return copy;
}
