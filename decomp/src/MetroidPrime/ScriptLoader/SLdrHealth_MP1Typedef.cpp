// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"

SLdrHealth_MP1Typedef::SLdrHealth_MP1Typedef()
: mHealth(5.0f)
, mKnockbackResistance(1.0f)
, x8_(true) {}

SLdrHealth_MP1Typedef::~SLdrHealth_MP1Typedef() {}

void SLdrHealth_MP1Typedef::Load(SLdrHealth_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb3b0c413:
      to.mHealth = in.ReadReal32();
      break;
    case 0x0b56aede:
      to.mKnockbackResistance = in.ReadReal32();
      break;
    case 0x5c3c4f92:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHealth_MP1Typedef::DeepCopyTo(const SLdrHealth_MP1Typedef& from, SLdrHealth_MP1Typedef& to) {
  to.mHealth = from.mHealth;
  to.mKnockbackResistance = from.mKnockbackResistance;
  to.x8_ = from.x8_;
}

SLdrHealth_MP1Typedef SLdrHealth_MP1Typedef::MakeCopy(const SLdrHealth_MP1Typedef& from) {
  SLdrHealth_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
