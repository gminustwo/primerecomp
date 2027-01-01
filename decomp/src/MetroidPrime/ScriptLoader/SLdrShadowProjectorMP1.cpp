// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrShadowProjectorMP1.hpp"

SLdrShadowProjectorMP1::SLdrShadowProjectorMP1()
: mScale(1.0f)
, mZOffsetAdjust(1e+02f)
, mOpacity(0.5f)
, mOpacityRecip(1.0f)
, mTextureSize(128)
, mPersistent(false) {}

SLdrShadowProjectorMP1::~SLdrShadowProjectorMP1() {}

void SLdrShadowProjectorMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrShadowProjectorMP1::Load(SLdrShadowProjectorMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8abb600b:
      SLdrVector_MP1Typedef::Load(to.mOffset, in, context);
      break;
    case 0x3f3320aa:
      to.mScale = in.ReadReal32();
      break;
    case 0x301c1aef:
      to.mZOffsetAdjust = in.ReadReal32();
      break;
    case 0xfe27e31d:
      to.mOpacity = in.ReadReal32();
      break;
    case 0x648b5b7c:
      to.mOpacityRecip = in.ReadReal32();
      break;
    case 0x89c182d2:
      to.mTextureSize = in.ReadInt32();
      break;
    case 0x5b16b9d6:
      to.mPersistent = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrShadowProjectorMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8abb600b:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrShadowProjectorMP1::DeepCopyTo(const SLdrShadowProjectorMP1& from, SLdrShadowProjectorMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mOffset, to.mOffset);
  to.mScale = from.mScale;
  to.mZOffsetAdjust = from.mZOffsetAdjust;
  to.mOpacity = from.mOpacity;
  to.mOpacityRecip = from.mOpacityRecip;
  to.mTextureSize = from.mTextureSize;
  to.mPersistent = from.mPersistent;
}

SLdrShadowProjectorMP1 SLdrShadowProjectorMP1::MakeCopy(const SLdrShadowProjectorMP1& from) {
  SLdrShadowProjectorMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrShadowProjectorMP1);
