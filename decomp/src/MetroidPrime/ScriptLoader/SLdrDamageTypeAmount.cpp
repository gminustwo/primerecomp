// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDamageTypeAmount.hpp"

SLdrDamageTypeAmount::SLdrDamageTypeAmount()
: x0_(0)
, x4_(0)
, x8_(0)
, xc_(0)
, x10_(0) {}

SLdrDamageTypeAmount::~SLdrDamageTypeAmount() {}

void SLdrDamageTypeAmount::Load(SLdrDamageTypeAmount& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x10cdf62b:
      to.x0_ = in.ReadUint32();
      break;
    case 0x9606ee98:
      to.x4_ = in.ReadUint32();
      break;
    case 0xf40a6f71:
      to.x8_ = in.ReadUint32();
      break;
    case 0xb38874af:
      to.xc_ = in.ReadUint32();
      break;
    case 0x345f7629:
      to.x10_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDamageTypeAmount::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDamageTypeAmount::DeepCopyTo(const SLdrDamageTypeAmount& from, SLdrDamageTypeAmount& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrDamageTypeAmount SLdrDamageTypeAmount::MakeCopy(const SLdrDamageTypeAmount& from) {
  SLdrDamageTypeAmount copy;
  DeepCopyTo(from, copy);
  return copy;
}
