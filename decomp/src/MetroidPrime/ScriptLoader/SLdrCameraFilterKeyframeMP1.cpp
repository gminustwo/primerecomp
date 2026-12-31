// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraFilterKeyframeMP1.hpp"

SLdrCameraFilterKeyframeMP1::SLdrCameraFilterKeyframeMP1()
: x18_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, mTexture(CObjectId::Invalid())
, mType(0)
, mShape(0)
, mFilterIdx(0)
, x44_(0)
, mTimeIn(0.0f)
, mTimeOut(0.0f)
, x50_(false) {}

SLdrCameraFilterKeyframeMP1::~SLdrCameraFilterKeyframeMP1() {}

void SLdrCameraFilterKeyframeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraFilterKeyframeMP1::Load(SLdrCameraFilterKeyframeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9e7ce3e8:
      SLdrColor_MP1Typedef::Load(to.mColor, in, context);
      break;
    case 0xbe4390b3:
      to.x18_ = CColor4f(in);
      break;
    case 0x279ee5ae:
      to.mTexture = CObjectId(in);
      break;
    case 0x113b86d5:
      to.mType = in.ReadInt32();
      break;
    case 0xf14d9153:
      to.mShape = in.ReadInt32();
      break;
    case 0x2fd444c9:
      to.mFilterIdx = in.ReadInt32();
      break;
    case 0xdc482a36:
      to.x44_ = in.ReadUint32();
      break;
    case 0x9991105c:
      to.mTimeIn = in.ReadReal32();
      break;
    case 0x84eb4864:
      to.mTimeOut = in.ReadReal32();
      break;
    case 0xdec83dbc:
      to.x50_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraFilterKeyframeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9e7ce3e8:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraFilterKeyframeMP1::DeepCopyTo(const SLdrCameraFilterKeyframeMP1& from, SLdrCameraFilterKeyframeMP1& to) {
  SLdrColor_MP1Typedef::DeepCopyTo(from.mColor, to.mColor);
  to.x18_ = from.x18_;
  to.mTexture = from.mTexture;
  to.mType = from.mType;
  to.mShape = from.mShape;
  to.mFilterIdx = from.mFilterIdx;
  to.x44_ = from.x44_;
  to.mTimeIn = from.mTimeIn;
  to.mTimeOut = from.mTimeOut;
  to.x50_ = from.x50_;
}

SLdrCameraFilterKeyframeMP1 SLdrCameraFilterKeyframeMP1::MakeCopy(const SLdrCameraFilterKeyframeMP1& from) {
  SLdrCameraFilterKeyframeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraFilterKeyframeMP1);
