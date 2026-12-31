// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDrivable.hpp"

SLdrDrivable::SLdrDrivable() {}

SLdrDrivable::~SLdrDrivable() {}

void SLdrDrivable::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDrivable::Load(SLdrDrivable& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDrivable::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDrivable::DeepCopyTo(const SLdrDrivable& from, SLdrDrivable& to) {
}

SLdrDrivable SLdrDrivable::MakeCopy(const SLdrDrivable& from) {
  SLdrDrivable copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDrivable);
