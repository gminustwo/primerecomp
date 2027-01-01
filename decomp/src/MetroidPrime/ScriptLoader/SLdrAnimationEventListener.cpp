// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimationEventListener.hpp"

SLdrAnimationEventListener::SLdrAnimationEventListener()
: x8_(true) {}

SLdrAnimationEventListener::~SLdrAnimationEventListener() {}

void SLdrAnimationEventListener::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimationEventListener::Load(SLdrAnimationEventListener& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb87aeb32:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimationEventListener::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimationEventListener::DeepCopyTo(const SLdrAnimationEventListener& from, SLdrAnimationEventListener& to) {
  to.x8_ = from.x8_;
}

SLdrAnimationEventListener SLdrAnimationEventListener::MakeCopy(const SLdrAnimationEventListener& from) {
  SLdrAnimationEventListener copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimationEventListener);
