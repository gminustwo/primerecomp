// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFleePoint.hpp"

SLdrFleePoint::SLdrFleePoint() {}

SLdrFleePoint::~SLdrFleePoint() {}

void SLdrFleePoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFleePoint::Load(SLdrFleePoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe7e167c8:
      SLdrAIPostCommonData::Load(to.mAIPostCommonData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFleePoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe7e167c8:
      size += SLdrAIPostCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFleePoint::DeepCopyTo(const SLdrFleePoint& from, SLdrFleePoint& to) {
  SLdrAIPostCommonData::DeepCopyTo(from.mAIPostCommonData, to.mAIPostCommonData);
}

SLdrFleePoint SLdrFleePoint::MakeCopy(const SLdrFleePoint& from) {
  SLdrFleePoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFleePoint);
