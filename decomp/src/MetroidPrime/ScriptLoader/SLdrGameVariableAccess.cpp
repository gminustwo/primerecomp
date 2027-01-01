// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameVariableAccess.hpp"

SLdrGameVariableAccess::SLdrGameVariableAccess()
: mGameVariableAccessType(ELdrGameVariableAccessType(0)) {}

SLdrGameVariableAccess::~SLdrGameVariableAccess() {}

void SLdrGameVariableAccess::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGameVariableAccess::Load(SLdrGameVariableAccess& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xecb6f106:
      to.mGameVariableAccessType = LdrToEnum_GameVariableAccessType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameVariableAccess::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameVariableAccess::DeepCopyTo(const SLdrGameVariableAccess& from, SLdrGameVariableAccess& to) {
  to.mGameVariableAccessType = from.mGameVariableAccessType;
}

SLdrGameVariableAccess SLdrGameVariableAccess::MakeCopy(const SLdrGameVariableAccess& from) {
  SLdrGameVariableAccess copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGameVariableAccess);
