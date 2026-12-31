// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureHeadTracking.hpp"

SLdrCreatureHeadTracking::SLdrCreatureHeadTracking() {}

SLdrCreatureHeadTracking::~SLdrCreatureHeadTracking() {}

void SLdrCreatureHeadTracking::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureHeadTracking::Load(SLdrCreatureHeadTracking& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf83332e5:
      SLdrHeadTrackingSetup::Load(to.mHeadTrackingSetup, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureHeadTracking::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf83332e5:
      size += SLdrHeadTrackingSetup::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureHeadTracking::DeepCopyTo(const SLdrCreatureHeadTracking& from, SLdrCreatureHeadTracking& to) {
  SLdrHeadTrackingSetup::DeepCopyTo(from.mHeadTrackingSetup, to.mHeadTrackingSetup);
}

SLdrCreatureHeadTracking SLdrCreatureHeadTracking::MakeCopy(const SLdrCreatureHeadTracking& from) {
  SLdrCreatureHeadTracking copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureHeadTracking);
