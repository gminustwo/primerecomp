// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnvironmentVarSender.hpp"

SLdrEnvironmentVarSender::SLdrEnvironmentVarSender()
: x8_() {}

SLdrEnvironmentVarSender::~SLdrEnvironmentVarSender() {}

void SLdrEnvironmentVarSender::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEnvironmentVarSender::Load(SLdrEnvironmentVarSender& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa759d447:
      to.x8_ = CGuid(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnvironmentVarSender::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnvironmentVarSender::DeepCopyTo(const SLdrEnvironmentVarSender& from, SLdrEnvironmentVarSender& to) {
  to.x8_ = from.x8_;
}

SLdrEnvironmentVarSender SLdrEnvironmentVarSender::MakeCopy(const SLdrEnvironmentVarSender& from) {
  SLdrEnvironmentVarSender copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEnvironmentVarSender);
