// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

SLdrVector_MP1Typedef::SLdrVector_MP1Typedef()
: mX(0.0f)
, mY(0.0f)
, mZ(0.0f) {}

SLdrVector_MP1Typedef::~SLdrVector_MP1Typedef() {}

void SLdrVector_MP1Typedef::Load(SLdrVector_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2649e551:
      to.mX = in.ReadReal32();
      break;
    case 0xd2bb5bc6:
      to.mY = in.ReadReal32();
      break;
    case 0x7f9499b2:
      to.mZ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVector_MP1Typedef::DeepCopyTo(const SLdrVector_MP1Typedef& from, SLdrVector_MP1Typedef& to) {
  to.mX = from.mX;
  to.mY = from.mY;
  to.mZ = from.mZ;
}

SLdrVector_MP1Typedef SLdrVector_MP1Typedef::MakeCopy(const SLdrVector_MP1Typedef& from) {
  SLdrVector_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
