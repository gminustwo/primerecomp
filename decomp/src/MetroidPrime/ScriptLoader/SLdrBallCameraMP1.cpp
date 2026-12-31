// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBallCameraMP1.hpp"

SLdrBallCameraMP1::SLdrBallCameraMP1() {}

SLdrBallCameraMP1::~SLdrBallCameraMP1() {}

void SLdrBallCameraMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBallCameraMP1::Load(SLdrBallCameraMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrBallCameraMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBallCameraMP1::DeepCopyTo(const SLdrBallCameraMP1& from, SLdrBallCameraMP1& to) {
}

SLdrBallCameraMP1 SLdrBallCameraMP1::MakeCopy(const SLdrBallCameraMP1& from) {
  SLdrBallCameraMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBallCameraMP1);
