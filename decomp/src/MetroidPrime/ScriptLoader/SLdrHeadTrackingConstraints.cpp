// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHeadTrackingConstraints.hpp"

SLdrHeadTrackingConstraints::SLdrHeadTrackingConstraints()
: mUp(0.0f)
, mDown(0.0f)
, mSide(0.0f) {}

SLdrHeadTrackingConstraints::~SLdrHeadTrackingConstraints() {}

void SLdrHeadTrackingConstraints::Load(SLdrHeadTrackingConstraints& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x148eb003:
      to.mUp = in.ReadReal32();
      break;
    case 0x7ee6327f:
      to.mDown = in.ReadReal32();
      break;
    case 0x60ddf344:
      to.mSide = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHeadTrackingConstraints::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHeadTrackingConstraints::DeepCopyTo(const SLdrHeadTrackingConstraints& from, SLdrHeadTrackingConstraints& to) {
  to.mUp = from.mUp;
  to.mDown = from.mDown;
  to.mSide = from.mSide;
}

SLdrHeadTrackingConstraints SLdrHeadTrackingConstraints::MakeCopy(const SLdrHeadTrackingConstraints& from) {
  SLdrHeadTrackingConstraints copy;
  DeepCopyTo(from, copy);
  return copy;
}
