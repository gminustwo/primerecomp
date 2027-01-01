// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealNumberFunction.hpp"

SLdrRealNumberFunction::SLdrRealNumberFunction()
: mRealNumberFunctionType(ELdrRealNumberFunctionType(0)) {}

SLdrRealNumberFunction::~SLdrRealNumberFunction() {}

void SLdrRealNumberFunction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRealNumberFunction::Load(SLdrRealNumberFunction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x69aaea6a:
      to.mRealNumberFunctionType = LdrToEnum_RealNumberFunctionType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealNumberFunction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRealNumberFunction::DeepCopyTo(const SLdrRealNumberFunction& from, SLdrRealNumberFunction& to) {
  to.mRealNumberFunctionType = from.mRealNumberFunctionType;
}

SLdrRealNumberFunction SLdrRealNumberFunction::MakeCopy(const SLdrRealNumberFunction& from) {
  SLdrRealNumberFunction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRealNumberFunction);
