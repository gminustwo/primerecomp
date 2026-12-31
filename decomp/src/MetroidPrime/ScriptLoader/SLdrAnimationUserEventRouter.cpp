// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimationUserEventRouter.hpp"

SLdrAnimationUserEventRouter::SLdrAnimationUserEventRouter() {}

SLdrAnimationUserEventRouter::~SLdrAnimationUserEventRouter() {}

void SLdrAnimationUserEventRouter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimationUserEventRouter::Load(SLdrAnimationUserEventRouter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAnimationUserEventRouter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimationUserEventRouter::DeepCopyTo(const SLdrAnimationUserEventRouter& from, SLdrAnimationUserEventRouter& to) {
}

SLdrAnimationUserEventRouter SLdrAnimationUserEventRouter::MakeCopy(const SLdrAnimationUserEventRouter& from) {
  SLdrAnimationUserEventRouter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimationUserEventRouter);
