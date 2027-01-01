// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHardwareProxy.hpp"

SLdrHardwareProxy::SLdrHardwareProxy()
: x8_(false) {}

SLdrHardwareProxy::~SLdrHardwareProxy() {}

void SLdrHardwareProxy::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHardwareProxy::Load(SLdrHardwareProxy& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8e36c064:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHardwareProxy::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHardwareProxy::DeepCopyTo(const SLdrHardwareProxy& from, SLdrHardwareProxy& to) {
  to.x8_ = from.x8_;
}

SLdrHardwareProxy SLdrHardwareProxy::MakeCopy(const SLdrHardwareProxy& from) {
  SLdrHardwareProxy copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrHardwareProxy);
