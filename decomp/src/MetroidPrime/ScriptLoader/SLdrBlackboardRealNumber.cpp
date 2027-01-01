// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBlackboardRealNumber.hpp"

SLdrBlackboardRealNumber::SLdrBlackboardRealNumber()
: x8_(CDataEnumValue::Invalid())
, xc_(0) {}

SLdrBlackboardRealNumber::~SLdrBlackboardRealNumber() {}

void SLdrBlackboardRealNumber::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBlackboardRealNumber::Load(SLdrBlackboardRealNumber& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3e9a24ea:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x0083def9:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBlackboardRealNumber::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBlackboardRealNumber::DeepCopyTo(const SLdrBlackboardRealNumber& from, SLdrBlackboardRealNumber& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrBlackboardRealNumber SLdrBlackboardRealNumber::MakeCopy(const SLdrBlackboardRealNumber& from) {
  SLdrBlackboardRealNumber copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBlackboardRealNumber);
