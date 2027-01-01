// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCharacterPrimitivesCollision.hpp"

SLdrCharacterPrimitivesCollision::SLdrCharacterPrimitivesCollision() {}

SLdrCharacterPrimitivesCollision::~SLdrCharacterPrimitivesCollision() {}

void SLdrCharacterPrimitivesCollision::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCharacterPrimitivesCollision::Load(SLdrCharacterPrimitivesCollision& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCharacterPrimitivesCollision::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCharacterPrimitivesCollision::DeepCopyTo(const SLdrCharacterPrimitivesCollision& from, SLdrCharacterPrimitivesCollision& to) {
}

SLdrCharacterPrimitivesCollision SLdrCharacterPrimitivesCollision::MakeCopy(const SLdrCharacterPrimitivesCollision& from) {
  SLdrCharacterPrimitivesCollision copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCharacterPrimitivesCollision);
