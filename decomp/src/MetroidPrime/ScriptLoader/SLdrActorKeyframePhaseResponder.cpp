// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorKeyframePhaseResponder.hpp"

SLdrActorKeyframePhaseResponder::SLdrActorKeyframePhaseResponder()
: x8_(0) {}

SLdrActorKeyframePhaseResponder::~SLdrActorKeyframePhaseResponder() {}

void SLdrActorKeyframePhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActorKeyframePhaseResponder::Load(SLdrActorKeyframePhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd64f8b5b:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorKeyframePhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorKeyframePhaseResponder::DeepCopyTo(const SLdrActorKeyframePhaseResponder& from, SLdrActorKeyframePhaseResponder& to) {
  to.x8_ = from.x8_;
}

SLdrActorKeyframePhaseResponder SLdrActorKeyframePhaseResponder::MakeCopy(const SLdrActorKeyframePhaseResponder& from) {
  SLdrActorKeyframePhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActorKeyframePhaseResponder);
