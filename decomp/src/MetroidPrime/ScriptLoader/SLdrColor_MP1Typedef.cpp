// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"

SLdrColor_MP1Typedef::SLdrColor_MP1Typedef()
: mR(1.0f)
, mG(1.0f)
, mB(1.0f)
, mA(1.0f) {}

SLdrColor_MP1Typedef::~SLdrColor_MP1Typedef() {}

void SLdrColor_MP1Typedef::Load(SLdrColor_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x110889d1:
      to.mR = in.ReadReal32();
      break;
    case 0x8a7aff22:
      to.mG = in.ReadReal32();
      break;
    case 0x2a5349e9:
      to.mB = in.ReadReal32();
      break;
    case 0xe364c93a:
      to.mA = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrColor_MP1Typedef::DeepCopyTo(const SLdrColor_MP1Typedef& from, SLdrColor_MP1Typedef& to) {
  to.mR = from.mR;
  to.mG = from.mG;
  to.mB = from.mB;
  to.mA = from.mA;
}

SLdrColor_MP1Typedef SLdrColor_MP1Typedef::MakeCopy(const SLdrColor_MP1Typedef& from) {
  SLdrColor_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
