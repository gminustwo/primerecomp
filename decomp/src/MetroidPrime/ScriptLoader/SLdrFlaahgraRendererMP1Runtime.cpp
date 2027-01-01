// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlaahgraRendererMP1Runtime.hpp"

SLdrFlaahgraRendererMP1Runtime::SLdrFlaahgraRendererMP1Runtime() {}

SLdrFlaahgraRendererMP1Runtime::~SLdrFlaahgraRendererMP1Runtime() {}

void SLdrFlaahgraRendererMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFlaahgraRendererMP1Runtime::Load(SLdrFlaahgraRendererMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrFlaahgraRendererMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlaahgraRendererMP1Runtime::DeepCopyTo(const SLdrFlaahgraRendererMP1Runtime& from, SLdrFlaahgraRendererMP1Runtime& to) {
}

SLdrFlaahgraRendererMP1Runtime SLdrFlaahgraRendererMP1Runtime::MakeCopy(const SLdrFlaahgraRendererMP1Runtime& from) {
  SLdrFlaahgraRendererMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFlaahgraRendererMP1Runtime);
