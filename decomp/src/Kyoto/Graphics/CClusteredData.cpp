#include "Kyoto/Graphics/CClusteredData.hpp"

CClusteredData::CClusteredData()
: mClusterCountX(0)
, mClusterCountY(0)
, mClusterCountZ(0)
, mTileWidth(0)
, mTileHeight(0)
, mDepthPower(0.0f)
, mDepthScale(0.0f)
, mDepthNear(0.0f)
, mDepthRange(0.0f)
, mLightMaskSource(NClusteredLighting::kLMS_Texture) {}

CClusteredData::~CClusteredData() {}

void CClusteredData::SetClusterCounts(uint x, uint y, uint z) {
  mClusterCountX = x;
  mClusterCountY = y;
  mClusterCountZ = z;
}

void CClusteredData::SetClusterTileSize(uint width, uint height) {
  mTileWidth = width;
  mTileHeight = height;
}

void CClusteredData::SetDepthMappingParams(float power, float scale, float near, float range) {
  mDepthPower = power;
  mDepthScale = scale;
  mDepthNear = near;
  mDepthRange = range;
}

void CClusteredData::SetClusterLightMaskSource(NClusteredLighting::ELightMaskSrc source) { mLightMaskSource = source; }

void CClusteredData::SetClusterLightMaskTexture(NClusteredLighting::ELightGroup group, const TTexture& texture) {
  mLightMaskTextures[group] = texture;
}

void CClusteredData::SetUnshadowedLights(TLightNodes&& lights) { mUnshadowedLights = rstl::move(lights); }

void CClusteredData::SetSpotShadowMapLights(TLightNodes&& lights) { mSpotLights.mLights = rstl::move(lights); }

void CClusteredData::SetSpotShadowMapData(TShadowData&& shadows) { mSpotLights.mShadows = rstl::move(shadows); }

void CClusteredData::SetSpotSharedShadowMap(const TTexture& texture,
                                            const rstl::rc_ptr< CGraphicsTextureSampler >& sampler) {
  mSpotLights.mSharedTexture = texture;
  mSpotLights.mSharedSampler = sampler;
}

void CClusteredData::SetPointShadowMapLights(TLightNodes&& lights) { mPointLights.mLights = rstl::move(lights); }

void CClusteredData::SetPointShadowMapData(TShadowData&& shadows) { mPointLights.mShadows = rstl::move(shadows); }

void CClusteredData::SetPointSharedShadowMap(const TTexture& texture,
                                             const rstl::rc_ptr< CGraphicsTextureSampler >& sampler) {
  mPointLights.mSharedTexture = texture;
  mPointLights.mSharedSampler = sampler;
}
