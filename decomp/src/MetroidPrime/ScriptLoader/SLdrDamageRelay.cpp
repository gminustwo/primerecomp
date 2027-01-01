// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDamageRelay.hpp"

SLdrDamageRelay::SLdrDamageRelay()
: x8_(1.0f)
, xc_(0)
, x10_(false) {}

SLdrDamageRelay::~SLdrDamageRelay() {}

void SLdrDamageRelay::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDamageRelay::Load(SLdrDamageRelay& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2d890793:
      to.x8_ = in.ReadReal32();
      break;
    case 0xfcf19f48:
      to.xc_ = in.ReadUint32();
      break;
    case 0xcfb8cec3:
      to.x10_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDamageRelay::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDamageRelay::DeepCopyTo(const SLdrDamageRelay& from, SLdrDamageRelay& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrDamageRelay SLdrDamageRelay::MakeCopy(const SLdrDamageRelay& from) {
  SLdrDamageRelay copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDamageRelay);
