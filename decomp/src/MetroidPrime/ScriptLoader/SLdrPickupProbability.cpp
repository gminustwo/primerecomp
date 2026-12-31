// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupProbability.hpp"

SLdrPickupProbability::SLdrPickupProbability()
: mPickup(CDataEnumValue::Invalid())
, mProbability(0.0f) {}

SLdrPickupProbability::~SLdrPickupProbability() {}

void SLdrPickupProbability::Load(SLdrPickupProbability& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0d3f3624:
      to.mPickup = CDataEnumValue(in);
      break;
    case 0x33b1fc60:
      to.mProbability = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupProbability::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPickupProbability::DeepCopyTo(const SLdrPickupProbability& from, SLdrPickupProbability& to) {
  to.mPickup = from.mPickup;
  to.mProbability = from.mProbability;
}

SLdrPickupProbability SLdrPickupProbability::MakeCopy(const SLdrPickupProbability& from) {
  SLdrPickupProbability copy;
  DeepCopyTo(from, copy);
  return copy;
}
