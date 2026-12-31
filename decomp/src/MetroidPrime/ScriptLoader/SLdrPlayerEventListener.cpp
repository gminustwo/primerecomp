// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerEventListener.hpp"

SLdrPlayerEventListener::SLdrPlayerEventListener() {}

SLdrPlayerEventListener::~SLdrPlayerEventListener() {}

void SLdrPlayerEventListener::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerEventListener::Load(SLdrPlayerEventListener& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrPlayerEventListener::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerEventListener::DeepCopyTo(const SLdrPlayerEventListener& from, SLdrPlayerEventListener& to) {
}

SLdrPlayerEventListener SLdrPlayerEventListener::MakeCopy(const SLdrPlayerEventListener& from) {
  SLdrPlayerEventListener copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerEventListener);
