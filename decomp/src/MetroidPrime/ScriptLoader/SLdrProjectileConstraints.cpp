// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileConstraints.hpp"

SLdrProjectileConstraints::SLdrProjectileConstraints()
: x0_(3.0f)
, x4_(6e+01f)
, x8_(-45.0f)
, xc_(7e+01f)
, x10_(1.8e+02f)
, x14_(5e+01f) {}

SLdrProjectileConstraints::~SLdrProjectileConstraints() {}

void SLdrProjectileConstraints::Load(SLdrProjectileConstraints& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8552b168:
      to.x0_ = in.ReadReal32();
      break;
    case 0x18ae2ecd:
      to.x4_ = in.ReadReal32();
      break;
    case 0x6ae02821:
      to.x8_ = in.ReadReal32();
      break;
    case 0xacfbeb0c:
      to.xc_ = in.ReadReal32();
      break;
    case 0x34c49f3b:
      to.x10_ = in.ReadReal32();
      break;
    case 0xe4781857:
      to.x14_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileConstraints::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProjectileConstraints::DeepCopyTo(const SLdrProjectileConstraints& from, SLdrProjectileConstraints& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
}

SLdrProjectileConstraints SLdrProjectileConstraints::MakeCopy(const SLdrProjectileConstraints& from) {
  SLdrProjectileConstraints copy;
  DeepCopyTo(from, copy);
  return copy;
}
