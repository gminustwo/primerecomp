// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGrapplePointMP1Runtime.hpp"

SLdrGrapplePointMP1Runtime::SLdrGrapplePointMP1Runtime() {}

SLdrGrapplePointMP1Runtime::~SLdrGrapplePointMP1Runtime() {}

void SLdrGrapplePointMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGrapplePointMP1Runtime::Load(SLdrGrapplePointMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrGrapplePointMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGrapplePointMP1Runtime::DeepCopyTo(const SLdrGrapplePointMP1Runtime& from, SLdrGrapplePointMP1Runtime& to) {
}

SLdrGrapplePointMP1Runtime SLdrGrapplePointMP1Runtime::MakeCopy(const SLdrGrapplePointMP1Runtime& from) {
  SLdrGrapplePointMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGrapplePointMP1Runtime);
