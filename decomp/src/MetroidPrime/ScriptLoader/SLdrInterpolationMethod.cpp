// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInterpolationMethod.hpp"

SLdrInterpolationMethod::SLdrInterpolationMethod()
: mInterpolationControlType(ELdrInterpolationControlType(1))
, mEaseIn(0.25f)
, mEaseOut(0.75f)
, mDuration(1.0f) {}

SLdrInterpolationMethod::~SLdrInterpolationMethod() {}

void SLdrInterpolationMethod::Load(SLdrInterpolationMethod& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf3b980bd:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x9101b475:
      to.mInterpolationControlType = LdrToEnum_InterpolationControlType(in);
      break;
    case 0x03dd8d35:
      to.mEaseIn = in.ReadReal32();
      break;
    case 0xfbf39366:
      to.mEaseOut = in.ReadReal32();
      break;
    case 0x716734a4:
      to.mDuration = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInterpolationMethod::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf3b980bd:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrInterpolationMethod::DeepCopyTo(const SLdrInterpolationMethod& from, SLdrInterpolationMethod& to) {
  to.mSpline = from.mSpline;
  to.mInterpolationControlType = from.mInterpolationControlType;
  to.mEaseIn = from.mEaseIn;
  to.mEaseOut = from.mEaseOut;
  to.mDuration = from.mDuration;
}

SLdrInterpolationMethod SLdrInterpolationMethod::MakeCopy(const SLdrInterpolationMethod& from) {
  SLdrInterpolationMethod copy;
  DeepCopyTo(from, copy);
  return copy;
}
