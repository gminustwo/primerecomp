// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathCameraMP1.hpp"

SLdrPathCameraMP1::SLdrPathCameraMP1()
: mLengthExtent(3.0f)
, mFilterMag(1e+01f)
, mFilterProportion(3.0f)
, mInitPos(0)
, mMinEaseDist(0.0f)
, mMaxEaseDist(0.0f)
, x28_(6.5f)
, x2c_(6.5f)
, x30_(false) {}

SLdrPathCameraMP1::~SLdrPathCameraMP1() {}

void SLdrPathCameraMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPathCameraMP1::Load(SLdrPathCameraMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8adaf22f:
      SLdrFlags5_MP1Typedef::Load(to.mFlags, in, context);
      break;
    case 0xf032c268:
      to.mLengthExtent = in.ReadReal32();
      break;
    case 0x5347fbd1:
      to.mFilterMag = in.ReadReal32();
      break;
    case 0x0495d07e:
      to.mFilterProportion = in.ReadReal32();
      break;
    case 0xa20929f2:
      to.mInitPos = in.ReadInt32();
      break;
    case 0x1b55b5de:
      to.mMinEaseDist = in.ReadReal32();
      break;
    case 0x03f13863:
      to.mMaxEaseDist = in.ReadReal32();
      break;
    case 0x54f8160d:
      to.x28_ = in.ReadReal32();
      break;
    case 0x1e0e9e7f:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x9ecdeef4:
      to.x30_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathCameraMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8adaf22f:
      size += SLdrFlags5_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPathCameraMP1::DeepCopyTo(const SLdrPathCameraMP1& from, SLdrPathCameraMP1& to) {
  SLdrFlags5_MP1Typedef::DeepCopyTo(from.mFlags, to.mFlags);
  to.mLengthExtent = from.mLengthExtent;
  to.mFilterMag = from.mFilterMag;
  to.mFilterProportion = from.mFilterProportion;
  to.mInitPos = from.mInitPos;
  to.mMinEaseDist = from.mMinEaseDist;
  to.mMaxEaseDist = from.mMaxEaseDist;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
}

SLdrPathCameraMP1 SLdrPathCameraMP1::MakeCopy(const SLdrPathCameraMP1& from) {
  SLdrPathCameraMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPathCameraMP1);
