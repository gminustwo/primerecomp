// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_AutoMapper_MP1Typedef.hpp"

SLdrTwk_AutoMapper_MP1Typedef::SLdrTwk_AutoMapper_MP1Typedef()
: x2e0_(CVector3f(425.0f, 43.0f, 638.0f))
, x2ec_(CVector3f(0.0f, 0.0f, 0.0f))
, x2f8_(CVector3f(-266.0f, 43.0f, 697.0f))
, x304_(CVector3f(-788.0f, 44.0f, -361.0f))
, x310_(CVector3f(993.0f, 13.0f, 1e+03f))
, x31c_(CVector3f(86.0f, 28.0f, 191.0f))
, mCamDist(175.0f)
, mMinCamDist(5e+01f)
, mMaxCamDist(7e+02f)
, mMinCamRotateX(-89.9f)
, mMaxCamRotateX(0.0f)
, mCamAngle(75.0f)
, x340_(0.7f)
, x344_(22.5f)
, x348_(12.65625f)
, x34c_(192)
, mMiniCamDist(1.2e+02f)
, mMiniCamXAngle(-45.0f)
, mMiniCamAngle(45.0f)
, x35c_(0.6f)
, x360_(1.8f)
, x364_(1.9f)
, x368_(16)
, mMapSurfaceNormColorLinear(0.4f)
, mMapSurfaceNormColorConstant(0.4f)
, x374_(0.5f)
, mOpenMapScreenTime(0.5f)
, mCloseMapScreenTime(0.5f)
, mHintPanTime(0.5f)
, mZoomUnitsPerFrame(3.0f)
, mRotateDegPerFrame(3.0f)
, mBaseMapScreenCameraMoveSpeed(3.0f)
, mMiniAlphaSurfaceVisited(0.6f)
, mAlphaSurfaceVisited(0.3f)
, mMiniAlphaOutlineVisited(0.4f)
, mAlphaOutlineVisited(0.3f)
, mMiniAlphaSurfaceUnvisited(0.25f)
, mAlphaSurfaceUnvisited(0.25f)
, mMiniAlphaOutlineUnvisited(0.2f)
, mAlphaOutlineUnvisited(0.2f)
, mDoorCenterA(3.57f)
, mDoorCenterB(3.57f)
, mDoorCenterC(2.0f)
, x3bc_(24.0f)
, x3c0_(348.0f)
, mMiniMapViewportWidth(152.0f)
, mMiniMapViewportHeight(114.0f)
, mMiniMapCamDistScale(0.85f)
, mMapPlaneScaleX(1.85f)
, mMapPlaneScaleZ(1.36f)
, mUniverseCamDist(8e+02f)
, mMinUniverseCamDist(4e+02f)
, mMaxUniverseCamDist(2e+03f)
, mSwitchToFromUniverseTime(0.5f)
, mCamPanUnitsPerFrame(5.0f)
, mAutomapperScaleX(1.0f)
, mAutomapperScaleZ(0.635f)
, mCamVerticalOffset(-0.05f)
, x3f8_(9.0f)
, x3fc_(5.0f)
, x400_(2.0f)
, x404_(0.1f)
, x408_(0.5f)
, x40c_(0.1f)
, x410_(0.25f)
, x414_(2.0f)
, x418_(0.25f)
, x41c_(0.5f)
, x420_(5)
, x424_(75.0f)
, x428_(4e+01f)
, x42c_(2.0f)
, x430_(2.0f)
, x434_(2.0f)
, x438_(4.0f)
, x43c_(2.0f)
, x440_(2.0f)
, x444_(0.5f)
, x448_(0.5f)
, x44c_(true)
, x44d_(true)
, x44e_(true)
, x44f_(false) {}

SLdrTwk_AutoMapper_MP1Typedef::~SLdrTwk_AutoMapper_MP1Typedef() {}

