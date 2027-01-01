// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraWaterStateProxyMP1.hpp"

SLdrCameraWaterStateProxyMP1::SLdrCameraWaterStateProxyMP1() {}

SLdrCameraWaterStateProxyMP1::~SLdrCameraWaterStateProxyMP1() {}

void SLdrCameraWaterStateProxyMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraWaterStateProxyMP1::Load(SLdrCameraWaterStateProxyMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCameraWaterStateProxyMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraWaterStateProxyMP1::DeepCopyTo(const SLdrCameraWaterStateProxyMP1& from, SLdrCameraWaterStateProxyMP1& to) {
}

SLdrCameraWaterStateProxyMP1 SLdrCameraWaterStateProxyMP1::MakeCopy(const SLdrCameraWaterStateProxyMP1& from) {
  SLdrCameraWaterStateProxyMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraWaterStateProxyMP1);
