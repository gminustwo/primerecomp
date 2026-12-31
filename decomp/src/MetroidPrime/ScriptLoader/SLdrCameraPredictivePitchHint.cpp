// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraPredictivePitchHint.hpp"

SLdrCameraPredictivePitchHint::SLdrCameraPredictivePitchHint()
: mPitch(0.0f)
, mPriority(1e+02f)
, mMinRate(0.0f)
, mMaxRate(1e+04f) {}

SLdrCameraPredictivePitchHint::~SLdrCameraPredictivePitchHint() {}

void SLdrCameraPredictivePitchHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraPredictivePitchHint::Load(SLdrCameraPredictivePitchHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x49010655:
      to.mPitch = in.ReadReal32();
      break;
    case 0x8377777c:
      to.mPriority = in.ReadReal32();
      break;
    case 0xaa067e12:
      to.mMinRate = in.ReadReal32();
      break;
    case 0x4fedab3c:
      to.mMaxRate = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraPredictivePitchHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraPredictivePitchHint::DeepCopyTo(const SLdrCameraPredictivePitchHint& from, SLdrCameraPredictivePitchHint& to) {
  to.mPitch = from.mPitch;
  to.mPriority = from.mPriority;
  to.mMinRate = from.mMinRate;
  to.mMaxRate = from.mMaxRate;
}

SLdrCameraPredictivePitchHint SLdrCameraPredictivePitchHint::MakeCopy(const SLdrCameraPredictivePitchHint& from) {
  SLdrCameraPredictivePitchHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraPredictivePitchHint);
