#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// How a picture in front of a light moves. The names of the fields are guesses.
struct SLightGoboAnimData {
  SLightGoboAnimData(float scaleX, float scaleY, float angle, float angleSpeed, float offsetX, float speedX,
                     float offsetY, float speedY);
  static const SLightGoboAnimData& Default();

  float mScaleX;
  float mScaleY;
  float mAngle; // in degrees, the speeds for each second
  float mAngleSpeed;
  float mOffsetX;
  float mSpeedX;
  float mOffsetY;
  float mSpeedY;
};
CHECK_SIZEOF(SLightGoboAnimData, 0x20);

bool operator==(const SLightGoboAnimData& a, const SLightGoboAnimData& b);
bool operator!=(const SLightGoboAnimData& a, const SLightGoboAnimData& b);

// The same for rings that move outwards. The names of the fields are guesses.
struct SLightGoboRadialAnimData {
  SLightGoboRadialAnimData(float x0, float offset, float speed, float xc, CColor4f color, float x20, float x24,
                           CColor4f color2);
  static const SLightGoboRadialAnimData& Default();

  float x0_;
  float mOffset;
  float mSpeed;
  float xc_;
  CColor4f mColor;
  float x20_;
  float x24_;
  CColor4f mColor2;
};
CHECK_SIZEOF(SLightGoboRadialAnimData, 0x38);

bool operator==(const SLightGoboRadialAnimData& a, const SLightGoboRadialAnimData& b);
bool operator!=(const SLightGoboRadialAnimData& a, const SLightGoboRadialAnimData& b);

// A picture in front of a light. The names of the fields are guesses.
struct SLightGoboCreateData {
  SLightGoboCreateData(const CObjectId& texture);
  SLightGoboCreateData(const CObjectId& texture, const SLightGoboAnimData& anim);
  SLightGoboCreateData(const CObjectId& texture, const SLightGoboRadialAnimData& anim);

  CObjectId mTexture;
  rstl::optional_object< SLightGoboAnimData > mAnim;
  rstl::optional_object< SLightGoboRadialAnimData > mRadialAnim;
};
CHECK_SIZEOF(SLightGoboCreateData, 0x70);

// How a light's shadows are drawn. The names of the fields are guesses.
struct SPointShadowMapData {
  SPointShadowMapData();
  SPointShadowMapData(NShadowMap::ETextureResolution resolution, float x4, ECullMode cullMode,
                      const SDepthBiasState& depthBias, EConservativeRasterEnabled conservativeRaster);
  static const SPointShadowMapData& Default();

  NShadowMap::ETextureResolution mResolution;
  float x4_;
  uchar mCullMode;
  SDepthBiasState mDepthBias;
  EConservativeRasterEnabled mConservativeRaster;
};
CHECK_SIZEOF(SPointShadowMapData, 0x1c);

struct SSpotShadowMapData {
  SSpotShadowMapData();
  SSpotShadowMapData(NShadowMap::ETextureResolution resolution, float x4, ECullMode cullMode,
                     const SDepthBiasState& depthBias, EConservativeRasterEnabled conservativeRaster);
  static const SSpotShadowMapData& Default();

  NShadowMap::ETextureResolution mResolution;
  float x4_;
  uchar mCullMode;
  SDepthBiasState mDepthBias;
  EConservativeRasterEnabled mConservativeRaster;
};
CHECK_SIZEOF(SSpotShadowMapData, 0x1c);

struct SDirectionalShadowMapData {
  SDirectionalShadowMapData();
  SDirectionalShadowMapData(NShadowMap::ETextureResolution resolution, ECullMode cullMode,
                            const SDepthBiasState& depthBias, float maximumDistance, NShadowMap::ECascadeCount cascades,
                            float x18, const rstl::memory_array< const float >& distances,
                            EConservativeRasterEnabled conservativeRaster);
  SDirectionalShadowMapData(const SDirectionalShadowMapData& other) = default;
  SDirectionalShadowMapData(SDirectionalShadowMapData&& other) = default;
  ~SDirectionalShadowMapData();
  SDirectionalShadowMapData& operator=(const SDirectionalShadowMapData& other) = default;
  SDirectionalShadowMapData& operator=(SDirectionalShadowMapData&& other) = default;
  static const SDirectionalShadowMapData& Default();
  float GetMaximumDistance() const;
  uint GetCascadeCount() const;

  NShadowMap::ETextureResolution mResolution;
  uchar mCullMode;
  SDepthBiasState mDepthBias;
  float mMaximumDistance;
  NShadowMap::ECascadeCount mCascades; // -1 when their distances are given
  float x18_;
  rstl::vector< float > mDistances;
  EConservativeRasterEnabled mConservativeRaster;
};
CHECK_SIZEOF(SDirectionalShadowMapData, 0x38);

// The names are guesses from what the scene's list of lights does with them.
enum ELightSceneNodeFlag {
  kLSNF_Baked, // part of the light that was worked out beforehand
  kLSNF_Static,
  kLSNF_Fill,
  kLSNF_Count = 4
};
typedef rstl::enum_bit_field< ELightSceneNodeFlag, short, kLSNF_Count > TLightSceneNodeFlags;

// What a light's node is made from. The names of the fields are guesses.
struct CLightSceneNodeCreateData {
  // Nothing keeps the name.
  CLightSceneNodeCreateData(const char* name, TLightSceneNodeFlags flags, int store, const CObjectId& textureScope);

  TLightSceneNodeFlags mFlags;
  int mStore; // the id of the one that has the textures
  CObjectId mTextureScope;
  rstl::optional_object< SLightGoboCreateData > mGobo;
  rstl::optional_object< SPointShadowMapData > mPointShadow;
  rstl::optional_object< SSpotShadowMapData > mSpotShadow;
  rstl::optional_object< SDirectionalShadowMapData > mDirectionalShadow;
};
CHECK_SIZEOF(CLightSceneNodeCreateData, 0x108);
