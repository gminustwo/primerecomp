// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnvironmentVarListener.hpp"

SLdrEnvironmentVarListener::SLdrEnvironmentVarListener()
: x8_() {}

SLdrEnvironmentVarListener::~SLdrEnvironmentVarListener() {}

void SLdrEnvironmentVarListener::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEnvironmentVarListener::Load(SLdrEnvironmentVarListener& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x76ee329e:
      to.x8_ = CGuid(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnvironmentVarListener::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnvironmentVarListener::DeepCopyTo(const SLdrEnvironmentVarListener& from, SLdrEnvironmentVarListener& to) {
  to.x8_ = from.x8_;
}

SLdrEnvironmentVarListener SLdrEnvironmentVarListener::MakeCopy(const SLdrEnvironmentVarListener& from) {
  SLdrEnvironmentVarListener copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEnvironmentVarListener);
