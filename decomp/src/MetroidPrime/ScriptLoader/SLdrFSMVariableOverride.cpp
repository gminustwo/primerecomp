// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFSMVariableOverride.hpp"

SLdrFSMVariableOverride::SLdrFSMVariableOverride()
: mVariable(CStringCRC32(0xffffffff, ""))
, mValue(0.0f) {}

SLdrFSMVariableOverride::~SLdrFSMVariableOverride() {}

void SLdrFSMVariableOverride::Load(SLdrFSMVariableOverride& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x59345350:
      to.mVariable.FromStream(in);
      break;
    case 0x423888bd:
      to.mValue = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFSMVariableOverride::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFSMVariableOverride::DeepCopyTo(const SLdrFSMVariableOverride& from, SLdrFSMVariableOverride& to) {
  to.mVariable = from.mVariable;
  to.mValue = from.mValue;
}

SLdrFSMVariableOverride SLdrFSMVariableOverride::MakeCopy(const SLdrFSMVariableOverride& from) {
  SLdrFSMVariableOverride copy;
  DeepCopyTo(from, copy);
  return copy;
}
