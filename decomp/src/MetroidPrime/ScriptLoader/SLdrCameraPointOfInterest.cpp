// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraPointOfInterest.hpp"

SLdrCameraPointOfInterest::SLdrCameraPointOfInterest()
: mPriority(0.0f)
, mMinRate(1.0f)
, mMaxRate(1e+05f) {}

SLdrCameraPointOfInterest::~SLdrCameraPointOfInterest() {}

void SLdrCameraPointOfInterest::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraPointOfInterest::Load(SLdrCameraPointOfInterest& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe6bdda69:
      to.mPriority = in.ReadReal32();
      break;
    case 0x9109e0c6:
      to.mMinRate = in.ReadReal32();
      break;
    case 0xbcb3c074:
      to.mMaxRate = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraPointOfInterest::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraPointOfInterest::DeepCopyTo(const SLdrCameraPointOfInterest& from, SLdrCameraPointOfInterest& to) {
  to.mPriority = from.mPriority;
  to.mMinRate = from.mMinRate;
  to.mMaxRate = from.mMaxRate;
}

SLdrCameraPointOfInterest SLdrCameraPointOfInterest::MakeCopy(const SLdrCameraPointOfInterest& from) {
  SLdrCameraPointOfInterest copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraPointOfInterest);
