#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CLightGatherBin.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CRenderPass_ShadowMap_DirectionalLight.hpp"
#include "Kyoto/Graphics/CRenderPass_ShadowMap_PointLight.hpp"
#include "Kyoto/Graphics/CRenderPass_ShadowMap_SpotLight.hpp"
#include "Kyoto/Graphics/LightSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "rstl/vector_grow.hpp"

static inline SSpotShadowMapData GetSpotData(const CLightSceneNode& light) {
  return light.GetSpotShadowMapData() != nullptr ? *light.GetSpotShadowMapData() : SSpotShadowMapData::Default();
}

static inline SPointShadowMapData GetPointData(const CLightSceneNode& light) {
  return light.GetPointShadowMapData() != nullptr ? *light.GetPointShadowMapData() : SPointShadowMapData::Default();
}

static inline SDirectionalShadowMapData GetDirectionalData(const CLightSceneNode& light) {
  return light.GetDirectionalShadowMapData() != nullptr ? *light.GetDirectionalShadowMapData()
                                                        : SDirectionalShadowMapData::Default();
}

rstl::ncrc_ptr< CGraphicsTextureToken > NShadowMap::build_spot_shared_shadow_map_texture(CGraphicsDeviceContext&,
                                                                                         uint count) {
  if (count == 0) {
    return rstl::ncrc_ptr< CGraphicsTextureToken >();
  }
  const uint width = get_texture_size(kTR_2048);
  const uint height = get_texture_size(kTR_2048);
  return CGraphicsUtil::BuildTexture(SBuildTextureParams(
      ETextureType(5), ETextureFormat(0x11), EMultiSample(0), width, height, count, 5, 3, 0,
      SBuildTextureSamplerParams::Simple(ETextureFilter(1), ETextureWrap(0),
                                         SBuildTextureSamplerParams::skDefaultBorder)));
}

rstl::ncrc_ptr< CGraphicsTextureToken > NShadowMap::build_point_shared_shadow_map_texture(CGraphicsDeviceContext&,
                                                                                          uint count) {
  if (count == 0) {
    return rstl::ncrc_ptr< CGraphicsTextureToken >();
  }
  const uint width = get_texture_size(kTR_2048);
  const uint height = get_texture_size(kTR_2048);
  return CGraphicsUtil::BuildTexture(SBuildTextureParams(
      ETextureType(8), ETextureFormat(0x11), EMultiSample(0), width, height, count * 6, 5, 3, 0,
      SBuildTextureSamplerParams::Simple(ETextureFilter(1), ETextureWrap(0),
                                         SBuildTextureSamplerParams::skDefaultBorder)));
}

rstl::ncrc_ptr< CGraphicsTextureToken >
NShadowMap::build_directional_shared_shadow_map_texture(CGraphicsDeviceContext&,
                                                        rstl::memory_array< const CLightSceneNode* const > lights) {
  uint count = 0;
  for (const CLightSceneNode* light : lights) {
    SDirectionalShadowMapData data = GetDirectionalData(*light);
    resolve_directional_shadow_map_data(data);
    count += data.GetCascadeCount();
  }
  if (count == 0) {
    return rstl::ncrc_ptr< CGraphicsTextureToken >();
  }
  const uint width = get_texture_size(kTR_2048);
  const uint height = get_texture_size(kTR_2048);
  return CGraphicsUtil::BuildTexture(SBuildTextureParams(
      ETextureType(5), ETextureFormat(0x11), EMultiSample(0), width, height, count, 5, 3, 0,
      SBuildTextureSamplerParams::Simple(ETextureFilter(1), ETextureWrap(0),
                                         SBuildTextureSamplerParams::skDefaultBorder)));
}

