// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPointOfInterest.hpp"

SLdrPointOfInterest::SLdrPointOfInterest() {}

SLdrPointOfInterest::~SLdrPointOfInterest() {}

void SLdrPointOfInterest::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPointOfInterest::Load(SLdrPointOfInterest& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd5dc1153:
      SLdrAIPostCommonData::Load(to.mAIPostCommonData, in, context);
      break;
    case 0x99449465:
      SLdrFactionFlags::Load(to.mFactionFlags, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPointOfInterest::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd5dc1153:
      size += SLdrAIPostCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0x99449465:
      size += SLdrFactionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPointOfInterest::DeepCopyTo(const SLdrPointOfInterest& from, SLdrPointOfInterest& to) {
  SLdrAIPostCommonData::DeepCopyTo(from.mAIPostCommonData, to.mAIPostCommonData);
  SLdrFactionFlags::DeepCopyTo(from.mFactionFlags, to.mFactionFlags);
}

SLdrPointOfInterest SLdrPointOfInterest::MakeCopy(const SLdrPointOfInterest& from) {
  SLdrPointOfInterest copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPointOfInterest);
