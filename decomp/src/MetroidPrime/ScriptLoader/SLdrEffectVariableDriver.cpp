// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEffectVariableDriver.hpp"

SLdrEffectVariableDriver::SLdrEffectVariableDriver() {}

SLdrEffectVariableDriver::~SLdrEffectVariableDriver() {}

void SLdrEffectVariableDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEffectVariableDriver::Load(SLdrEffectVariableDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x82f0e6ba:
      SLdrEffectExternalVariableInfo::Load(to.mEffectExternalVariableInfo, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEffectVariableDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x82f0e6ba:
      size += SLdrEffectExternalVariableInfo::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrEffectVariableDriver::DeepCopyTo(const SLdrEffectVariableDriver& from, SLdrEffectVariableDriver& to) {
  SLdrEffectExternalVariableInfo::DeepCopyTo(from.mEffectExternalVariableInfo, to.mEffectExternalVariableInfo);
}

SLdrEffectVariableDriver SLdrEffectVariableDriver::MakeCopy(const SLdrEffectVariableDriver& from) {
  SLdrEffectVariableDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEffectVariableDriver);
