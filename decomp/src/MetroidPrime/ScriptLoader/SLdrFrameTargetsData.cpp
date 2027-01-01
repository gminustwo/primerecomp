// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFrameTargetsData.hpp"

SLdrFrameTargetsData::SLdrFrameTargetsData()
: mBias(0.0f)
, mMaxOffset(0.0f)
, mLimitOffset(false) {}

SLdrFrameTargetsData::~SLdrFrameTargetsData() {}

void SLdrFrameTargetsData::Load(SLdrFrameTargetsData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x35176679:
      to.mBias = in.ReadReal32();
      break;
    case 0x7c06946a:
      to.mMaxOffset = in.ReadReal32();
      break;
    case 0xce12fd30:
      to.mLimitOffset = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFrameTargetsData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFrameTargetsData::DeepCopyTo(const SLdrFrameTargetsData& from, SLdrFrameTargetsData& to) {
  to.mBias = from.mBias;
  to.mMaxOffset = from.mMaxOffset;
  to.mLimitOffset = from.mLimitOffset;
}

SLdrFrameTargetsData SLdrFrameTargetsData::MakeCopy(const SLdrFrameTargetsData& from) {
  SLdrFrameTargetsData copy;
  DeepCopyTo(from, copy);
  return copy;
}