void NShadowMap::accumulate_spot_light_shadow_maps(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                                   CScene& scene, const CCameraSceneNode& camera,
                                                   CLightGatherBin& lights, const CSceneRenderQueryResult& casters,
                                                   const CRenderPass_ShadowMap_SpotLight& pass, TLightNodes& nodes,
                                                   TShadowData& shadows) {
  TLightNodes failed;
  for (const CLightSceneNode* light : lights.mShadowMapLights.GetSpotLights()) {
    SSpotShadowMapData data = GetSpotData(*light);
    resolve_spot_shadow_map_data(data);
    rstl::auto_ptr< CShadowMaterialData > shadow =
        pass.Render(context, renderContext, scene, *light, data, camera, casters);
    if (shadow.get() == nullptr) {
      rstl::make_room(failed);
      failed.push_back(light);
    } else {
      nodes.push_back(light);
      shadows.push_back(rstl::move(shadow));
    }
  }
  for (const CLightSceneNode* light : failed) {
    lights.mShadowMapLights.RemoveSpotLight(*light);
    lights.mLights.InsertSpotLight(*light);
  }
}

void NShadowMap::accumulate_point_light_shadow_maps(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                                    CScene& scene, const CCameraSceneNode& camera,
                                                    CLightGatherBin& lights, const CSceneRenderQueryResult& casters,
                                                    const CRenderPass_ShadowMap_PointLight& pass, TLightNodes& nodes,
                                                    TShadowData& shadows) {
  TLightNodes failed;
  for (const CLightSceneNode* light : lights.mShadowMapLights.GetPointLights()) {
    SPointShadowMapData data = GetPointData(*light);
    resolve_point_shadow_map_data(data);
    rstl::auto_ptr< CShadowMaterialData > shadow =
        pass.Render(context, renderContext, scene, *light, data, camera, casters);
    if (shadow.get() == nullptr) {
      rstl::make_room(failed);
      failed.push_back(light);
    } else {
      nodes.push_back(light);
      shadows.push_back(rstl::move(shadow));
    }
  }
  for (const CLightSceneNode* light : failed) {
    lights.mShadowMapLights.RemovePointLight(*light);
    lights.mLights.InsertPointLight(*light);
  }
}

static inline void AccumulateDirectionalLights(CGraphicsDeviceContext& context, CScene& scene,
                                               CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
                                               CLightGatherBin& lights, const CSceneRenderQueryResult& casters,
                                               const CRenderPass_ShadowMap_DirectionalLight& pass,
                                               NShadowMap::TLightNodes& nodes, NShadowMap::TShadowData& shadows) {
  NShadowMap::TLightNodes failed;
  for (const CLightSceneNode* light : lights.mShadowMapLights.GetDirectionalLights()) {
    SDirectionalShadowMapData data = GetDirectionalData(*light);
    NShadowMap::resolve_directional_shadow_map_data(data);
    rstl::auto_ptr< CShadowMaterialData > shadow =
        pass.Render(context, scene, renderContext, *light, data, camera, casters);
    if (shadow.get() == nullptr) {
      rstl::make_room(failed);
      failed.push_back(light);
    } else {
      nodes.push_back(light);
      shadows.push_back(rstl::move(shadow));
    }
  }
  for (const CLightSceneNode* light : failed) {
    lights.mShadowMapLights.RemoveDirectionalLight(*light);
    lights.mLights.InsertDirectionalLight(*light);
  }
}

void NShadowMap::accumulate_directional_light_shadow_maps(
    CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
    CLightGatherBin& lights, const CSceneRenderQueryResult& casters, const CRenderPass_ShadowMap_DirectionalLight& pass,
    TLightNodes& nodes, TShadowData& shadows) {
  AccumulateDirectionalLights(context, scene, renderContext, camera, lights, casters, pass, nodes, shadows);
}

void NShadowMap::accumulate_shadow_map_lights(CGraphicsDeviceContext& context, CScene& scene,
                                              CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
                                              CLightGatherBin& lights, const CSceneRenderQueryResult& casters,
                                              const CRenderPass_ShadowMap_SpotLight& spotPass,
                                              const CRenderPass_ShadowMap_PointLight& pointPass,
                                              const CRenderPass_ShadowMap_DirectionalLight& directionalPass,
                                              TLightNodes& nodes, TShadowData& shadows) {
  accumulate_spot_light_shadow_maps(context, renderContext, scene, camera, lights, casters, spotPass, nodes, shadows);
  accumulate_point_light_shadow_maps(context, renderContext, scene, camera, lights, casters, pointPass, nodes, shadows);
  accumulate_directional_light_shadow_maps(context, scene, renderContext, camera, lights, casters, directionalPass,
                                           nodes, shadows);
}
