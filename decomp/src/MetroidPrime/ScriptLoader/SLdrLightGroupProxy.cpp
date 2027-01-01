// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightGroupProxy.hpp"

SLdrLightGroupProxy::SLdrLightGroupProxy()
: x8_(rstl::string_l("")) {}

SLdrLightGroupProxy::~SLdrLightGroupProxy() {}

void SLdrLightGroupProxy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLightGroupProxy::Load(SLdrLightGroupProxy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa0993d37:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightGroupProxy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightGroupProxy::DeepCopyTo(const SLdrLightGroupProxy& from, SLdrLightGroupProxy& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrLightGroupProxy SLdrLightGroupProxy::MakeCopy(const SLdrLightGroupProxy& from) {
  SLdrLightGroupProxy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLightGroupProxy);
