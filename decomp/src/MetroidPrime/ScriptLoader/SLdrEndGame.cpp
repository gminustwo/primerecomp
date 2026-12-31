// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEndGame.hpp"

SLdrEndGame::SLdrEndGame() {}

SLdrEndGame::~SLdrEndGame() {}

void SLdrEndGame::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEndGame::Load(SLdrEndGame& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrEndGame::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEndGame::DeepCopyTo(const SLdrEndGame& from, SLdrEndGame& to) {
}

SLdrEndGame SLdrEndGame::MakeCopy(const SLdrEndGame& from) {
  SLdrEndGame copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEndGame);