void SLdrTwk_AutoMapper_MP1Typedef::Load(SLdrTwk_AutoMapper_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa08afe0a:
      SLdrColor_MP1Typedef::Load(to.mAutomapperWidgetColor, in, context);
      break;
    case 0x8e28026a:
      SLdrColor_MP1Typedef::Load(to.mAutomapperWidgetMiniColor, in, context);
      break;
    case 0x242e062e:
      SLdrColor_MP1Typedef::Load(to.mSurfColorVisited, in, context);
      break;
    case 0xad0ee227:
      SLdrColor_MP1Typedef::Load(to.mOutlineColorVisited, in, context);
      break;
    case 0x23fb99d4:
      SLdrColor_MP1Typedef::Load(to.mSurfColorUnvisited, in, context);
      break;
    case 0xcfe961a5:
      SLdrColor_MP1Typedef::Load(to.mOutlineColorUnvisited, in, context);
      break;
    case 0x73d48d0e:
      SLdrColor_MP1Typedef::Load(to.mSurfaceSelectColorVisited, in, context);
      break;
    case 0x29b6b22e:
      SLdrColor_MP1Typedef::Load(to.mOutlineSelectColorVisited, in, context);
      break;
    case 0x4cca4361:
      SLdrColor_MP1Typedef::Load(to.mSurfaceSelectColorUnvisited, in, context);
      break;
    case 0x78e64437:
      SLdrColor_MP1Typedef::Load(to.mOutlineSelectColorUnvisited, in, context);
      break;
    case 0x4964cccd:
      SLdrColor_MP1Typedef::Load(to.xa0_, in, context);
      break;
    case 0x0328edf9:
      SLdrColor_MP1Typedef::Load(to.mMiniMapSamusModColor, in, context);
      break;
    case 0xc153dc26:
      SLdrColor_MP1Typedef::Load(to.mAreaFlashPulseColor, in, context);
      break;
    case 0x8be90139:
      SLdrColor_MP1Typedef::Load(to.xd0_, in, context);
      break;
    case 0xe7ede0ad:
      SLdrColor_MP1Typedef::Load(to.xe0_, in, context);
      break;
    case 0x18895399:
      SLdrColor_MP1Typedef::Load(to.mDoorColors0, in, context);
      break;
    case 0xeeb27b4d:
      SLdrColor_MP1Typedef::Load(to.mDoorColors1, in, context);
      break;
    case 0x98753f53:
      SLdrColor_MP1Typedef::Load(to.mDoorColors2, in, context);
      break;
    case 0x53644ccb:
      SLdrColor_MP1Typedef::Load(to.mDoorColors3, in, context);
      break;
    case 0x1df6c7ab:
      SLdrColor_MP1Typedef::Load(to.mDoorColors4, in, context);
      break;
    case 0xc37c962e:
      SLdrColor_MP1Typedef::Load(to.mDoorBorderColor, in, context);
      break;
    case 0x888ac4bf:
      SLdrColor_MP1Typedef::Load(to.mOpenDoorColor, in, context);
      break;
    case 0xd33d868a:
      SLdrColor_MP1Typedef::Load(to.x160_, in, context);
      break;
    case 0xf7b18867:
      SLdrColor_MP1Typedef::Load(to.x170_, in, context);
      break;
    case 0xd961f3e3:
      SLdrColor_MP1Typedef::Load(to.x180_, in, context);
      break;
    case 0xfe59de7d:
      SLdrColor_MP1Typedef::Load(to.x190_, in, context);
      break;
    case 0x23a5eb83:
      SLdrColor_MP1Typedef::Load(to.x1a0_, in, context);
      break;
    case 0x5be9142f:
      SLdrColor_MP1Typedef::Load(to.x1b0_, in, context);
      break;
    case 0xbb4370d1:
      SLdrColor_MP1Typedef::Load(to.x1c0_, in, context);
      break;
    case 0xae4093ce:
      SLdrColor_MP1Typedef::Load(to.x1d0_, in, context);
      break;
    case 0xdeb9b9ce:
      SLdrColor_MP1Typedef::Load(to.x1e0_, in, context);
      break;
    case 0x2a40d74d:
      SLdrColor_MP1Typedef::Load(to.x1f0_, in, context);
      break;
    case 0xa7ce9d0b:
      SLdrColor_MP1Typedef::Load(to.x200_, in, context);
      break;
    case 0xc299879c:
      SLdrColor_MP1Typedef::Load(to.x210_, in, context);
      break;
    case 0x3d32c5f7:
      SLdrColor_MP1Typedef::Load(to.x220_, in, context);
      break;
    case 0x316c17b8:
      SLdrColor_MP1Typedef::Load(to.x230_, in, context);
      break;
    case 0xd8cd6908:
      SLdrColor_MP1Typedef::Load(to.x240_, in, context);
      break;
    case 0xe6f756ce:
      SLdrColor_MP1Typedef::Load(to.x250_, in, context);
      break;
    case 0xd543ddde:
      SLdrColor_MP1Typedef::Load(to.x260_, in, context);
      break;
    case 0x0cd8f4c0:
      SLdrColor_MP1Typedef::Load(to.x270_, in, context);
      break;
    case 0xb9e001c1:
      SLdrColor_MP1Typedef::Load(to.x280_, in, context);
      break;
    case 0xa5ea373c:
      SLdrColor_MP1Typedef::Load(to.x290_, in, context);
      break;
    case 0xea0b1fb6:
      SLdrColor_MP1Typedef::Load(to.x2a0_, in, context);
      break;
    case 0x8fb93bf5:
      SLdrColor_MP1Typedef::Load(to.x2b0_, in, context);
      break;
    case 0x485c3e86:
      SLdrColor_MP1Typedef::Load(to.x2c0_, in, context);
      break;
    case 0x96d705fd:
      SLdrColor_MP1Typedef::Load(to.x2d0_, in, context);
      break;
    case 0xf60bccf0:
      to.x2e0_ = CVector3f(in);
      break;
    case 0x289a14f1:
      to.x2ec_ = CVector3f(in);
      break;
    case 0xd854ef53:
      to.x2f8_ = CVector3f(in);
      break;
    case 0xefb1ec7c:
      to.x304_ = CVector3f(in);
      break;
    case 0x96a75018:
      to.x310_ = CVector3f(in);
      break;
    case 0x5d6fa31a:
      to.x31c_ = CVector3f(in);
      break;
    case 0x022e2216:
      to.mCamDist = in.ReadReal32();
      break;
    case 0x7bf051d4:
      to.mMinCamDist = in.ReadReal32();
      break;
    case 0xfab5168f:
      to.mMaxCamDist = in.ReadReal32();
      break;
    case 0xaf32c651:
      to.mMinCamRotateX = in.ReadReal32();
      break;
    case 0x69730130:
      to.mMaxCamRotateX = in.ReadReal32();
      break;
    case 0xac2a67ee:
      to.mCamAngle = in.ReadReal32();
      break;
    case 0xebeb09e3:
      to.x340_ = in.ReadReal32();
      break;
    case 0xf8411e9e:
      to.x344_ = in.ReadReal32();
      break;
    case 0x88b11648:
      to.x348_ = in.ReadReal32();
      break;
    case 0x998e67e2:
      to.x34c_ = in.ReadInt32();
      break;
    case 0xeb31e31c:
      to.mMiniCamDist = in.ReadReal32();
      break;
    case 0xca2bdad8:
      to.mMiniCamXAngle = in.ReadReal32();
      break;
    case 0xee526dbf:
      to.mMiniCamAngle = in.ReadReal32();
      break;
    case 0xe9fcec15:
      to.x35c_ = in.ReadReal32();
      break;
    case 0xf8bbea8b:
      to.x360_ = in.ReadReal32();
      break;
    case 0x2105c4ed:
      to.x364_ = in.ReadReal32();
      break;
    case 0x741061b0:
      to.x368_ = in.ReadInt32();
      break;
    case 0x9f5ce0a6:
      to.mMapSurfaceNormColorLinear = in.ReadReal32();
      break;
    case 0x4d150792:
      to.mMapSurfaceNormColorConstant = in.ReadReal32();
      break;
    case 0xf2036ab4:
      to.x374_ = in.ReadReal32();
      break;
    case 0x26ac17bd:
      to.mOpenMapScreenTime = in.ReadReal32();
      break;
    case 0x98f2a3ef:
      to.mCloseMapScreenTime = in.ReadReal32();
      break;
    case 0x14847a3c:
      to.mHintPanTime = in.ReadReal32();
      break;
    case 0x403db7fb:
      to.mZoomUnitsPerFrame = in.ReadReal32();
      break;
    case 0xe92f613a:
      to.mRotateDegPerFrame = in.ReadReal32();
      break;
    case 0x1732d766:
      to.mBaseMapScreenCameraMoveSpeed = in.ReadReal32();
      break;
    case 0x9b0176cd:
      to.mMiniAlphaSurfaceVisited = in.ReadReal32();
      break;
    case 0x43591a1f:
      to.mAlphaSurfaceVisited = in.ReadReal32();
      break;
    case 0x41c6bfe6:
      to.mMiniAlphaOutlineVisited = in.ReadReal32();
      break;
    case 0xf3ac93de:
      to.mAlphaOutlineVisited = in.ReadReal32();
      break;
    case 0x513682bb:
      to.mMiniAlphaSurfaceUnvisited = in.ReadReal32();
      break;
    case 0xf7fc417f:
      to.mAlphaSurfaceUnvisited = in.ReadReal32();
      break;
    case 0xa1b32e17:
      to.mMiniAlphaOutlineUnvisited = in.ReadReal32();
      break;
    case 0x5581cfde:
      to.mAlphaOutlineUnvisited = in.ReadReal32();
      break;
    case 0xc1d0b375:
      to.mDoorCenterA = in.ReadReal32();
      break;
    case 0xb01dfcf8:
      to.mDoorCenterB = in.ReadReal32();
      break;
    case 0x4a1044c7:
      to.mDoorCenterC = in.ReadReal32();
      break;
    case 0xf8ecc7cc:
      to.x3bc_ = in.ReadReal32();
      break;
    case 0x2abc8118:
      to.x3c0_ = in.ReadReal32();
      break;
    case 0xfd1bb994:
      to.mMiniMapViewportWidth = in.ReadReal32();
      break;
    case 0x56e302d4:
      to.mMiniMapViewportHeight = in.ReadReal32();
      break;
    case 0x508256ae:
      to.mMiniMapCamDistScale = in.ReadReal32();
      break;
    case 0x4abb7b88:
      to.mMapPlaneScaleX = in.ReadReal32();
      break;
    case 0x68b57a28:
      to.mMapPlaneScaleZ = in.ReadReal32();
      break;
    case 0x7cb24185:
      to.mUniverseCamDist = in.ReadReal32();
      break;
    case 0x80799218:
      to.mMinUniverseCamDist = in.ReadReal32();
      break;
    case 0xafaf409c:
      to.mMaxUniverseCamDist = in.ReadReal32();
      break;
    case 0x72cf2d76:
      to.mSwitchToFromUniverseTime = in.ReadReal32();
      break;
    case 0xa9d44acb:
      to.mCamPanUnitsPerFrame = in.ReadReal32();
      break;
    case 0x81506c65:
      to.mAutomapperScaleX = in.ReadReal32();
      break;
    case 0xb9dc33fd:
      to.mAutomapperScaleZ = in.ReadReal32();
      break;
    case 0x143cdc9d:
      to.mCamVerticalOffset = in.ReadReal32();
      break;
    case 0x691677c4:
      to.x3f8_ = in.ReadReal32();
      break;
    case 0x4303aebd:
      to.x3fc_ = in.ReadReal32();
      break;
    case 0x74e68791:
      to.x400_ = in.ReadReal32();
      break;
    case 0x809a72f8:
      to.x404_ = in.ReadReal32();
      break;
    case 0x448f0bbc:
      to.x408_ = in.ReadReal32();
      break;
    case 0xbb734d4c:
      to.x40c_ = in.ReadReal32();
      break;
    case 0x21897493:
      to.x410_ = in.ReadReal32();
      break;
    case 0x74f0588c:
      to.x414_ = in.ReadReal32();
      break;
    case 0xd4be1a7a:
      to.x418_ = in.ReadReal32();
      break;
    case 0xe5c4400d:
      to.x41c_ = in.ReadReal32();
      break;
    case 0x84efb238:
      to.x420_ = in.ReadInt32();
      break;
    case 0x7c1e3aac:
      to.x424_ = in.ReadReal32();
      break;
    case 0xd56e7b6c:
      to.x428_ = in.ReadReal32();
      break;
    case 0x00662b3c:
      to.x42c_ = in.ReadReal32();
      break;
    case 0xa7dd864b:
      to.x430_ = in.ReadReal32();
      break;
    case 0x783b0b76:
      to.x434_ = in.ReadReal32();
      break;
    case 0x72b391f9:
      to.x438_ = in.ReadReal32();
      break;
    case 0x327c22ef:
      to.x43c_ = in.ReadReal32();
      break;
    case 0x07f117b0:
      to.x440_ = in.ReadReal32();
      break;
    case 0xb45f2cd8:
      to.x444_ = in.ReadReal32();
      break;
    case 0x340ad43c:
      to.x448_ = in.ReadReal32();
      break;
    case 0x1a92bf46:
      to.x44c_ = in.ReadBool();
      break;
    case 0xc9af4f9a:
      to.x44d_ = in.ReadBool();
      break;
    case 0xdcaf3d45:
      to.x44e_ = in.ReadBool();
      break;
    case 0x5dcf5265:
      to.x44f_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_AutoMapper_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa08afe0a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8e28026a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x242e062e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xad0ee227:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x23fb99d4:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xcfe961a5:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x73d48d0e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x29b6b22e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4cca4361:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x78e64437:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4964cccd:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0328edf9:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc153dc26:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8be90139:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe7ede0ad:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x18895399:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xeeb27b4d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x98753f53:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x53644ccb:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1df6c7ab:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc37c962e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x888ac4bf:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd33d868a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf7b18867:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd961f3e3:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfe59de7d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x23a5eb83:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5be9142f:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xbb4370d1:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xae4093ce:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xdeb9b9ce:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2a40d74d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa7ce9d0b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc299879c:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3d32c5f7:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x316c17b8:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd8cd6908:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe6f756ce:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd543ddde:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0cd8f4c0:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb9e001c1:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa5ea373c:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xea0b1fb6:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8fb93bf5:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x485c3e86:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x96d705fd:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_AutoMapper_MP1Typedef::DeepCopyTo(const SLdrTwk_AutoMapper_MP1Typedef& from, SLdrTwk_AutoMapper_MP1Typedef& to) {
  SLdrColor_MP1Typedef::DeepCopyTo(from.mAutomapperWidgetColor, to.mAutomapperWidgetColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mAutomapperWidgetMiniColor, to.mAutomapperWidgetMiniColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mSurfColorVisited, to.mSurfColorVisited);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mOutlineColorVisited, to.mOutlineColorVisited);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mSurfColorUnvisited, to.mSurfColorUnvisited);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mOutlineColorUnvisited, to.mOutlineColorUnvisited);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mSurfaceSelectColorVisited, to.mSurfaceSelectColorVisited);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mOutlineSelectColorVisited, to.mOutlineSelectColorVisited);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mSurfaceSelectColorUnvisited, to.mSurfaceSelectColorUnvisited);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mOutlineSelectColorUnvisited, to.mOutlineSelectColorUnvisited);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xa0_, to.xa0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMiniMapSamusModColor, to.mMiniMapSamusModColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mAreaFlashPulseColor, to.mAreaFlashPulseColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xd0_, to.xd0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xe0_, to.xe0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mDoorColors0, to.mDoorColors0);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mDoorColors1, to.mDoorColors1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mDoorColors2, to.mDoorColors2);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mDoorColors3, to.mDoorColors3);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mDoorColors4, to.mDoorColors4);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mDoorBorderColor, to.mDoorBorderColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mOpenDoorColor, to.mOpenDoorColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x160_, to.x160_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x170_, to.x170_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x180_, to.x180_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x190_, to.x190_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1a0_, to.x1a0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1b0_, to.x1b0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1c0_, to.x1c0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1d0_, to.x1d0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1e0_, to.x1e0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1f0_, to.x1f0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x200_, to.x200_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x210_, to.x210_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x220_, to.x220_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x230_, to.x230_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x240_, to.x240_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x250_, to.x250_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x260_, to.x260_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x270_, to.x270_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x280_, to.x280_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x290_, to.x290_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x2a0_, to.x2a0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x2b0_, to.x2b0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x2c0_, to.x2c0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x2d0_, to.x2d0_);
  to.x2e0_ = from.x2e0_;
  to.x2ec_ = from.x2ec_;
  to.x2f8_ = from.x2f8_;
  to.x304_ = from.x304_;
  to.x310_ = from.x310_;
  to.x31c_ = from.x31c_;
  to.mCamDist = from.mCamDist;
  to.mMinCamDist = from.mMinCamDist;
  to.mMaxCamDist = from.mMaxCamDist;
  to.mMinCamRotateX = from.mMinCamRotateX;
  to.mMaxCamRotateX = from.mMaxCamRotateX;
  to.mCamAngle = from.mCamAngle;
  to.x340_ = from.x340_;
  to.x344_ = from.x344_;
  to.x348_ = from.x348_;
  to.x34c_ = from.x34c_;
  to.mMiniCamDist = from.mMiniCamDist;
  to.mMiniCamXAngle = from.mMiniCamXAngle;
  to.mMiniCamAngle = from.mMiniCamAngle;
  to.x35c_ = from.x35c_;
  to.x360_ = from.x360_;
  to.x364_ = from.x364_;
  to.x368_ = from.x368_;
  to.mMapSurfaceNormColorLinear = from.mMapSurfaceNormColorLinear;
  to.mMapSurfaceNormColorConstant = from.mMapSurfaceNormColorConstant;
  to.x374_ = from.x374_;
  to.mOpenMapScreenTime = from.mOpenMapScreenTime;
  to.mCloseMapScreenTime = from.mCloseMapScreenTime;
  to.mHintPanTime = from.mHintPanTime;
  to.mZoomUnitsPerFrame = from.mZoomUnitsPerFrame;
  to.mRotateDegPerFrame = from.mRotateDegPerFrame;
  to.mBaseMapScreenCameraMoveSpeed = from.mBaseMapScreenCameraMoveSpeed;
  to.mMiniAlphaSurfaceVisited = from.mMiniAlphaSurfaceVisited;
  to.mAlphaSurfaceVisited = from.mAlphaSurfaceVisited;
  to.mMiniAlphaOutlineVisited = from.mMiniAlphaOutlineVisited;
  to.mAlphaOutlineVisited = from.mAlphaOutlineVisited;
  to.mMiniAlphaSurfaceUnvisited = from.mMiniAlphaSurfaceUnvisited;
  to.mAlphaSurfaceUnvisited = from.mAlphaSurfaceUnvisited;
  to.mMiniAlphaOutlineUnvisited = from.mMiniAlphaOutlineUnvisited;
  to.mAlphaOutlineUnvisited = from.mAlphaOutlineUnvisited;
  to.mDoorCenterA = from.mDoorCenterA;
  to.mDoorCenterB = from.mDoorCenterB;
  to.mDoorCenterC = from.mDoorCenterC;
  to.x3bc_ = from.x3bc_;
  to.x3c0_ = from.x3c0_;
  to.mMiniMapViewportWidth = from.mMiniMapViewportWidth;
  to.mMiniMapViewportHeight = from.mMiniMapViewportHeight;
  to.mMiniMapCamDistScale = from.mMiniMapCamDistScale;
  to.mMapPlaneScaleX = from.mMapPlaneScaleX;
  to.mMapPlaneScaleZ = from.mMapPlaneScaleZ;
  to.mUniverseCamDist = from.mUniverseCamDist;
  to.mMinUniverseCamDist = from.mMinUniverseCamDist;
  to.mMaxUniverseCamDist = from.mMaxUniverseCamDist;
  to.mSwitchToFromUniverseTime = from.mSwitchToFromUniverseTime;
  to.mCamPanUnitsPerFrame = from.mCamPanUnitsPerFrame;
  to.mAutomapperScaleX = from.mAutomapperScaleX;
  to.mAutomapperScaleZ = from.mAutomapperScaleZ;
  to.mCamVerticalOffset = from.mCamVerticalOffset;
  to.x3f8_ = from.x3f8_;
  to.x3fc_ = from.x3fc_;
  to.x400_ = from.x400_;
  to.x404_ = from.x404_;
  to.x408_ = from.x408_;
  to.x40c_ = from.x40c_;
  to.x410_ = from.x410_;
  to.x414_ = from.x414_;
  to.x418_ = from.x418_;
  to.x41c_ = from.x41c_;
  to.x420_ = from.x420_;
  to.x424_ = from.x424_;
  to.x428_ = from.x428_;
  to.x42c_ = from.x42c_;
  to.x430_ = from.x430_;
  to.x434_ = from.x434_;
  to.x438_ = from.x438_;
  to.x43c_ = from.x43c_;
  to.x440_ = from.x440_;
  to.x444_ = from.x444_;
  to.x448_ = from.x448_;
  to.x44c_ = from.x44c_;
  to.x44d_ = from.x44d_;
  to.x44e_ = from.x44e_;
  to.x44f_ = from.x44f_;
}

SLdrTwk_AutoMapper_MP1Typedef SLdrTwk_AutoMapper_MP1Typedef::MakeCopy(const SLdrTwk_AutoMapper_MP1Typedef& from) {
  SLdrTwk_AutoMapper_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
