// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimationPlaybackRate.hpp"

SLdrAnimationPlaybackRate::SLdrAnimationPlaybackRate() {}

SLdrAnimationPlaybackRate::~SLdrAnimationPlaybackRate() {}

void SLdrAnimationPlaybackRate::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimationPlaybackRate::Load(SLdrAnimationPlaybackRate& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAnimationPlaybackRate::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimationPlaybackRate::DeepCopyTo(const SLdrAnimationPlaybackRate& from, SLdrAnimationPlaybackRate& to) {
}

SLdrAnimationPlaybackRate SLdrAnimationPlaybackRate::MakeCopy(const SLdrAnimationPlaybackRate& from) {
  SLdrAnimationPlaybackRate copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimationPlaybackRate);
