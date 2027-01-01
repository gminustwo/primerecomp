// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrObjectTypeFilter.hpp"

SLdrObjectTypeFilter::SLdrObjectTypeFilter()
: x0_(false) {}

SLdrObjectTypeFilter::~SLdrObjectTypeFilter() {}

void SLdrObjectTypeFilter::Load(SLdrObjectTypeFilter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc8ae6e95:
      to.x0_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrObjectTypeFilter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrObjectTypeFilter::DeepCopyTo(const SLdrObjectTypeFilter& from, SLdrObjectTypeFilter& to) {
  to.x0_ = from.x0_;
}

SLdrObjectTypeFilter SLdrObjectTypeFilter::MakeCopy(const SLdrObjectTypeFilter& from) {
  SLdrObjectTypeFilter copy;
  DeepCopyTo(from, copy);
  return copy;
}
