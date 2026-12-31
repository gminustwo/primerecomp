// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCoverPointMP1.hpp"

SLdrCoverPointMP1::SLdrCoverPointMP1()
: mFlags(1)
, mHorizontalAngle(1.8e+02f)
, mVerticalAngle(9e+01f)
, mCoverTime(1e+01f)
, mCrouch(true) {}

SLdrCoverPointMP1::~SLdrCoverPointMP1() {}

void SLdrCoverPointMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCoverPointMP1::Load(SLdrCoverPointMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0e460499:
      to.mFlags = in.ReadInt32();
      break;
    case 0xb353cf84:
      to.mHorizontalAngle = in.ReadReal32();
      break;
    case 0x5c0b4ef7:
      to.mVerticalAngle = in.ReadReal32();
      break;
    case 0x4f29cd54:
      to.mCoverTime = in.ReadReal32();
      break;
    case 0xd3828f26:
      to.mCrouch = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCoverPointMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCoverPointMP1::DeepCopyTo(const SLdrCoverPointMP1& from, SLdrCoverPointMP1& to) {
  to.mFlags = from.mFlags;
  to.mHorizontalAngle = from.mHorizontalAngle;
  to.mVerticalAngle = from.mVerticalAngle;
  to.mCoverTime = from.mCoverTime;
  to.mCrouch = from.mCrouch;
}

SLdrCoverPointMP1 SLdrCoverPointMP1::MakeCopy(const SLdrCoverPointMP1& from) {
  SLdrCoverPointMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCoverPointMP1);
