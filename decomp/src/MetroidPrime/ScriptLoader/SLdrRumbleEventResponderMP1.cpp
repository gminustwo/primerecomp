// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRumbleEventResponderMP1.hpp"

SLdrRumbleEventResponderMP1::SLdrRumbleEventResponderMP1()
: x8_(CDataEnumValue::Invalid())
, xc_(0.0f) {}

SLdrRumbleEventResponderMP1::~SLdrRumbleEventResponderMP1() {}

void SLdrRumbleEventResponderMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRumbleEventResponderMP1::Load(SLdrRumbleEventResponderMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc4613c71:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x9a5f6deb:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRumbleEventResponderMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRumbleEventResponderMP1::DeepCopyTo(const SLdrRumbleEventResponderMP1& from, SLdrRumbleEventResponderMP1& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrRumbleEventResponderMP1 SLdrRumbleEventResponderMP1::MakeCopy(const SLdrRumbleEventResponderMP1& from) {
  SLdrRumbleEventResponderMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRumbleEventResponderMP1);
