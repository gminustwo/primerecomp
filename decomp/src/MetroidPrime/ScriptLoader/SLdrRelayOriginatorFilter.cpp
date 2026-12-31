// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayOriginatorFilter.hpp"

SLdrRelayOriginatorFilter::SLdrRelayOriginatorFilter() {}

SLdrRelayOriginatorFilter::~SLdrRelayOriginatorFilter() {}

void SLdrRelayOriginatorFilter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRelayOriginatorFilter::Load(SLdrRelayOriginatorFilter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf8ad36df:
      SLdrObjectTypeFilter::Load(to.mObjectTypeFilter, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRelayOriginatorFilter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf8ad36df:
      size += SLdrObjectTypeFilter::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRelayOriginatorFilter::DeepCopyTo(const SLdrRelayOriginatorFilter& from, SLdrRelayOriginatorFilter& to) {
  SLdrObjectTypeFilter::DeepCopyTo(from.mObjectTypeFilter, to.mObjectTypeFilter);
}

SLdrRelayOriginatorFilter SLdrRelayOriginatorFilter::MakeCopy(const SLdrRelayOriginatorFilter& from) {
  SLdrRelayOriginatorFilter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRelayOriginatorFilter);
