// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSimpleSoundPhaseResponder.hpp"

SLdrSimpleSoundPhaseResponder::SLdrSimpleSoundPhaseResponder() {}

SLdrSimpleSoundPhaseResponder::~SLdrSimpleSoundPhaseResponder() {}

void SLdrSimpleSoundPhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSimpleSoundPhaseResponder::Load(SLdrSimpleSoundPhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrSimpleSoundPhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSimpleSoundPhaseResponder::DeepCopyTo(const SLdrSimpleSoundPhaseResponder& from, SLdrSimpleSoundPhaseResponder& to) {
}

SLdrSimpleSoundPhaseResponder SLdrSimpleSoundPhaseResponder::MakeCopy(const SLdrSimpleSoundPhaseResponder& from) {
  SLdrSimpleSoundPhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSimpleSoundPhaseResponder);
