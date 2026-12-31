// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimatedMeterPhaseResponder.hpp"

SLdrAnimatedMeterPhaseResponder::SLdrAnimatedMeterPhaseResponder() {}

SLdrAnimatedMeterPhaseResponder::~SLdrAnimatedMeterPhaseResponder() {}

void SLdrAnimatedMeterPhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimatedMeterPhaseResponder::Load(SLdrAnimatedMeterPhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAnimatedMeterPhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimatedMeterPhaseResponder::DeepCopyTo(const SLdrAnimatedMeterPhaseResponder& from, SLdrAnimatedMeterPhaseResponder& to) {
}

SLdrAnimatedMeterPhaseResponder SLdrAnimatedMeterPhaseResponder::MakeCopy(const SLdrAnimatedMeterPhaseResponder& from) {
  SLdrAnimatedMeterPhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimatedMeterPhaseResponder);
