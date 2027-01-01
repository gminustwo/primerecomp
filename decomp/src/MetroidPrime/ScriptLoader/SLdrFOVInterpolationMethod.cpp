// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFOVInterpolationMethod.hpp"

SLdrFOVInterpolationMethod::SLdrFOVInterpolationMethod()
: mInterpolationFOVType(ELdrInterpolationFOVType(1)) {}

SLdrFOVInterpolationMethod::~SLdrFOVInterpolationMethod() {}

void SLdrFOVInterpolationMethod::Load(SLdrFOVInterpolationMethod& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4d172d8c:
      SLdrInterpolationMethod::Load(to.mInterpolationMethod, in, context);
      break;
    case 0x482167b4:
      to.mInterpolationFOVType = LdrToEnum_InterpolationFOVType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFOVInterpolationMethod::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4d172d8c:
      size += SLdrInterpolationMethod::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFOVInterpolationMethod::DeepCopyTo(const SLdrFOVInterpolationMethod& from, SLdrFOVInterpolationMethod& to) {
  SLdrInterpolationMethod::DeepCopyTo(from.mInterpolationMethod, to.mInterpolationMethod);
  to.mInterpolationFOVType = from.mInterpolationFOVType;
}

SLdrFOVInterpolationMethod SLdrFOVInterpolationMethod::MakeCopy(const SLdrFOVInterpolationMethod& from) {
  SLdrFOVInterpolationMethod copy;
  DeepCopyTo(from, copy);
  return copy;
}
