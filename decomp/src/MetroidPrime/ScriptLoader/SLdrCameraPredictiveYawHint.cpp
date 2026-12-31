// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraPredictiveYawHint.hpp"

SLdrCameraPredictiveYawHint::SLdrCameraPredictiveYawHint()
: mPriority(0.0f)
, mMinRate(1.0f)
, mMaxRate(1e+05f) {}

SLdrCameraPredictiveYawHint::~SLdrCameraPredictiveYawHint() {}

void SLdrCameraPredictiveYawHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraPredictiveYawHint::Load(SLdrCameraPredictiveYawHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1086015a:
      to.mPriority = in.ReadReal32();
      break;
    case 0x2cd283b2:
      to.mMinRate = in.ReadReal32();
      break;
    case 0x24b2f78c:
      to.mMaxRate = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraPredictiveYawHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraPredictiveYawHint::DeepCopyTo(const SLdrCameraPredictiveYawHint& from, SLdrCameraPredictiveYawHint& to) {
  to.mPriority = from.mPriority;
  to.mMinRate = from.mMinRate;
  to.mMaxRate = from.mMaxRate;
}

SLdrCameraPredictiveYawHint SLdrCameraPredictiveYawHint::MakeCopy(const SLdrCameraPredictiveYawHint& from) {
  SLdrCameraPredictiveYawHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraPredictiveYawHint);
