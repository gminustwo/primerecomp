// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionPhaseResponder.hpp"

SLdrScriptedMotionPhaseResponder::SLdrScriptedMotionPhaseResponder() {}

SLdrScriptedMotionPhaseResponder::~SLdrScriptedMotionPhaseResponder() {}

void SLdrScriptedMotionPhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScriptedMotionPhaseResponder::Load(SLdrScriptedMotionPhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrScriptedMotionPhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedMotionPhaseResponder::DeepCopyTo(const SLdrScriptedMotionPhaseResponder& from, SLdrScriptedMotionPhaseResponder& to) {
}

SLdrScriptedMotionPhaseResponder SLdrScriptedMotionPhaseResponder::MakeCopy(const SLdrScriptedMotionPhaseResponder& from) {
  SLdrScriptedMotionPhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScriptedMotionPhaseResponder);
