// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayFrameDelay.hpp"

SLdrRelayFrameDelay::SLdrRelayFrameDelay()
: x8_(false) {}

SLdrRelayFrameDelay::~SLdrRelayFrameDelay() {}

void SLdrRelayFrameDelay::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRelayFrameDelay::Load(SLdrRelayFrameDelay& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6c68163e:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRelayFrameDelay::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRelayFrameDelay::DeepCopyTo(const SLdrRelayFrameDelay& from, SLdrRelayFrameDelay& to) {
  to.x8_ = from.x8_;
}

SLdrRelayFrameDelay SLdrRelayFrameDelay::MakeCopy(const SLdrRelayFrameDelay& from) {
  SLdrRelayFrameDelay copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRelayFrameDelay);
