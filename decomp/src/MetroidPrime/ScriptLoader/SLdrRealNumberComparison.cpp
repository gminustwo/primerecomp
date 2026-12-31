// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealNumberComparison.hpp"

SLdrRealNumberComparison::SLdrRealNumberComparison()
: mRelationalOperator(ELdrRelationalOperator(0)) {}

SLdrRealNumberComparison::~SLdrRealNumberComparison() {}

void SLdrRealNumberComparison::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRealNumberComparison::Load(SLdrRealNumberComparison& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x49f473cb:
      to.mRelationalOperator = LdrToEnum_RelationalOperator(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealNumberComparison::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRealNumberComparison::DeepCopyTo(const SLdrRealNumberComparison& from, SLdrRealNumberComparison& to) {
  to.mRelationalOperator = from.mRelationalOperator;
}

SLdrRealNumberComparison SLdrRealNumberComparison::MakeCopy(const SLdrRealNumberComparison& from) {
  SLdrRealNumberComparison copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRealNumberComparison);
