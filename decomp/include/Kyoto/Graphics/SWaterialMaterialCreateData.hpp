#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// What the surface of water is drawn with. The names of the fields are guesses, most of them from what the script loader
// and the shader's data call them.

struct SWaterSceneNodeWaveParams {
  SWaterSceneNodeWaveParams();
  SWaterSceneNodeWaveParams(const CVector2f& direction, float x8, float height, float length, float speed);

  CVector2f mDirection;
  float x8_;
  float mHeight;
  float mLength;
  float mSpeed;
};
CHECK_SIZEOF(SWaterSceneNodeWaveParams, 0x18);

struct SWaterMaterialNormalMap {
  SWaterMaterialNormalMap();

  CObjectId mTexture;
  CVector2f mVelocity;
  float x18_;
  float mScale;
};
CHECK_SIZEOF(SWaterMaterialNormalMap, 0x20);

// The shader's as well.
struct SWaterRainDropParams {
  SWaterRainDropParams();

  CVector2f mTexelSize; // of the noise
  float x8_;
  float xc_;
  CVector2f x10_;
  float x18_;
  float x1c_;
  CVector2f x20_;
  CVector2f x28_;
};
CHECK_SIZEOF(SWaterRainDropParams, 0x30);

struct SWaterialMaterialCreateData {
  SWaterialMaterialCreateData();

  SWaterSceneNodeWaveParams mWaves[2];
  SWaterMaterialNormalMap mNormalMap;
  CColor4f mColor;
  float x60_;
  float mRoughness;
  CColor4f mFogColor;
  float mFogDistance;
  float x7c_;
  float x80_;
  float x84_; // not set by the constructor
  CObjectId mProjectedLightmap;
  CObjectId mRainDropRippleNoise;
  SWaterRainDropParams mRainDrops;
  CObjectId mFlowMap;
  CVector2f xe8_;
  float xf0_;
  float xf4_;
  float mFlowStrength;
  float mFlowForce;
  float mFlowStepsPerSecond;
  CVector3f mFlowUpdateDistances; // of the camera; negative ones don't count
};
CHECK_SIZEOF(SWaterialMaterialCreateData, 0x110);
CHECK_OFFSETOF(SWaterialMaterialCreateData, mProjectedLightmap, 0x88);
CHECK_OFFSETOF(SWaterialMaterialCreateData, mFlowMap, 0xd8);
