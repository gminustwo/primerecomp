#include "Kyoto/Graphics/CRenderPass_LightGather.hpp"

#include "Kyoto/Graphics/AmbientLighting.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CClusteredData.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CLightPrePassLightingData.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CRenderPass_TiledLightGather.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneLightCache.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/LightSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/NClusteredLighting.hpp"
#include "Kyoto/Graphics/NGoboMap.hpp"
#include "Kyoto/Graphics/NLightGatherBin.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Graphics/TextureUtil.hpp"
#include "Kyoto/Materials/CAmbientSourceMaterialData.hpp"
#include "Kyoto/Materials/CClusteredLightingMaterialData.hpp"
#include "Kyoto/Materials/CDirectionalLightingMaterialData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/vector_grow.hpp"

typedef CDirectionalLightingMaterialData::SCachedLight SCachedLight;

CRenderPass_LightGather::CRenderPass_LightGather()
: mGatherMode(kGM_All)
, mLightTileCount(3, 3)
, mLightQueries(false)
, mFrameBuffer(CGraphicsUtil::BuildEmptyFrameBuffer())
, mShadowCasterFilter(CDrawFilter::MakeInclude(TDrawFlags(uchar(1 << 1)))) {}

CRenderPass_LightGather::~CRenderPass_LightGather() {}

void CRenderPass_LightGather::SetGatherMode(EGatherMode mode) {
  if (mode < kGM_Count) {
    mGatherMode = mode;
  }
}

void CRenderPass_LightGather::SetLightTileCount(const CVector2i& count) { mLightTileCount = count; }

void CRenderPass_LightGather::SetEnableLightQueries(bool enable) { mLightQueries = enable; }

void CRenderPass_LightGather::SetShadowCasterFilter(const CDrawFilter& filter) { mShadowCasterFilter = filter; }

CLightGatherLightingData CRenderPass_LightGather::Build(CGraphicsDeviceContext& context, CScene& scene,
                                                        CSceneRenderContext& renderContext,
                                                        const CCameraSceneNode& camera, const CVector2i& viewport,
                                                        const rstl::ncrc_ptr< CGraphicsTextureToken >& depth,
                                                        EAllowLightPrePassOverflow overflow) {
  const CSceneLightCache& cache = scene.GetLightCache();
  if (cache.IsFullBright()) {
    return CLightGatherLightingData(rstl::single_ptr< CAmbientSourceMaterialData >(NEW CAmbientSourceMaterialData(
                                        EMaterialDataId(0x60), NAmbientLighting::CAmbientSource::FullBright())),
                                    rstl::single_ptr< CClusteredLightingMaterialData >(),
                                    rstl::single_ptr< CDirectionalLightingMaterialData >(),
                                    rstl::single_ptr< CLightPrePassLightingData >());
  }
  if (cache.IsPureBlack() || renderContext.mBins.GetFlags().Has(NSceneRenderContext::EFlag(12))) {
    return CLightGatherLightingData(rstl::single_ptr< CAmbientSourceMaterialData >(),
                                    rstl::single_ptr< CClusteredLightingMaterialData >(),
                                    rstl::single_ptr< CDirectionalLightingMaterialData >(),
                                    rstl::single_ptr< CLightPrePassLightingData >());
  }
  rstl::single_ptr< CAmbientSourceMaterialData > ambient(BuildAmbientSourceMaterialData(scene, camera).release());
  CLightGatherBin lights;
  CSceneRenderQueryResult casters;
  BuildLightGatherBin(context, scene, renderContext, camera, depth, lights, casters);
  mClusteredLightGather.SetKeepsOverflow(overflow != kALP_No);
  rstl::single_ptr< CClusteredLightingMaterialData > clustered(
      BuildClusteredLightMaterialData(context, scene, renderContext, camera, viewport, lights, casters).release());
  rstl::single_ptr< CDirectionalLightingMaterialData > directional(
      BuildDirectionalLightingMaterialData(context, scene, renderContext, camera, lights, casters).release());
  rstl::single_ptr< CLightPrePassLightingData > lightPrePass;
  if (overflow == kALP_Yes) {
    lightPrePass.reset(
        BuildLightPrePassLightingData(context, scene, renderContext, camera, lights, casters).release());
  }
  return CLightGatherLightingData(rstl::move(ambient), rstl::move(clustered), rstl::move(directional),
                                  rstl::move(lightPrePass));
}

