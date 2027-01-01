// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameFlowProxy.hpp"

SLdrGameFlowProxy::SLdrGameFlowProxy()
: x8_(false) {}

SLdrGameFlowProxy::~SLdrGameFlowProxy() {}

void SLdrGameFlowProxy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGameFlowProxy::Load(SLdrGameFlowProxy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7a58c67b:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameFlowProxy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameFlowProxy::DeepCopyTo(const SLdrGameFlowProxy& from, SLdrGameFlowProxy& to) {
  to.x8_ = from.x8_;
}

SLdrGameFlowProxy SLdrGameFlowProxy::MakeCopy(const SLdrGameFlowProxy& from) {
  SLdrGameFlowProxy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGameFlowProxy);
