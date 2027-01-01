// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRandomRelayMP1.hpp"

SLdrRandomRelayMP1::SLdrRandomRelayMP1()
: mSendSetSize(1)
, mSendSetVariance(0)
, mPercentSize(false) {}

SLdrRandomRelayMP1::~SLdrRandomRelayMP1() {}

void SLdrRandomRelayMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRandomRelayMP1::Load(SLdrRandomRelayMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0b055f80:
      to.mSendSetSize = in.ReadInt32();
      break;
    case 0xe8ec80a9:
      to.mSendSetVariance = in.ReadInt32();
      break;
    case 0x81ea2038:
      to.mPercentSize = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRandomRelayMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRandomRelayMP1::DeepCopyTo(const SLdrRandomRelayMP1& from, SLdrRandomRelayMP1& to) {
  to.mSendSetSize = from.mSendSetSize;
  to.mSendSetVariance = from.mSendSetVariance;
  to.mPercentSize = from.mPercentSize;
}

SLdrRandomRelayMP1 SLdrRandomRelayMP1::MakeCopy(const SLdrRandomRelayMP1& from) {
  SLdrRandomRelayMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRandomRelayMP1);
