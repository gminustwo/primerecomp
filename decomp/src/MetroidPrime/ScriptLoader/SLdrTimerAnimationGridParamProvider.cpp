// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTimerAnimationGridParamProvider.hpp"

SLdrTimerAnimationGridParamProvider::SLdrTimerAnimationGridParamProvider() {}

SLdrTimerAnimationGridParamProvider::~SLdrTimerAnimationGridParamProvider() {}

void SLdrTimerAnimationGridParamProvider::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTimerAnimationGridParamProvider::Load(SLdrTimerAnimationGridParamProvider& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrTimerAnimationGridParamProvider::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTimerAnimationGridParamProvider::DeepCopyTo(const SLdrTimerAnimationGridParamProvider& from, SLdrTimerAnimationGridParamProvider& to) {
}

SLdrTimerAnimationGridParamProvider SLdrTimerAnimationGridParamProvider::MakeCopy(const SLdrTimerAnimationGridParamProvider& from) {
  SLdrTimerAnimationGridParamProvider copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTimerAnimationGridParamProvider);
