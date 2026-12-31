// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnvironmentVarModifier.hpp"

SLdrEnvironmentVarModifier::SLdrEnvironmentVarModifier()
: x8_()
, x18_(0) {}

SLdrEnvironmentVarModifier::~SLdrEnvironmentVarModifier() {}

void SLdrEnvironmentVarModifier::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEnvironmentVarModifier::Load(SLdrEnvironmentVarModifier& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf2ccf18b:
      to.x8_ = CGuid(in);
      break;
    case 0x789cebf4:
      to.x18_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnvironmentVarModifier::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnvironmentVarModifier::DeepCopyTo(const SLdrEnvironmentVarModifier& from, SLdrEnvironmentVarModifier& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
}

SLdrEnvironmentVarModifier SLdrEnvironmentVarModifier::MakeCopy(const SLdrEnvironmentVarModifier& from) {
  SLdrEnvironmentVarModifier copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEnvironmentVarModifier);
