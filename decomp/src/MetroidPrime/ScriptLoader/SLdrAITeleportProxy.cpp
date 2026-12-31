// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAITeleportProxy.hpp"

SLdrAITeleportProxy::SLdrAITeleportProxy() {}

SLdrAITeleportProxy::~SLdrAITeleportProxy() {}

void SLdrAITeleportProxy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAITeleportProxy::Load(SLdrAITeleportProxy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAITeleportProxy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAITeleportProxy::DeepCopyTo(const SLdrAITeleportProxy& from, SLdrAITeleportProxy& to) {
}

SLdrAITeleportProxy SLdrAITeleportProxy::MakeCopy(const SLdrAITeleportProxy& from) {
  SLdrAITeleportProxy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAITeleportProxy);
