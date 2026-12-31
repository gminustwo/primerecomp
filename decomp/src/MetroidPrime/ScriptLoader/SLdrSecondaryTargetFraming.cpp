// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSecondaryTargetFraming.hpp"

SLdrSecondaryTargetFraming::SLdrSecondaryTargetFraming()
: mMaxTargetDistance(15.0f)
, mMaxExtraDistance(8.0f)
, mPadding(0.5f) {}

SLdrSecondaryTargetFraming::~SLdrSecondaryTargetFraming() {}

void SLdrSecondaryTargetFraming::Load(SLdrSecondaryTargetFraming& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x42d77d2d:
      to.mMaxTargetDistance = in.ReadReal32();
      break;
    case 0x7e0b2997:
      to.mMaxExtraDistance = in.ReadReal32();
      break;
    case 0xa848f54b:
      to.mPadding = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSecondaryTargetFraming::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSecondaryTargetFraming::DeepCopyTo(const SLdrSecondaryTargetFraming& from, SLdrSecondaryTargetFraming& to) {
  to.mMaxTargetDistance = from.mMaxTargetDistance;
  to.mMaxExtraDistance = from.mMaxExtraDistance;
  to.mPadding = from.mPadding;
}

SLdrSecondaryTargetFraming SLdrSecondaryTargetFraming::MakeCopy(const SLdrSecondaryTargetFraming& from) {
  SLdrSecondaryTargetFraming copy;
  DeepCopyTo(from, copy);
  return copy;
}
