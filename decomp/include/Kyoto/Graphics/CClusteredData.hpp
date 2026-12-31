#pragma once

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CClusteredLightingMaterialData.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CLightSceneNode;

// A view divided into clusters, and the lights that reach each. The names of the fields are guesses.
class CClusteredData {
public:
  typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
  typedef rstl::vector< const CLightSceneNode* > TLightNodes;
  typedef rstl::vector< rstl::auto_ptr< CShadowMaterialData > > TShadowData;
  // The lights of one kind with a shadow map, and their maps.
  struct SShadowMapLights {
    TLightNodes mLights;
    TShadowData mShadows;
    TTexture mSharedTexture;
    rstl::rc_ptr< CGraphicsTextureSampler > mSharedSampler;
  };

  CClusteredData();
  ~CClusteredData();

  void SetClusterCounts(uint x, uint y, uint z);
  void SetClusterTileSize(uint width, uint height);
  void SetDepthMappingParams(float power, float scale, float near, float range);
  void SetClusterLightMaskSource(NClusteredLighting::ELightMaskSrc source);
  void SetClusterLightMaskTexture(NClusteredLighting::ELightGroup group, const TTexture& texture);
  void SetUnshadowedLights(TLightNodes&& lights);
  void SetSpotShadowMapLights(TLightNodes&& lights);
  void SetSpotShadowMapData(TShadowData&& shadows);
  void SetSpotSharedShadowMap(const TTexture& texture, const rstl::rc_ptr< CGraphicsTextureSampler >& sampler);
  void SetPointShadowMapLights(TLightNodes&& lights);
  void SetPointShadowMapData(TShadowData&& shadows);
  void SetPointSharedShadowMap(const TTexture& texture, const rstl::rc_ptr< CGraphicsTextureSampler >& sampler);

  uint mClusterCountX;
  uint mClusterCountY;
  uint mClusterCountZ;
  uint mTileWidth;
  uint mTileHeight;
  float mDepthPower;
  float mDepthScale;
  float mDepthNear;
  float mDepthRange;
  NClusteredLighting::ELightMaskSrc mLightMaskSource;
  TTexture mLightMaskTextures[NClusteredLighting::kLG_Count];
  TLightNodes mUnshadowedLights;
  SShadowMapLights mSpotLights;
  SShadowMapLights mPointLights;
};
CHECK_SIZEOF(CClusteredData, 0xd8);
CHECK_OFFSETOF(CClusteredData, mSpotLights, 0x58);
