// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraProxy.hpp"

SLdrCameraProxy::SLdrCameraProxy() {}

SLdrCameraProxy::~SLdrCameraProxy() {}

void SLdrCameraProxy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraProxy::Load(SLdrCameraProxy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCameraProxy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraProxy::DeepCopyTo(const SLdrCameraProxy& from, SLdrCameraProxy& to) {
}

SLdrCameraProxy SLdrCameraProxy::MakeCopy(const SLdrCameraProxy& from) {
  SLdrCameraProxy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraProxy);
