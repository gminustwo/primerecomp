// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDockDoor.hpp"

SLdrDockDoor::SLdrDockDoor() {}

SLdrDockDoor::~SLdrDockDoor() {}

void SLdrDockDoor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDockDoor::Load(SLdrDockDoor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDockDoor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDockDoor::DeepCopyTo(const SLdrDockDoor& from, SLdrDockDoor& to) {
}

SLdrDockDoor SLdrDockDoor::MakeCopy(const SLdrDockDoor& from) {
  SLdrDockDoor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDockDoor);
