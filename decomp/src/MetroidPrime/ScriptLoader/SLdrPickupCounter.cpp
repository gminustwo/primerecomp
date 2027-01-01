// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupCounter.hpp"

SLdrPickupCounter::SLdrPickupCounter()
: mPickup(CDataEnumValue::Invalid())
, mCount(0) {}

SLdrPickupCounter::~SLdrPickupCounter() {}

void SLdrPickupCounter::Load(SLdrPickupCounter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x96ee8885:
      to.mPickup = CDataEnumValue(in);
      break;
    case 0xffe9978b:
      to.mCount = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupCounter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPickupCounter::DeepCopyTo(const SLdrPickupCounter& from, SLdrPickupCounter& to) {
  to.mPickup = from.mPickup;
  to.mCount = from.mCount;
}

SLdrPickupCounter SLdrPickupCounter::MakeCopy(const SLdrPickupCounter& from) {
  SLdrPickupCounter copy;
  DeepCopyTo(from, copy);
  return copy;
}
