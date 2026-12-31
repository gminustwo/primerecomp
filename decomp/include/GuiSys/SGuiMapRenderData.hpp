#pragma once

#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class ISceneNodeHandle;

// Something to look at on the map.
struct SGuiMapHintData {
  SGuiMapHintData(int area, const CVector3f& position, float alpha);

  int mArea;
  CVector3f mPosition;
  float mAlpha;
};
CHECK_SIZEOF(SGuiMapHintData, 0x14);

// What the renderer gets to know about the map. Fields without a name are only known by their default values.
struct SGuiMapRenderData {
  typedef rstl::reserved_vector< CColor4f, 4 > TColors;
  typedef rstl::bit_vector< rstl::vector< uint > > TBits;
  typedef rstl::vector< rstl::rc_ptr< ISceneNodeHandle > > TNodes;
  enum EChange { kC_Universe = 1, kC_World = 2 }; // the names are guesses

  SGuiMapRenderData();
  ~SGuiMapRenderData();

  // All but what changed. The other one is left without its hints, rooms and worlds.
  inline void TakeFrom(SGuiMapRenderData& other) {
    mState = other.mState;
    mTransitionLerp = other.mTransitionLerp;
    mInterpolating = other.mInterpolating;
    mVisible = other.mVisible;
    x10_ = other.x10_;
    mWorldOffset = other.mWorldOffset;
    x24_ = other.x24_;
    x34_ = other.x34_;
    x44_ = other.x44_;
    mCameraOrientation = other.mCameraOrientation;
    mAreaPoint = other.mAreaPoint;
    mCameraAngle = other.mCameraAngle;
    mCameraDistance = other.mCameraDistance;
    mDrawDepth2 = other.mDrawDepth2;
    mScreenSize = other.mScreenSize;
    mViewport = other.mViewport;
    mRefreshTime = other.mRefreshTime;
    x8c_ = other.x8c_;
    mLostHealth = other.mLostHealth;
    mLowHealth = other.mLowHealth;
    x98_ = other.x98_;
    x9c_ = other.x9c_;
    xa0_ = other.xa0_;
    xa4_ = other.xa4_;
    xa8_ = other.xa8_;
    xac_ = other.xac_;
    mDrawDepth1 = other.mDrawDepth1;
    mPulse = other.mPulse;
    mBeaconPulse = other.mBeaconPulse;
    mAlphaSurfaceVisited = other.mAlphaSurfaceVisited;
    mAlphaOutlineVisited = other.mAlphaOutlineVisited;
    mAlphaSurfaceUnvisited = other.mAlphaSurfaceUnvisited;
    mAlphaOutlineUnvisited = other.mAlphaOutlineUnvisited;
    xcc_ = other.xcc_;
    xd0_ = other.xd0_;
    xd4_ = other.xd4_;
    xd8_ = other.xd8_;
    xe8_ = other.xe8_;
    xf8_ = other.xf8_;
    x108_ = other.x108_;
    x118_ = other.x118_;
    x128_ = other.x128_;
    x16c_ = other.x16c_;
    x1b0_ = other.x1b0_;
    x1f4_ = other.x1f4_;
    mAreasVisible = other.mAreasVisible;
    mAreasVisited = other.mAreasVisited;
    mWorldsVisited = other.mWorldsVisited;
    mDoorsVisible = other.mDoorsVisible;
    mDoorsVisited = other.mDoorsVisited;
    mDoorsMissile = other.mDoorsMissile;
    mHints = rstl::move(other.mHints);
    x2d8_ = other.x2d8_;
    x2e8_ = other.x2e8_;
    mPlayerAreaIndex = other.mPlayerAreaIndex;
    mSelectedAreaIndex = other.mSelectedAreaIndex;
    for (int i = 0; i < 4; ++i) {
      x300_[i] = other.x300_[i];
    }
    mResourceData = rstl::move(other.mResourceData);
    mObjectData = rstl::move(other.mObjectData);
    mWorlds = rstl::move(other.mWorlds);
  }

  uchar mChanged; // EChange
  int mState;     // NGuiMapFormat::EState
  float mTransitionLerp;
  bool mInterpolating;
  bool mVisible;
  CVector2f x10_;
  CVector3f mWorldOffset;
  CVector4f x24_;
  CVector4f x34_;
  int x44_;
  CQuaternion mCameraOrientation;
  CVector3f mAreaPoint;
  float mCameraAngle;
  float mCameraDistance;
  float mDrawDepth2;
  CVector2i mScreenSize;
  CAABox2i mViewport;
  float mRefreshTime; // 0 to 1
  float x8c_;
  float mLostHealth; // both 0 to 1
  float mLowHealth;
  float x98_;
  float x9c_;
  float xa0_;
  float xa4_;
  float xa8_;
  float xac_;
  float mDrawDepth1;
  float mPulse;
  float mBeaconPulse;
  float mAlphaSurfaceVisited;
  float mAlphaOutlineVisited;
  float mAlphaSurfaceUnvisited;
  float mAlphaOutlineUnvisited;
  float xcc_;
  float xd0_;
  float xd4_;
  CColor4f xd8_;
  CColor4f xe8_;
  CColor4f xf8_;
  CColor4f x108_;
  CColor4f x118_;
  TColors x128_;
  TColors x16c_;
  TColors x1b0_;
  TColors x1f4_;
  TBits mAreasVisible;
  TBits mAreasVisited;
  TBits mWorldsVisited;
  TBits mDoorsVisible;
  TBits mDoorsVisited;
  TBits mDoorsMissile;
  rstl::vector< SGuiMapHintData > mHints;
  TNodes x2d8_; // the model of the player
  TNodes x2e8_; // the models of the compass
  int mPlayerAreaIndex;
  int mSelectedAreaIndex; // guess
  int x300_[4];
  rstl::single_ptr< NGuiMapFormat::CGuiMapResourceData > mResourceData;
  rstl::single_ptr< NGuiMapFormat::CMappableObjectData > mObjectData;
  rstl::vector< rstl::single_ptr< NGuiMapFormat::CUniverseWorldResourceData > > mWorlds;
};
CHECK_OFFSETOF(SGuiMapRenderData, mViewport, 0x78);
CHECK_OFFSETOF(SGuiMapRenderData, x128_, 0x128);
CHECK_OFFSETOF(SGuiMapRenderData, mWorldsVisited, 0x268);
CHECK_OFFSETOF(SGuiMapRenderData, mPlayerAreaIndex, 0x2f8);
CHECK_SIZEOF(SGuiMapRenderData, 0x330);
