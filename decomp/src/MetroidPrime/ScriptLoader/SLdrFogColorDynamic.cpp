// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFogColorDynamic.hpp"

SLdrFogColorDynamic::SLdrFogColorDynamic() {}

SLdrFogColorDynamic::~SLdrFogColorDynamic() {}

void SLdrFogColorDynamic::Load(SLdrFogColorDynamic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3ed55e4a:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x63bbf39d:
      to.mColorGradient.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFogColorDynamic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3ed55e4a:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x63bbf39d:
      size += CColorGradient::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFogColorDynamic::DeepCopyTo(const SLdrFogColorDynamic& from, SLdrFogColorDynamic& to) {
  to.mSpline = from.mSpline;
  to.mColorGradient = from.mColorGradient;
}

SLdrFogColorDynamic SLdrFogColorDynamic::MakeCopy(const SLdrFogColorDynamic& from) {
  SLdrFogColorDynamic copy;
  DeepCopyTo(from, copy);
  return copy;
}