rstl::auto_ptr< CAmbientSourceMaterialData >
CRenderPass_LightGather::BuildAmbientSourceMaterialData(const CScene& scene, const CCameraSceneNode& camera) const {
  if (!NRenderDebugDefaults::skAmbientLightingEnabled) {
    return rstl::auto_ptr< CAmbientSourceMaterialData >();
  }
  const CColor4f color = mGatherMode == kGM_Baked ? scene.GetBakedAmbientLight() : scene.GetAmbientLight();
  if (scene.GetLightCache().GetAmbientSource().IsBlack() && color.GetRed() == 0.0f && color.GetGreen() == 0.0f &&
      color.GetBlue() == 0.0f && color.GetAlpha() == 1.0f) {
    return rstl::auto_ptr< CAmbientSourceMaterialData >();
  }
  CTransform4f worldToView;
  CGraphicsMath::CreateNativeWorldToViewRotation(camera.GetCameraToWorld(), worldToView);
  NAmbientLighting::CAmbientSource source = scene.GetLightCache().GetAmbientSource();
  source.Rotate(worldToView);
  source.AddFlatAmbient(color);
  return rstl::auto_ptr< CAmbientSourceMaterialData >(
      NEW CAmbientSourceMaterialData(EMaterialDataId(0x60), source));
}

void CRenderPass_LightGather::BuildLightGatherBin(CGraphicsDeviceContext& context, CScene& scene,
                                                  CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
                                                  const rstl::ncrc_ptr< CGraphicsTextureToken >& depth,
                                                  CLightGatherBin& lights, CSceneRenderQueryResult& casters) {
  lights.FilterLights(scene, context, renderContext, camera, mQueryResults, ELightGatherBinFilter(mGatherMode));
  if (lights.mShadowMapLights.HasLights()) {
    CSceneRenderQuery query;
    query.SetDrawFilter(mShadowCasterFilter);
    scene.ProcessQuery(query, casters);
    if (casters.GetNodes().size() == 0) {
      lights.mLights.Append(lights.mShadowMapLights);
      lights.mShadowMapLights.Clear();
    }
  }
  const bool hasQueries = lights.HasPositionalLightQueries();
  if (mLightQueries && hasQueries && depth) {
    mFrameBuffer->ReplaceAttachments(
        rstl::memory_array< const rstl::ncrc_ptr< CGraphicsTextureToken > >(), depth);
    NLightGatherBin::render_light_occlusion_queries(context, *mFrameBuffer, mQueryResults, mQueries, scene, camera,
                                                    lights.mLights, lights.mGoboLights, lights.mShadowMapLights);
    mFrameBuffer->ClearAttachments();
  } else {
    mQueryResults.clear();
  }
}

rstl::auto_ptr< CClusteredLightingMaterialData > CRenderPass_LightGather::BuildClusteredLightMaterialData(
    CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
    const CVector2i& viewport, CLightGatherBin& lights, const CSceneRenderQueryResult& casters) const {
  if (!NRenderDebugDefaults::skClusteredLightingEnabled) {
    return rstl::auto_ptr< CClusteredLightingMaterialData >();
  }
  const rstl::auto_ptr< CClusteredData > data = mClusteredLightGather.BuildClusteredData(
      context, scene, renderContext, camera, viewport, casters, mSpotShadowMap, mPointShadowMap, lights);
  if (data.get() == nullptr) {
    return rstl::auto_ptr< CClusteredLightingMaterialData >();
  }
  CTransform4f worldToView;
  CGraphicsMath::CreateNativeWorldToView(camera.GetCameraToWorld(), worldToView);
  return NClusteredLighting::build_clustered_light_material_data(*data, worldToView);
}

