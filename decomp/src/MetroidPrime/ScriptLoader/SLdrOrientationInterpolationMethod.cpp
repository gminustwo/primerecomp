// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOrientationInterpolationMethod.hpp"

SLdrOrientationInterpolationMethod::SLdrOrientationInterpolationMethod()
: mInterpolationOrientationType(ELdrInterpolationOrientationType(2)) {}

SLdrOrientationInterpolationMethod::~SLdrOrientationInterpolationMethod() {}

void SLdrOrientationInterpolationMethod::Load(SLdrOrientationInterpolationMethod& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x83d0605c:
      SLdrInterpolationMethod::Load(to.mInterpolationMethod, in, context);
      break;
    case 0x6eff91bb:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0x49f12777:
      to.mInterpolationOrientationType = LdrToEnum_InterpolationOrientationType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOrientationInterpolationMethod::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x83d0605c:
      size += SLdrInterpolationMethod::CalculateAllocatedMemorySize(in);
      break;
    case 0x6eff91bb:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrOrientationInterpolationMethod::DeepCopyTo(const SLdrOrientationInterpolationMethod& from, SLdrOrientationInterpolationMethod& to) {
  SLdrInterpolationMethod::DeepCopyTo(from.mInterpolationMethod, to.mInterpolationMethod);
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mInterpolationOrientationType = from.mInterpolationOrientationType;
}

SLdrOrientationInterpolationMethod SLdrOrientationInterpolationMethod::MakeCopy(const SLdrOrientationInterpolationMethod& from) {
  SLdrOrientationInterpolationMethod copy;
  DeepCopyTo(from, copy);
  return copy;
}
