// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNearFarPlane_MP1Typedef.hpp"

SLdrNearFarPlane_MP1Typedef::SLdrNearFarPlane_MP1Typedef()
: mNearPlane(0.0f)
, mFarPlane(0.0f) {}

SLdrNearFarPlane_MP1Typedef::~SLdrNearFarPlane_MP1Typedef() {}

void SLdrNearFarPlane_MP1Typedef::Load(SLdrNearFarPlane_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3be56fc4:
      to.mNearPlane = in.ReadReal32();
      break;
    case 0x32d780ab:
      to.mFarPlane = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNearFarPlane_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrNearFarPlane_MP1Typedef::DeepCopyTo(const SLdrNearFarPlane_MP1Typedef& from, SLdrNearFarPlane_MP1Typedef& to) {
  to.mNearPlane = from.mNearPlane;
  to.mFarPlane = from.mFarPlane;
}

SLdrNearFarPlane_MP1Typedef SLdrNearFarPlane_MP1Typedef::MakeCopy(const SLdrNearFarPlane_MP1Typedef& from) {
  SLdrNearFarPlane_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
