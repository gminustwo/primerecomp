// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDroneLaserMP1Runtime.hpp"

SLdrDroneLaserMP1Runtime::SLdrDroneLaserMP1Runtime() {}

SLdrDroneLaserMP1Runtime::~SLdrDroneLaserMP1Runtime() {}

void SLdrDroneLaserMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDroneLaserMP1Runtime::Load(SLdrDroneLaserMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDroneLaserMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDroneLaserMP1Runtime::DeepCopyTo(const SLdrDroneLaserMP1Runtime& from, SLdrDroneLaserMP1Runtime& to) {
}

SLdrDroneLaserMP1Runtime SLdrDroneLaserMP1Runtime::MakeCopy(const SLdrDroneLaserMP1Runtime& from) {
  SLdrDroneLaserMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDroneLaserMP1Runtime);
