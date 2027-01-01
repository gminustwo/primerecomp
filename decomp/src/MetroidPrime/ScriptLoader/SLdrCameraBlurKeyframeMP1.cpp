// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraBlurKeyframeMP1.hpp"

SLdrCameraBlurKeyframeMP1::SLdrCameraBlurKeyframeMP1()
: mType(0)
, mAmount(0.0f)
, x10_(0)
, mTimeIn(0.0f)
, mTimeOut(0.0f) {}

SLdrCameraBlurKeyframeMP1::~SLdrCameraBlurKeyframeMP1() {}

void SLdrCameraBlurKeyframeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraBlurKeyframeMP1::Load(SLdrCameraBlurKeyframeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4eabcae7:
      to.mType = in.ReadInt32();
      break;
    case 0x1a38a901:
      to.mAmount = in.ReadReal32();
      break;
    case 0x14565ac4:
      to.x10_ = in.ReadUint32();
      break;
    case 0xc6ad2fcf:
      to.mTimeIn = in.ReadReal32();
      break;
    case 0xb9570750:
      to.mTimeOut = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraBlurKeyframeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraBlurKeyframeMP1::DeepCopyTo(const SLdrCameraBlurKeyframeMP1& from, SLdrCameraBlurKeyframeMP1& to) {
  to.mType = from.mType;
  to.mAmount = from.mAmount;
  to.x10_ = from.x10_;
  to.mTimeIn = from.mTimeIn;
  to.mTimeOut = from.mTimeOut;
}

SLdrCameraBlurKeyframeMP1 SLdrCameraBlurKeyframeMP1::MakeCopy(const SLdrCameraBlurKeyframeMP1& from) {
  SLdrCameraBlurKeyframeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraBlurKeyframeMP1);
