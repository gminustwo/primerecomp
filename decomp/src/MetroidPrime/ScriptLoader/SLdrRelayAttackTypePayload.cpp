// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayAttackTypePayload.hpp"

SLdrRelayAttackTypePayload::SLdrRelayAttackTypePayload()
: x8_(CDataEnumValue::Invalid()) {}

SLdrRelayAttackTypePayload::~SLdrRelayAttackTypePayload() {}

void SLdrRelayAttackTypePayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRelayAttackTypePayload::Load(SLdrRelayAttackTypePayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd341ac75:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRelayAttackTypePayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRelayAttackTypePayload::DeepCopyTo(const SLdrRelayAttackTypePayload& from, SLdrRelayAttackTypePayload& to) {
  to.x8_ = from.x8_;
}

SLdrRelayAttackTypePayload SLdrRelayAttackTypePayload::MakeCopy(const SLdrRelayAttackTypePayload& from) {
  SLdrRelayAttackTypePayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRelayAttackTypePayload);
