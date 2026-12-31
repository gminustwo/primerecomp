// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSaveSlotMPT.hpp"

SLdrSaveSlotMPT::SLdrSaveSlotMPT() {}

SLdrSaveSlotMPT::~SLdrSaveSlotMPT() {}

void SLdrSaveSlotMPT::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSaveSlotMPT::Load(SLdrSaveSlotMPT& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrSaveSlotMPT::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSaveSlotMPT::DeepCopyTo(const SLdrSaveSlotMPT& from, SLdrSaveSlotMPT& to) {
}

SLdrSaveSlotMPT SLdrSaveSlotMPT::MakeCopy(const SLdrSaveSlotMPT& from) {
  SLdrSaveSlotMPT copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSaveSlotMPT);