namespace NDirectionalLighting {

SCachedLight build_cached_light(const CTransform4f& worldToView, const CLight& light) {
  SCachedLight cached = SCachedLight::BlackPointLight();
  SCachedLight::Initialize(worldToView, light, cached);
  return cached;
}

SDirectionalLightShadowMapData
build_shadow_map_data(const SShadowMaterialData_DirectionalLight_ShadowMap& shadow) {
  SDirectionalLightShadowMapData data;
  const int count = shadow.mCascades.size();
  float end = 0.0f;
  float* const ranges = reinterpret_cast< float* >(&data.mCascadeRanges);
  for (int i = 0; i < count; ++i) {
    ranges[i] = shadow.mCascades[i].mRangeEnd;
    (&data.mViewToShadowMap0)[i] = shadow.mCascades[i].mViewToShadowMap;
  }
  if (count != 0) {
    end = shadow.mCascades[count - 1].mRangeEnd;
  }
  data.mDecayRange = CVector2f(end * 0.8f, end);
  data.mColor = shadow.mShadowColor;
  data.mTexture = NShadowMap::build_texture_handle(*shadow.mTexture, *shadow.mSampler);
  data.mRect = NTextureUtil::build_texture_size_params(*shadow.mTexture);
  return data;
}

} // namespace NDirectionalLighting

rstl::auto_ptr< CDirectionalLightingMaterialData > CRenderPass_LightGather::BuildDirectionalLightingMaterialData(
    CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
    CLightGatherBin& bin, const CSceneRenderQueryResult& casters) const {
  if (!NRenderDebugDefaults::skDirectionalLightingEnabled) {
    return rstl::auto_ptr< CDirectionalLightingMaterialData >();
  }
  const rstl::memory_array< const CLightSceneNode* const > plainNodes = bin.mLights.GetDirectionalLights();
  const rstl::memory_array< const CLightSceneNode* const > shadowNodes = bin.mShadowMapLights.GetDirectionalLights();
  CTransform4f worldToView;
  CGraphicsMath::CreateNativeWorldToView(camera.GetCameraToWorld(), worldToView);

  CDirectionalLightingMaterialData::SDirectionalLights lights;
  lights.mNodes.reserve(plainNodes.size());
  lights.mLights.reserve(plainNodes.size());
  for (const CLightSceneNode* node : plainNodes) {
    if (uint(lights.mNodes.size()) >= kMaxDirectionalLights) {
      break;
    }
    lights.mNodes.push_back(node);
    lights.mLights.push_back(NDirectionalLighting::build_cached_light(worldToView, node->GetLight()));
  }

  CDirectionalLightingMaterialData::SDirectionalShadowMapLights shadowLights;
  if (shadowNodes.size() != 0) {
    shadowLights.mDitherTexture = CGraphicsUtilCache::Get()->GetNoiseTexture(CGraphicsUtilCache::kNTT_Default);
    shadowLights.mNodes.reserve(shadowNodes.size());
    shadowLights.mLights.reserve(shadowNodes.size());
    shadowLights.mShadowMapData.reserve(shadowNodes.size());
    shadowLights.mShadows.reserve(shadowNodes.size());
    for (const CLightSceneNode* node : shadowNodes) {
      // Only the first one gets its shadow map.
      if (shadowLights.mNodes.size() == 0) {
        SDirectionalShadowMapData data = node->GetDirectionalShadowMapData() != nullptr
                                             ? *node->GetDirectionalShadowMapData()
                                             : SDirectionalShadowMapData::Default();
        NShadowMap::resolve_directional_shadow_map_data(data);
        rstl::auto_ptr< CShadowMaterialData > shadow =
            mDirectionalShadowMap.Render(context, scene, renderContext, *node, data, camera, casters);
        if (shadow.get() != nullptr) {
          shadowLights.mNodes.push_back(node);
          shadowLights.mLights.push_back(NDirectionalLighting::build_cached_light(worldToView, node->GetLight()));
          shadowLights.mShadowMapData.push_back(NDirectionalLighting::build_shadow_map_data(
              static_cast< const CShadowMaterialData_DirectionalLight_ShadowMap* >(shadow.get())->GetData()));
          shadowLights.mShadows.push_back(rstl::move(shadow));
          continue;
        }
      }
      if (uint(lights.mNodes.size()) < kMaxDirectionalLights) {
        rstl::make_room(lights.mNodes);
        rstl::make_room(lights.mLights);
        lights.mNodes.push_back(node);
        lights.mLights.push_back(NDirectionalLighting::build_cached_light(worldToView, node->GetLight()));
      }
    }
  }

  for (const CLightSceneNode* node : lights.mNodes) {
    bin.mLights.RemoveDirectionalLight(*node);
    bin.mShadowMapLights.RemoveDirectionalLight(*node);
  }
  for (const CLightSceneNode* node : shadowLights.mNodes) {
    bin.mShadowMapLights.RemoveDirectionalLight(*node);
  }
  if (lights.mNodes.size() == 0 && shadowLights.mNodes.size() == 0) {
    return rstl::auto_ptr< CDirectionalLightingMaterialData >();
  }
  rstl::auto_ptr< CDirectionalLightingMaterialData > result(
      NEW CDirectionalLightingMaterialData(EMaterialDataId(0x61)));
  result->SetDirectionalLights(rstl::move(lights));
  result->SetDirectionalShadowMapLights(rstl::move(shadowLights));
  return result;
}

