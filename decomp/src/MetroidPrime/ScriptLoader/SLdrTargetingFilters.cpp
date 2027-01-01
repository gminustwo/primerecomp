// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetingFilters.hpp"

SLdrTargetingFilters::SLdrTargetingFilters()
: x0_(true)
, x1_(true)
, x2_(true)
, x3_(false) {}

SLdrTargetingFilters::~SLdrTargetingFilters() {}

void SLdrTargetingFilters::Load(SLdrTargetingFilters& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb45fedba:
      to.x0_ = in.ReadBool();
      break;
    case 0x8196e839:
      to.x1_ = in.ReadBool();
      break;
    case 0xf26e1d58:
      to.x2_ = in.ReadBool();
      break;
    case 0xecd3280c:
      to.x3_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetingFilters::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetingFilters::DeepCopyTo(const SLdrTargetingFilters& from, SLdrTargetingFilters& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
}

SLdrTargetingFilters SLdrTargetingFilters::MakeCopy(const SLdrTargetingFilters& from) {
  SLdrTargetingFilters copy;
  DeepCopyTo(from, copy);
  return copy;
}
