// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMotionInterpolationMethod.hpp"

SLdrMotionInterpolationMethod::SLdrMotionInterpolationMethod()
: mInterpolationMotionType(ELdrInterpolationMotionType(1))
, mSplineType(ELdrSplineType(3)) {}

SLdrMotionInterpolationMethod::~SLdrMotionInterpolationMethod() {}

void SLdrMotionInterpolationMethod::Load(SLdrMotionInterpolationMethod& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0cd52a5d:
      SLdrInterpolationMethod::Load(to.mInterpolationMethod, in, context);
      break;
    case 0x3abb8eb6:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0xa1669880:
      to.mInterpolationMotionType = LdrToEnum_InterpolationMotionType(in);
      break;
    case 0x55e71e73:
      to.mSplineType = LdrToEnum_SplineType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMotionInterpolationMethod::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0cd52a5d:
      size += SLdrInterpolationMethod::CalculateAllocatedMemorySize(in);
      break;
    case 0x3abb8eb6:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMotionInterpolationMethod::DeepCopyTo(const SLdrMotionInterpolationMethod& from, SLdrMotionInterpolationMethod& to) {
  SLdrInterpolationMethod::DeepCopyTo(from.mInterpolationMethod, to.mInterpolationMethod);
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mInterpolationMotionType = from.mInterpolationMotionType;
  to.mSplineType = from.mSplineType;
}

SLdrMotionInterpolationMethod SLdrMotionInterpolationMethod::MakeCopy(const SLdrMotionInterpolationMethod& from) {
  SLdrMotionInterpolationMethod copy;
  DeepCopyTo(from, copy);
  return copy;
}