rstl::auto_ptr< CLightPrePassLightingData > CRenderPass_LightGather::BuildLightPrePassLightingData(
    CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
    CLightGatherBin& lights, const CSceneRenderQueryResult& casters) const {
  if (!NRenderDebugDefaults::skTiledLightingEnabled) {
    return rstl::auto_ptr< CLightPrePassLightingData >();
  }
  CLightPrePassLightingData::TLightNodes shadowedNodes;
  CLightPrePassLightingData::TShadowData shadows;
  const ulong count = lights.mGoboLights.GetLights().size() + lights.mShadowMapLights.GetLights().size();
  if (count != 0) {
    shadowedNodes.reserve(count);
    shadows.reserve(count);
  }
  NGoboMap::accumulate_spot_light_gobo_maps(context.GetViewport(), camera, lights, shadowedNodes, shadows);
  NGoboMap::accumulate_point_light_gobo_maps(context.GetViewport(), camera, lights, shadowedNodes, shadows);
  NGoboMap::accumulate_directional_light_gobo_maps(camera, lights, shadowedNodes, shadows);
  NShadowMap::accumulate_spot_light_shadow_maps(context, renderContext, scene, camera, lights, casters, mSpotShadowMap,
                                                shadowedNodes, shadows);
  NShadowMap::accumulate_point_light_shadow_maps(context, renderContext, scene, camera, lights, casters,
                                                 mPointShadowMap, shadowedNodes, shadows);
  NShadowMap::accumulate_directional_light_shadow_maps(context, scene, renderContext, camera, lights, casters,
                                                       mDirectionalShadowMap, shadowedNodes, shadows);

  CLightPrePassLightingData::TLightTiles tiles;
  if (lights.mLights.GetPositionalLights().size() != 0) {
    const rstl::memory_array< const CLightSceneNode* const > nodes = lights.mLights.GetPositionalLights();
    tiles = CRenderPass_TiledLightGather::BuildTiledData(
        mLightTileCount, camera,
        CLightPrePassLightingData::TLightNodes(nodes.begin(), nodes.end(), rstl::rmemory_allocator()));
  }
  CLightPrePassLightingData::TLightNodes simpleNodes;
  const rstl::memory_array< const CLightSceneNode* const > directional = lights.mLights.GetDirectionalLights();
  simpleNodes.insert_into(simpleNodes.end(), directional.size(), directional.begin());
  lights.mLights.Clear();
  lights.mGoboLights.Clear();
  lights.mShadowMapLights.Clear();
  if (tiles.size() == 0 && simpleNodes.size() == 0 && shadowedNodes.size() == 0) {
    return rstl::auto_ptr< CLightPrePassLightingData >();
  }
  rstl::auto_ptr< CLightPrePassLightingData > result(NEW CLightPrePassLightingData());
  if (tiles.size() != 0) {
    result->SetLightTiles(mLightTileCount, rstl::move(tiles));
  }
  result->SetSimpleLightNodePtrs(rstl::move(simpleNodes));
  result->SetShadowedLights(rstl::move(shadowedNodes), rstl::move(shadows));
  return result;
}
