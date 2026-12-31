// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGroundColliderParameters.hpp"

SLdrGroundColliderParameters::SLdrGroundColliderParameters()
: x0_(0.3f)
, x4_(0.3f)
, x8_(0)
, xc_(0) {}

SLdrGroundColliderParameters::~SLdrGroundColliderParameters() {}

void SLdrGroundColliderParameters::Load(SLdrGroundColliderParameters& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcd906b3d:
      to.x0_ = in.ReadReal32();
      break;
    case 0x1748a9cf:
      to.x4_ = in.ReadReal32();
      break;
    case 0x159014c4:
      to.x8_ = in.ReadUint32();
      break;
    case 0x89b05b01:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGroundColliderParameters::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGroundColliderParameters::DeepCopyTo(const SLdrGroundColliderParameters& from, SLdrGroundColliderParameters& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrGroundColliderParameters SLdrGroundColliderParameters::MakeCopy(const SLdrGroundColliderParameters& from) {
  SLdrGroundColliderParameters copy;
  DeepCopyTo(from, copy);
  return copy;
}
