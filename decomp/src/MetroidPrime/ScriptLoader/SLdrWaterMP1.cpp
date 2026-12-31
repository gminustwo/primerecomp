// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterMP1.hpp"

SLdrWaterMP1::SLdrWaterMP1()
: mSplashParticle1(CObjectId::Invalid())
, mSplashParticle2(CObjectId::Invalid())
, mSplashParticle3(CObjectId::Invalid())
, mVisorRunoffParticle(CObjectId::Invalid())
, mUnmorphVisorRunoffParticle(CObjectId::Invalid())
, mVisorRunoffSfx(CObjectId::Invalid())
, mUnmorphVisorRunoffSfx(CObjectId::Invalid())
, mSplashSfx1(CObjectId::Invalid())
, mSplashSfx2(CObjectId::Invalid())
, mSplashSfx3(CObjectId::Invalid())
, mBumpScale(1.0f)
, mMorphInTime(5.0f)
, mMorphOutTime(5.0f)
, mFluidType(0)
, mAlpha(0.6f)
, x170_(2.4f)
, x174_(0.5f)
, mFogBias(0.0f)
, mFogMagnitude(0.0f)
, mFogSpeed(1.0f)
, mAlphaInTime(0.0f)
, mAlphaOutTime(0.0f)
, x18c_(1.0f)
, mThermalCold(false)
, mDisplaySurface(true)
, x192_(true)
, x193_(false)
, x194_(false) {}

SLdrWaterMP1::~SLdrWaterMP1() {}

void SLdrWaterMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWaterMP1::Load(SLdrWaterMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xce78300b:
      SLdrTrigger_MP1Typedef::Load(to.mTrigger, in, context);
      break;
    case 0xba9f0515:
      SLdrColor_MP1Typedef::Load(to.mSplashColor, in, context);
      break;
    case 0xcc1af173:
      SLdrColor_MP1Typedef::Load(to.mInsideFogColor, in, context);
      break;
    case 0xe4c5ecf1:
      to.mSplashParticle1 = CObjectId(in);
      break;
    case 0x6c79eb4d:
      to.mSplashParticle2 = CObjectId(in);
      break;
    case 0xb829b092:
      to.mSplashParticle3 = CObjectId(in);
      break;
    case 0x0e9a68df:
      to.mVisorRunoffParticle = CObjectId(in);
      break;
    case 0x89d688f5:
      to.mUnmorphVisorRunoffParticle = CObjectId(in);
      break;
    case 0x1f768eaf:
      to.mVisorRunoffSfx = CObjectId(in);
      break;
    case 0xae7484e4:
      to.mUnmorphVisorRunoffSfx = CObjectId(in);
      break;
    case 0x39183f88:
      to.mSplashSfx1 = CObjectId(in);
      break;
    case 0x9870f531:
      to.mSplashSfx2 = CObjectId(in);
      break;
    case 0xe0fb5548:
      to.mSplashSfx3 = CObjectId(in);
      break;
    case 0xc1f9985a:
      SLdrVector_MP1Typedef::Load(to.mVector, in, context);
      break;
    case 0x058fb380:
      SLdrColor_MP1Typedef::Load(to.mFogColor, in, context);
      break;
    case 0xd2b921e7:
      SLdrWaterFlowOverrideParams::Load(to.x11c_, in, context);
      break;
    case 0x2aa7bf76:
      SLdrWaterFlowOverrideParams::Load(to.x13c_, in, context);
      break;
    case 0x29660ae0:
      to.mBumpScale = in.ReadReal32();
      break;
    case 0x292eaddd:
      to.mMorphInTime = in.ReadReal32();
      break;
    case 0x2f67e390:
      to.mMorphOutTime = in.ReadReal32();
      break;
    case 0xbaf1aad9:
      to.mFluidType = in.ReadInt32();
      break;
    case 0xd950c01d:
      to.mAlpha = in.ReadReal32();
      break;
    case 0x47088685:
      to.x170_ = in.ReadReal32();
      break;
    case 0xc8f5097c:
      to.x174_ = in.ReadReal32();
      break;
    case 0x725abd8f:
      to.mFogBias = in.ReadReal32();
      break;
    case 0x7e08e90a:
      to.mFogMagnitude = in.ReadReal32();
      break;
    case 0x32f5bd74:
      to.mFogSpeed = in.ReadReal32();
      break;
    case 0xd151e849:
      to.mAlphaInTime = in.ReadReal32();
      break;
    case 0x1904af62:
      to.mAlphaOutTime = in.ReadReal32();
      break;
    case 0x13264102:
      to.x18c_ = in.ReadReal32();
      break;
    case 0x3c916f22:
      to.mThermalCold = in.ReadBool();
      break;
    case 0xcd59eb1c:
      to.mDisplaySurface = in.ReadBool();
      break;
    case 0x08abf5ec:
      to.x192_ = in.ReadBool();
      break;
    case 0x5c1cf863:
      to.x193_ = in.ReadBool();
      break;
    case 0x17fc162a:
      to.x194_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xce78300b:
      size += SLdrTrigger_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xba9f0515:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xcc1af173:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc1f9985a:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x058fb380:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd2b921e7:
      size += SLdrWaterFlowOverrideParams::CalculateAllocatedMemorySize(in);
      break;
    case 0x2aa7bf76:
      size += SLdrWaterFlowOverrideParams::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWaterMP1::DeepCopyTo(const SLdrWaterMP1& from, SLdrWaterMP1& to) {
  SLdrTrigger_MP1Typedef::DeepCopyTo(from.mTrigger, to.mTrigger);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mSplashColor, to.mSplashColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mInsideFogColor, to.mInsideFogColor);
  to.mSplashParticle1 = from.mSplashParticle1;
  to.mSplashParticle2 = from.mSplashParticle2;
  to.mSplashParticle3 = from.mSplashParticle3;
  to.mVisorRunoffParticle = from.mVisorRunoffParticle;
  to.mUnmorphVisorRunoffParticle = from.mUnmorphVisorRunoffParticle;
  to.mVisorRunoffSfx = from.mVisorRunoffSfx;
  to.mUnmorphVisorRunoffSfx = from.mUnmorphVisorRunoffSfx;
  to.mSplashSfx1 = from.mSplashSfx1;
  to.mSplashSfx2 = from.mSplashSfx2;
  to.mSplashSfx3 = from.mSplashSfx3;
  SLdrVector_MP1Typedef::DeepCopyTo(from.mVector, to.mVector);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mFogColor, to.mFogColor);
  SLdrWaterFlowOverrideParams::DeepCopyTo(from.x11c_, to.x11c_);
  SLdrWaterFlowOverrideParams::DeepCopyTo(from.x13c_, to.x13c_);
  to.mBumpScale = from.mBumpScale;
  to.mMorphInTime = from.mMorphInTime;
  to.mMorphOutTime = from.mMorphOutTime;
  to.mFluidType = from.mFluidType;
  to.mAlpha = from.mAlpha;
  to.x170_ = from.x170_;
  to.x174_ = from.x174_;
  to.mFogBias = from.mFogBias;
  to.mFogMagnitude = from.mFogMagnitude;
  to.mFogSpeed = from.mFogSpeed;
  to.mAlphaInTime = from.mAlphaInTime;
  to.mAlphaOutTime = from.mAlphaOutTime;
  to.x18c_ = from.x18c_;
  to.mThermalCold = from.mThermalCold;
  to.mDisplaySurface = from.mDisplaySurface;
  to.x192_ = from.x192_;
  to.x193_ = from.x193_;
  to.x194_ = from.x194_;
}

SLdrWaterMP1 SLdrWaterMP1::MakeCopy(const SLdrWaterMP1& from) {
  SLdrWaterMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWaterMP1);
