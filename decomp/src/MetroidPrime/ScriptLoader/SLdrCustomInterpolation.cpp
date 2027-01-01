// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCustomInterpolation.hpp"

SLdrCustomInterpolation::SLdrCustomInterpolation() {}

SLdrCustomInterpolation::~SLdrCustomInterpolation() {}

void SLdrCustomInterpolation::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCustomInterpolation::Load(SLdrCustomInterpolation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4469c7f0:
      SLdrCameraInterpolation::Load(to.mCameraInterpolation, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCustomInterpolation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4469c7f0:
      size += SLdrCameraInterpolation::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCustomInterpolation::DeepCopyTo(const SLdrCustomInterpolation& from, SLdrCustomInterpolation& to) {
  SLdrCameraInterpolation::DeepCopyTo(from.mCameraInterpolation, to.mCameraInterpolation);
}

SLdrCustomInterpolation SLdrCustomInterpolation::MakeCopy(const SLdrCustomInterpolation& from) {
  SLdrCustomInterpolation copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCustomInterpolation);
