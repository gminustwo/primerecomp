// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealNumber.hpp"

SLdrRealNumber::SLdrRealNumber()
: x8_(0.0f)
, xc_(false) {}

SLdrRealNumber::~SLdrRealNumber() {}

void SLdrRealNumber::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRealNumber::Load(SLdrRealNumber& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x34221c6d:
      to.x8_ = in.ReadReal32();
      break;
    case 0xf96c80c6:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealNumber::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRealNumber::DeepCopyTo(const SLdrRealNumber& from, SLdrRealNumber& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrRealNumber SLdrRealNumber::MakeCopy(const SLdrRealNumber& from) {
  SLdrRealNumber copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRealNumber);
