// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorVertexAnimationPhaseResponder.hpp"

SLdrActorVertexAnimationPhaseResponder::SLdrActorVertexAnimationPhaseResponder()
: x8_(0) {}

SLdrActorVertexAnimationPhaseResponder::~SLdrActorVertexAnimationPhaseResponder() {}

void SLdrActorVertexAnimationPhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActorVertexAnimationPhaseResponder::Load(SLdrActorVertexAnimationPhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfe6801d8:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorVertexAnimationPhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorVertexAnimationPhaseResponder::DeepCopyTo(const SLdrActorVertexAnimationPhaseResponder& from, SLdrActorVertexAnimationPhaseResponder& to) {
  to.x8_ = from.x8_;
}

SLdrActorVertexAnimationPhaseResponder SLdrActorVertexAnimationPhaseResponder::MakeCopy(const SLdrActorVertexAnimationPhaseResponder& from) {
  SLdrActorVertexAnimationPhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActorVertexAnimationPhaseResponder);
