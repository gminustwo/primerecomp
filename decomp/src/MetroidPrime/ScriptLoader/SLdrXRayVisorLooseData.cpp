// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrXRayVisorLooseData.hpp"

SLdrXRayVisorLooseData::SLdrXRayVisorLooseData()
: mExposure(7.0f)
, x4_(0.71f)
, x8_(0.8f)
, xc_(0.0f)
, x10_(0.0f) {}

SLdrXRayVisorLooseData::~SLdrXRayVisorLooseData() {}

void SLdrXRayVisorLooseData::Load(SLdrXRayVisorLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3bc8a4fe:
      to.mExposure = in.ReadReal32();
      break;
    case 0xb0362dd3:
      to.x4_ = in.ReadReal32();
      break;
    case 0xcb6b7b17:
      to.x8_ = in.ReadReal32();
      break;
    case 0xdfd5fd35:
      to.xc_ = in.ReadReal32();
      break;
    case 0x7abb486c:
      to.x10_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrXRayVisorLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrXRayVisorLooseData::DeepCopyTo(const SLdrXRayVisorLooseData& from, SLdrXRayVisorLooseData& to) {
  to.mExposure = from.mExposure;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrXRayVisorLooseData SLdrXRayVisorLooseData::MakeCopy(const SLdrXRayVisorLooseData& from) {
  SLdrXRayVisorLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
