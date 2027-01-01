// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInterpolationCameraMP1.hpp"

SLdrInterpolationCameraMP1::SLdrInterpolationCameraMP1() {}

SLdrInterpolationCameraMP1::~SLdrInterpolationCameraMP1() {}

void SLdrInterpolationCameraMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrInterpolationCameraMP1::Load(SLdrInterpolationCameraMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrInterpolationCameraMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInterpolationCameraMP1::DeepCopyTo(const SLdrInterpolationCameraMP1& from, SLdrInterpolationCameraMP1& to) {
}

SLdrInterpolationCameraMP1 SLdrInterpolationCameraMP1::MakeCopy(const SLdrInterpolationCameraMP1& from) {
  SLdrInterpolationCameraMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrInterpolationCameraMP1);
