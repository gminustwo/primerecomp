// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraTargetProxy.hpp"

SLdrCameraTargetProxy::SLdrCameraTargetProxy() {}

SLdrCameraTargetProxy::~SLdrCameraTargetProxy() {}

void SLdrCameraTargetProxy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraTargetProxy::Load(SLdrCameraTargetProxy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCameraTargetProxy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraTargetProxy::DeepCopyTo(const SLdrCameraTargetProxy& from, SLdrCameraTargetProxy& to) {
}

SLdrCameraTargetProxy SLdrCameraTargetProxy::MakeCopy(const SLdrCameraTargetProxy& from) {
  SLdrCameraTargetProxy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraTargetProxy);
