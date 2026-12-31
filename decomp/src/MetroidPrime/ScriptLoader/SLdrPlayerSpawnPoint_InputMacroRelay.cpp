// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerSpawnPoint_InputMacroRelay.hpp"

SLdrPlayerSpawnPoint_InputMacroRelay::SLdrPlayerSpawnPoint_InputMacroRelay() {}

SLdrPlayerSpawnPoint_InputMacroRelay::~SLdrPlayerSpawnPoint_InputMacroRelay() {}

void SLdrPlayerSpawnPoint_InputMacroRelay::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerSpawnPoint_InputMacroRelay::Load(SLdrPlayerSpawnPoint_InputMacroRelay& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrPlayerSpawnPoint_InputMacroRelay::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerSpawnPoint_InputMacroRelay::DeepCopyTo(const SLdrPlayerSpawnPoint_InputMacroRelay& from, SLdrPlayerSpawnPoint_InputMacroRelay& to) {
}

SLdrPlayerSpawnPoint_InputMacroRelay SLdrPlayerSpawnPoint_InputMacroRelay::MakeCopy(const SLdrPlayerSpawnPoint_InputMacroRelay& from) {
  SLdrPlayerSpawnPoint_InputMacroRelay copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerSpawnPoint_InputMacroRelay);
