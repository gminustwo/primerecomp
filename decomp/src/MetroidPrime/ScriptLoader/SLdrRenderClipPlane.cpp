// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderClipPlane.hpp"

SLdrRenderClipPlane::SLdrRenderClipPlane() {}

SLdrRenderClipPlane::~SLdrRenderClipPlane() {}

void SLdrRenderClipPlane::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRenderClipPlane::Load(SLdrRenderClipPlane& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrRenderClipPlane::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

SLdrRenderClipPlane SLdrRenderClipPlane::MakeCopy(const SLdrRenderClipPlane& from) {
  SLdrRenderClipPlane copy;
  return copy;
}

SLDR_COMPONENT(SLdrRenderClipPlane);
