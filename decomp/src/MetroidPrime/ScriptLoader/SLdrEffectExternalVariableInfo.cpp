// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEffectExternalVariableInfo.hpp"

SLdrEffectExternalVariableInfo::SLdrEffectExternalVariableInfo()
: x0_() {}

SLdrEffectExternalVariableInfo::~SLdrEffectExternalVariableInfo() {}

void SLdrEffectExternalVariableInfo::Load(SLdrEffectExternalVariableInfo& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x82dde61c:
      to.x0_ = CGuid(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEffectExternalVariableInfo::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEffectExternalVariableInfo::DeepCopyTo(const SLdrEffectExternalVariableInfo& from, SLdrEffectExternalVariableInfo& to) {
  to.x0_ = from.x0_;
}

SLdrEffectExternalVariableInfo SLdrEffectExternalVariableInfo::MakeCopy(const SLdrEffectExternalVariableInfo& from) {
  SLdrEffectExternalVariableInfo copy;
  DeepCopyTo(from, copy);
  return copy;
}
