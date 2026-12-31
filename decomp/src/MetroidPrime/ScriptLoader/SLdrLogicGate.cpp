// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLogicGate.hpp"

SLdrLogicGate::SLdrLogicGate()
: mLogicGateType(ELdrLogicGateType(0)) {}

SLdrLogicGate::~SLdrLogicGate() {}

void SLdrLogicGate::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLogicGate::Load(SLdrLogicGate& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xaaa512e4:
      to.mLogicGateType = LdrToEnum_LogicGateType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLogicGate::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLogicGate::DeepCopyTo(const SLdrLogicGate& from, SLdrLogicGate& to) {
  to.mLogicGateType = from.mLogicGateType;
}

SLdrLogicGate SLdrLogicGate::MakeCopy(const SLdrLogicGate& from) {
  SLdrLogicGate copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLogicGate);
