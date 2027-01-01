// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealNumberPhaseResponder.hpp"

SLdrRealNumberPhaseResponder::SLdrRealNumberPhaseResponder() {}

SLdrRealNumberPhaseResponder::~SLdrRealNumberPhaseResponder() {}

void SLdrRealNumberPhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRealNumberPhaseResponder::Load(SLdrRealNumberPhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xccff4906:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealNumberPhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xccff4906:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRealNumberPhaseResponder::DeepCopyTo(const SLdrRealNumberPhaseResponder& from, SLdrRealNumberPhaseResponder& to) {
  to.mSpline = from.mSpline;
}

SLdrRealNumberPhaseResponder SLdrRealNumberPhaseResponder::MakeCopy(const SLdrRealNumberPhaseResponder& from) {
  SLdrRealNumberPhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRealNumberPhaseResponder);
