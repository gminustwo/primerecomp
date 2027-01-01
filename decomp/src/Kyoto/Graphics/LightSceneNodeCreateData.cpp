#include "Kyoto/Graphics/LightSceneNodeCreateData.hpp"

#include "Kyoto/Math/CloseEnough.hpp"

const SLightGoboAnimData& SLightGoboAnimData::Default() {
  static const SLightGoboAnimData sDefault(1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  return sDefault;
}

SLightGoboAnimData::SLightGoboAnimData(float scaleX, float scaleY, float angle, float angleSpeed, float offsetX,
                                       float speedX, float offsetY, float speedY)
: mScaleX(scaleX)
, mScaleY(scaleY)
, mAngle(angle)
, mAngleSpeed(angleSpeed)
, mOffsetX(offsetX)
, mSpeedX(speedX)
, mOffsetY(offsetY)
, mSpeedY(speedY) {}

bool operator==(const SLightGoboAnimData& a, const SLightGoboAnimData& b) {
  return close_enough(a.mScaleX, b.mScaleX) && close_enough(a.mScaleY, b.mScaleY) && close_enough(a.mAngle, b.mAngle) && close_enough(a.mAngleSpeed, b.mAngleSpeed) &&
         close_enough(a.mOffsetX, b.mOffsetX) && close_enough(a.mSpeedX, b.mSpeedX) && close_enough(a.mOffsetY, b.mOffsetY) && close_enough(a.mSpeedY, b.mSpeedY);
}

bool operator!=(const SLightGoboAnimData& a, const SLightGoboAnimData& b) { return !(a == b); }

const SLightGoboRadialAnimData& SLightGoboRadialAnimData::Default() {
  static const SLightGoboRadialAnimData sDefault(2.5f, 0.0f, 1.0f, 0.05f, CColor4f(0.0f, 0.0f, 0.0f, 1.0f), 0.05f, 0.1f,
                                                 CColor4f(1.0f, 1.0f, 1.0f, 1.0f));
  return sDefault;
}

SLightGoboRadialAnimData::SLightGoboRadialAnimData(float x0, float offset, float speed, float xc, CColor4f color,
                                                   float x20, float x24, CColor4f color2)
: x0_(x0), mOffset(offset), mSpeed(speed), xc_(xc), mColor(color), x20_(x20), x24_(x24), mColor2(color2) {}

bool operator==(const SLightGoboRadialAnimData& a, const SLightGoboRadialAnimData& b) {
  return close_enough(a.x0_, b.x0_) && close_enough(a.mOffset, b.mOffset) && close_enough(a.mSpeed, b.mSpeed) && close_enough(a.xc_, b.xc_) && close_enough(a.mColor, b.mColor, 0.00001f) &&
         close_enough(a.x20_, b.x20_) && close_enough(a.x24_, b.x24_) && close_enough(a.mColor2, b.mColor2, 0.00001f);
}

bool operator!=(const SLightGoboRadialAnimData& a, const SLightGoboRadialAnimData& b) { return !(a == b); }

SLightGoboCreateData::SLightGoboCreateData(const CObjectId& texture) : mTexture(texture) {}

SLightGoboCreateData::SLightGoboCreateData(const CObjectId& texture, const SLightGoboAnimData& anim)
: mTexture(texture), mAnim(anim) {}

SLightGoboCreateData::SLightGoboCreateData(const CObjectId& texture, const SLightGoboRadialAnimData& anim)
: mTexture(texture), mRadialAnim(anim) {}

const SPointShadowMapData& SPointShadowMapData::Default() {
  static const SPointShadowMapData sDefault(NShadowMap::kTR_512, 1.0f, kCM_Back, SDepthBiasState(2.0f, 4.0f, 0.0f),
                                            kCRE_Disabled);
  return sDefault;
}

SPointShadowMapData::SPointShadowMapData()
: mResolution(NShadowMap::ETextureResolution(-1)), x4_(0.0f), mCullMode(kCM_Back), mConservativeRaster(kCRE_Disabled) {}

SPointShadowMapData::SPointShadowMapData(NShadowMap::ETextureResolution resolution, float x4, ECullMode cullMode,
                                         const SDepthBiasState& depthBias,
                                         EConservativeRasterEnabled conservativeRaster)
: mResolution(resolution)
, x4_(x4)
, mCullMode(uchar(cullMode))
, mDepthBias(depthBias)
, mConservativeRaster(conservativeRaster) {}

const SSpotShadowMapData& SSpotShadowMapData::Default() {
  static const SSpotShadowMapData sDefault(NShadowMap::kTR_512, 1.0f, kCM_Back, SDepthBiasState(2.0f, 4.0f, 0.0f),
                                           kCRE_Disabled);
  return sDefault;
}

SSpotShadowMapData::SSpotShadowMapData()
: mResolution(NShadowMap::ETextureResolution(-1)), x4_(0.0f), mCullMode(kCM_Back), mConservativeRaster(kCRE_Disabled) {}

SSpotShadowMapData::SSpotShadowMapData(NShadowMap::ETextureResolution resolution, float x4, ECullMode cullMode,
                                       const SDepthBiasState& depthBias, EConservativeRasterEnabled conservativeRaster)
: mResolution(resolution)
, x4_(x4)
, mCullMode(uchar(cullMode))
, mDepthBias(depthBias)
, mConservativeRaster(conservativeRaster) {}

const SDirectionalShadowMapData& SDirectionalShadowMapData::Default() {
  static const SDirectionalShadowMapData sDefault(NShadowMap::kTR_1024, kCM_Back, SDepthBiasState(2.0f, 4.0f, 0.0f),
                                                  100.0f, NShadowMap::kCC_1, 0.8f,
                                                  rstl::memory_array< const float >(), kCRE_Disabled);
  return sDefault;
}

SDirectionalShadowMapData::~SDirectionalShadowMapData() {}

SDirectionalShadowMapData::SDirectionalShadowMapData()
: mResolution(NShadowMap::ETextureResolution(-1))
, mCullMode(kCM_Back)
, mMaximumDistance(0.0f)
, mCascades(NShadowMap::ECascadeCount(-1))
, x18_(0.8f)
, mConservativeRaster(kCRE_Disabled) {}

SDirectionalShadowMapData::SDirectionalShadowMapData(NShadowMap::ETextureResolution resolution, ECullMode cullMode,
                                                     const SDepthBiasState& depthBias, float maximumDistance,
                                                     NShadowMap::ECascadeCount cascades, float x18,
                                                     const rstl::memory_array< const float >& distances,
                                                     EConservativeRasterEnabled conservativeRaster)
: mResolution(resolution)
, mCullMode(uchar(cullMode))
, mDepthBias(depthBias)
, mMaximumDistance(maximumDistance)
, mCascades(cascades)
, x18_(x18)
, mDistances(distances.begin(), distances.end(), rstl::rmemory_allocator())
, mConservativeRaster(conservativeRaster) {}

float SDirectionalShadowMapData::GetMaximumDistance() const {
  return mCascades != NShadowMap::ECascadeCount(-1) ? mMaximumDistance : mDistances.data()[mDistances.size() - 1];
}

uint SDirectionalShadowMapData::GetCascadeCount() const {
  return mCascades != NShadowMap::ECascadeCount(-1) ? NShadowMap::get_cascade_count(mCascades) : uint(mDistances.size());
}

CLightSceneNodeCreateData::CLightSceneNodeCreateData(const char* name, TLightSceneNodeFlags flags, int store,
                                                     const CObjectId& textureScope)
: mFlags(flags), mStore(store), mTextureScope(textureScope) {}
