// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimGridAxisTrackingData.hpp"

SLdrAnimGridAxisTrackingData::SLdrAnimGridAxisTrackingData()
: mMaxDelta(0.0f)
, mNegativeExtent(0.0f)
, mPositiveExtent(0.0f)
, mSpeed(0.0f)
, mOffset(0.0f) {}

SLdrAnimGridAxisTrackingData::~SLdrAnimGridAxisTrackingData() {}

void SLdrAnimGridAxisTrackingData::Load(SLdrAnimGridAxisTrackingData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfdd124e2:
      to.mMaxDelta = in.ReadReal32();
      break;
    case 0x1f88a835:
      to.mNegativeExtent = in.ReadReal32();
      break;
    case 0x956da9f0:
      to.mPositiveExtent = in.ReadReal32();
      break;
    case 0x76380701:
      to.mSpeed = in.ReadReal32();
      break;
    case 0xce60899c:
      to.mOffset = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimGridAxisTrackingData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimGridAxisTrackingData::DeepCopyTo(const SLdrAnimGridAxisTrackingData& from, SLdrAnimGridAxisTrackingData& to) {
  to.mMaxDelta = from.mMaxDelta;
  to.mNegativeExtent = from.mNegativeExtent;
  to.mPositiveExtent = from.mPositiveExtent;
  to.mSpeed = from.mSpeed;
  to.mOffset = from.mOffset;
}

SLdrAnimGridAxisTrackingData SLdrAnimGridAxisTrackingData::MakeCopy(const SLdrAnimGridAxisTrackingData& from) {
  SLdrAnimGridAxisTrackingData copy;
  DeepCopyTo(from, copy);
  return copy;
}
