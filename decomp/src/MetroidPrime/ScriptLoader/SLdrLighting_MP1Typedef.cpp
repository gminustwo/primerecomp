// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLighting_MP1Typedef.hpp"

SLdrLighting_MP1Typedef::SLdrLighting_MP1Typedef()
: x1c_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, mShadowScale(1.0f)
, mShadowTessellation(0)
, mShadowAlpha(1.0f)
, mMaxShadowHeight(2e+01f)
, x3c_(1)
, x40_(1)
, mMaxDynamicLights(4)
, mMaxAreaLights(4)
, mLayerIdx(0)
, x50_(1.0f)
, x54_(true)
, mCastShadow(true)
, mMakeLights(true)
, mAmbientChannelOverflow(false)
, x58_(false)
, x59_(false)
, x5a_(false) {}

SLdrLighting_MP1Typedef::~SLdrLighting_MP1Typedef() {}

void SLdrLighting_MP1Typedef::Load(SLdrLighting_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x37acce32:
      SLdrColor_MP1Typedef::Load(to.mColor, in, context);
      break;
    case 0x046b4570:
      SLdrVector_MP1Typedef::Load(to.mVector, in, context);
      break;
    case 0xe2bcdf48:
      to.x1c_ = CColor4f(in);
      break;
    case 0x95805d91:
      to.mShadowScale = in.ReadReal32();
      break;
    case 0x06fb0a62:
      to.mShadowTessellation = in.ReadInt32();
      break;
    case 0x9c880181:
      to.mShadowAlpha = in.ReadReal32();
      break;
    case 0xaa2bdec8:
      to.mMaxShadowHeight = in.ReadReal32();
      break;
    case 0x5e5fbfb2:
      to.x3c_ = in.ReadInt32();
      break;
    case 0x5a71a7e5:
      to.x40_ = in.ReadInt32();
      break;
    case 0x484e3966:
      to.mMaxDynamicLights = in.ReadInt32();
      break;
    case 0xcf2bcb3d:
      to.mMaxAreaLights = in.ReadInt32();
      break;
    case 0xd1963651:
      to.mLayerIdx = in.ReadInt32();
      break;
    case 0x8cbf4cfc:
      to.x50_ = in.ReadReal32();
      break;
    case 0x86c6007a:
      to.x54_ = in.ReadBool();
      break;
    case 0x2eb26420:
      to.mCastShadow = in.ReadBool();
      break;
    case 0x80337866:
      to.mMakeLights = in.ReadBool();
      break;
    case 0x5e4efa3e:
      to.mAmbientChannelOverflow = in.ReadBool();
      break;
    case 0xdfcbe01c:
      to.x58_ = in.ReadBool();
      break;
    case 0xa85b573c:
      to.x59_ = in.ReadBool();
      break;
    case 0x02ca544b:
      to.x5a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLighting_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x37acce32:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x046b4570:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLighting_MP1Typedef::DeepCopyTo(const SLdrLighting_MP1Typedef& from, SLdrLighting_MP1Typedef& to) {
  SLdrColor_MP1Typedef::DeepCopyTo(from.mColor, to.mColor);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mVector, to.mVector);
  to.x1c_ = from.x1c_;
  to.mShadowScale = from.mShadowScale;
  to.mShadowTessellation = from.mShadowTessellation;
  to.mShadowAlpha = from.mShadowAlpha;
  to.mMaxShadowHeight = from.mMaxShadowHeight;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.mMaxDynamicLights = from.mMaxDynamicLights;
  to.mMaxAreaLights = from.mMaxAreaLights;
  to.mLayerIdx = from.mLayerIdx;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.mCastShadow = from.mCastShadow;
  to.mMakeLights = from.mMakeLights;
  to.mAmbientChannelOverflow = from.mAmbientChannelOverflow;
  to.x58_ = from.x58_;
  to.x59_ = from.x59_;
  to.x5a_ = from.x5a_;
}

SLdrLighting_MP1Typedef SLdrLighting_MP1Typedef::MakeCopy(const SLdrLighting_MP1Typedef& from) {
  SLdrLighting_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
