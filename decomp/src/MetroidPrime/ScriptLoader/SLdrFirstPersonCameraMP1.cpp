// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFirstPersonCameraMP1.hpp"

SLdrFirstPersonCameraMP1::SLdrFirstPersonCameraMP1() {}

SLdrFirstPersonCameraMP1::~SLdrFirstPersonCameraMP1() {}

void SLdrFirstPersonCameraMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFirstPersonCameraMP1::Load(SLdrFirstPersonCameraMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrFirstPersonCameraMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFirstPersonCameraMP1::DeepCopyTo(const SLdrFirstPersonCameraMP1& from, SLdrFirstPersonCameraMP1& to) {
}

SLdrFirstPersonCameraMP1 SLdrFirstPersonCameraMP1::MakeCopy(const SLdrFirstPersonCameraMP1& from) {
  SLdrFirstPersonCameraMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFirstPersonCameraMP1);
