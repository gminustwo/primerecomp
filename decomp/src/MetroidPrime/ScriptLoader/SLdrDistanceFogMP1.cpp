// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDistanceFogMP1.hpp"

SLdrDistanceFogMP1::SLdrDistanceFogMP1()
: mFogMode(0)
, mColorDelta(0.0f)
, mExplicit(false) {}

SLdrDistanceFogMP1::~SLdrDistanceFogMP1() {}

void SLdrDistanceFogMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDistanceFogMP1::Load(SLdrDistanceFogMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0c324b15:
      SLdrColor_MP1Typedef::Load(to.mColor, in, context);
      break;
    case 0xf35bf489:
      SLdrNearFarPlane_MP1Typedef::Load(to.mRange, in, context);
      break;
    case 0x6d94c183:
      SLdrNearFarPlane_MP1Typedef::Load(to.mRangeDelta, in, context);
      break;
    case 0x9adf3eba:
      to.mFogMode = in.ReadInt32();
      break;
    case 0xe6392b4b:
      to.mColorDelta = in.ReadReal32();
      break;
    case 0xd01b8cab:
      to.mExplicit = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDistanceFogMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0c324b15:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf35bf489:
      size += SLdrNearFarPlane_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6d94c183:
      size += SLdrNearFarPlane_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDistanceFogMP1::DeepCopyTo(const SLdrDistanceFogMP1& from, SLdrDistanceFogMP1& to) {
  SLdrColor_MP1Typedef::DeepCopyTo(from.mColor, to.mColor);
  SLdrNearFarPlane_MP1Typedef::DeepCopyTo(from.mRange, to.mRange);
  SLdrNearFarPlane_MP1Typedef::DeepCopyTo(from.mRangeDelta, to.mRangeDelta);
  to.mFogMode = from.mFogMode;
  to.mColorDelta = from.mColorDelta;
  to.mExplicit = from.mExplicit;
}

SLdrDistanceFogMP1 SLdrDistanceFogMP1::MakeCopy(const SLdrDistanceFogMP1& from) {
  SLdrDistanceFogMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDistanceFogMP1);
