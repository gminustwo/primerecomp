// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOriginatorProxy.hpp"

SLdrOriginatorProxy::SLdrOriginatorProxy() {}

SLdrOriginatorProxy::~SLdrOriginatorProxy() {}

void SLdrOriginatorProxy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrOriginatorProxy::Load(SLdrOriginatorProxy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrOriginatorProxy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrOriginatorProxy::DeepCopyTo(const SLdrOriginatorProxy& from, SLdrOriginatorProxy& to) {
}

SLdrOriginatorProxy SLdrOriginatorProxy::MakeCopy(const SLdrOriginatorProxy& from) {
  SLdrOriginatorProxy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrOriginatorProxy);
