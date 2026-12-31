#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "rstl/reserved_vector.hpp"

struct SLdrTwk_AutoMapper_MP1Typedef;

class CTweakAutoMapperMP1 : public ITweakObjectMP1, public TOneStatic< CTweakAutoMapperMP1 > {
public:
  CTweakAutoMapperMP1(const SLdrTwk_AutoMapper_MP1Typedef& from);

  bool x8_0_ : 1;
  bool x8_1_ : 1;
  bool x8_2_ : 1;
  float mCamDist;
  float mMinCamDist;
  float mMaxCamDist;
  float mMinCamRotateX;
  float mMaxCamRotateX;
  float mCamAngle;
  float x24_;
  float x28_;
  float x2c_;
  int x30_;
  CColor4f mAutomapperWidgetColor;
  float mMiniCamDist;
  float mMiniCamXAngle;
  float mMiniCamAngle;
  float x50_;
  float x54_;
  float x58_;
  int x5c_;
  CColor4f mAutomapperWidgetMiniColor;
  CColor4f mSurfColorVisited;
  CColor4f mOutlineColorVisited;
  CColor4f mSurfColorUnvisited;
  CColor4f mOutlineColorUnvisited;
  CColor4f mSurfaceSelectColorVisited;
  CColor4f mOutlineSelectColorVisited;
  float mMapSurfaceNormColorLinear;
  float mMapSurfaceNormColorConstant;
  float xd8_;
  float xdc_;
  float mOpenMapScreenTime;
  float mCloseMapScreenTime;
  float mHintPanTime;
  float mZoomUnitsPerFrame;
  float mRotateDegPerFrame;
  float mBaseMapScreenCameraMoveSpeed;
  CColor4f mSurfaceSelectColorUnvisited;
  CColor4f mOutlineSelectColorUnvisited;
  float mMiniAlphaSurfaceVisited;
  float mAlphaSurfaceVisited;
  float mMiniAlphaOutlineVisited;
  float mAlphaOutlineVisited;
  float mMiniAlphaSurfaceUnvisited;
  float mAlphaSurfaceUnvisited;
  float mMiniAlphaOutlineUnvisited;
  float mAlphaOutlineUnvisited;
  float mDoorCenterA;
  float mDoorCenterB;
  float mDoorCenterC;
  float x144_;
  float x148_;
  float mMiniMapViewportWidth;
  float mMiniMapViewportHeight;
  float mMiniMapCamDistScale;
  float mMapPlaneScaleX;
  float mMapPlaneScaleZ;
  bool x160_;
  float mUniverseCamDist;
  float mMinUniverseCamDist;
  float mMaxUniverseCamDist;
  float mSwitchToFromUniverseTime;
  float mCamPanUnitsPerFrame;
  float mAutomapperScaleX;
  float mAutomapperScaleZ;
  float mCamVerticalOffset;
  CColor4f x184_;
  float x194_;
  float x198_;
  float x19c_;
  float x1a0_;
  float x1a4_;
  float x1a8_;
  float x1ac_;
  float x1b0_;
  float x1b4_;
  float x1b8_;
  CColor4f mMiniMapSamusModColor;
  CColor4f mAreaFlashPulseColor;
  CColor4f x1dc_;
  CColor4f x1ec_;
  CVector3f x1fc_;
  CVector3f x208_;
  CVector3f x214_;
  CVector3f x220_;
  CVector3f x22c_;
  CVector3f x238_;
  rstl::reserved_vector< CColor4f, 5 > mDoorColors;
  CColor4f mDoorBorderColor;
  CColor4f mOpenDoorColor;
  CColor4f x2b8_;
  CColor4f x2c8_;
  CColor4f x2d8_;
  CColor4f x2e8_;
  CColor4f x2f8_;
  CColor4f x308_;
  CColor4f x318_;
  CColor4f x328_;
  CColor4f x338_;
  CColor4f x348_;
  CColor4f x358_;
  CColor4f x368_;
  CColor4f x378_;
  CColor4f x388_;
  CColor4f x398_;
  CColor4f x3a8_;
  CColor4f x3b8_;
  CColor4f x3c8_;
  CColor4f x3d8_;
  CColor4f x3e8_;
  CColor4f x3f8_;
  CColor4f x408_;
  CColor4f x418_;
  CColor4f x428_;
  float x438_;
  float x43c_;
  float x440_;
  float x444_;
  float x448_;
  float x44c_;
  float x450_;
  float x454_;
};

CHECK_OFFSETOF(CTweakAutoMapperMP1, mOutlineColorVisited, 0x80);
CHECK_OFFSETOF(CTweakAutoMapperMP1, mAlphaOutlineVisited, 0x124);
CHECK_OFFSETOF(CTweakAutoMapperMP1, mCamPanUnitsPerFrame, 0x174);
CHECK_OFFSETOF(CTweakAutoMapperMP1, x208_, 0x208);
CHECK_OFFSETOF(CTweakAutoMapperMP1, x378_, 0x378);
CHECK_OFFSETOF(CTweakAutoMapperMP1, x454_, 0x454);
CHECK_SIZEOF(CTweakAutoMapperMP1, 0x458);

extern CTweakAutoMapperMP1* gpTweakAutoMapper;
