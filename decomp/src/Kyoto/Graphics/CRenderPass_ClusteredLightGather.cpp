#include "Kyoto/Graphics/CRenderPass_ClusteredLightGather.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CLightGatherBin.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CRenderPass_ShadowMap_PointLight.hpp"
#include "Kyoto/Graphics/CRenderPass_ShadowMap_SpotLight.hpp"
#include "Kyoto/Graphics/NGBuffer.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CClusteredCullMaterialData.hpp"
#include "Kyoto/Materials/NMaterialClusteredCull.hpp"
#include "Kyoto/Materials/NMaterialClusteredLightPrePass.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/algorithm.hpp"

#include "libm.h"

static const uint skMaxShadowMapLights = 8;
static const uint skMaxClustersX = 34;
static const uint skMaxClustersY = 19;

// For the largest picture there is.
static const uint skMaxViewportWidth = 1600;
static const uint skMaxViewportHeight = 900;

static inline uint GetClusterCount(uint size, uint most) {
  const uint tile = NRenderDebugDefaults::skClusterPixelsPerTile;
  return rstl::min_val((size + tile - 1) / tile, most);
}

static inline uint GetClusterSlices() {
  switch (NRenderDebugDefaults::skClusteredSliceChoice) {
  case NRenderDebugDefaults::kCSC_8:
    return 8;
  case NRenderDebugDefaults::kCSC_16:
    return 16;
  case NRenderDebugDefaults::kCSC_32:
    return 32;
  }
  return 0;
}

CRenderPass_ClusteredLightGather::CRenderPass_ClusteredLightGather()
: mFrameBuffer(CGraphicsUtil::BuildEmptyFrameBuffer()), x520_(true) {}

CRenderPass_ClusteredLightGather::~CRenderPass_ClusteredLightGather() {}

rstl::auto_ptr< CClusteredData > CRenderPass_ClusteredLightGather::BuildClusteredData(
    CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
    const CVector2i& viewport, const CSceneRenderQueryResult& nodes, const CRenderPass_ShadowMap_SpotLight& spotPass,
    const CRenderPass_ShadowMap_PointLight& pointPass, CLightGatherBin& lights) const {
  if (!lights.mLights.HasLights() && lights.mShadowMapLights.GetPositionalLights().size() == 0) {
    return rstl::auto_ptr< CClusteredData >();
  }
  const NRenderDebugDefaults::EClusteredCullMethod cullMethod = NRenderDebugDefaults::skClusteredCullMethod;
  CClusterContext clusters;
  SetupClusterContextBase(clusters, camera, viewport);
  ComputeCullingPlanes(clusters.mPlanes, clusters, camera);
  GenerateSpotShadowMapData(context, renderContext, scene, camera, nodes, spotPass, lights, *clusters.mData);
  GeneratePointShadowMapData(context, renderContext, scene, camera, nodes, pointPass, lights, *clusters.mData);
  SetupClusterContextResources(clusters, cullMethod);
  if (x520_) {
    lights.mLights.GetLights();
  }
  clusters.mData->mUnshadowedLights = lights.mLights.ReleaseLights(32);
  if (cullMethod == NRenderDebugDefaults::kCCM_Raster) {
    CullLightsGPU(context, clusters,
                  !clusters.mData->mSpotLights.mShadows.empty() || !clusters.mData->mPointLights.mShadows.empty());
  }
  return clusters.mData;
}

void CRenderPass_ClusteredLightGather::SetupClusterContextBase(CClusterContext& clusters,
                                                               const CCameraSceneNode& camera,
                                                               const CVector2i& viewport) const {
  const uint countX = GetClusterCount(viewport.GetX(), skMaxClustersX);
  const uint countY = GetClusterCount(viewport.GetY(), skMaxClustersY);
  const uint slices = GetClusterSlices();
  clusters.mDepths.clear();
  clusters.mDepthRange = NRenderDebugDefaults::skClusterMaxDepth;
  clusters.mDepths.reserve(slices);
  const float depthStep = FastReciprocalF(float(slices));
  for (uint i = 0; i < slices; ++i) {
    clusters.mDepths.push_back(depthStep * float(i) * clusters.mDepthRange);
  }
  const uint width = viewport.GetX();
  const uint height = viewport.GetY();
  const uint tileWidth = (countX + width - 1) / countX;
  const uint tileHeight = (countY + height - 1) / countY;
  clusters.mScreenScale.SetX(float(tileWidth * countX) / float(width));
  clusters.mScreenScale.SetY(float(tileHeight * countY) / float(height));
  const float power = 1.0f;
  const float near = camera.GetProjectionState().mNear;
  const uint countZ = clusters.mDepths.size();
  const float scale = powf(FastReciprocalF(clusters.mDepthRange), FastReciprocalF(power)) * float(countZ);
  clusters.mData = rstl::auto_ptr< CClusteredData >(NEW CClusteredData());
  clusters.mData->SetClusterCounts(countX, countY, slices);
  clusters.mData->SetClusterTileSize(tileWidth, tileHeight);
  clusters.mData->SetDepthMappingParams(power, scale, near, clusters.mDepthRange);
}

void CRenderPass_ClusteredLightGather::ComputeCullingPlanes(SCullingPlanes& planes, const CClusterContext& clusters,
                                                            const CCameraSceneNode& camera) const {
  const CFrustumPlanes& frustum = camera.GetFrustum();
  const CFrustumPlanes::TCorners& corners = frustum.GetCorners();
  ComputeScreenPlanes(planes.mX, clusters.mData->mClusterCountX, clusters.mScreenScale.GetX(), corners[3], corners[0],
                      corners[2], corners[1], corners[7], corners[4]);
  ComputeScreenPlanes(planes.mY, clusters.mData->mClusterCountY, clusters.mScreenScale.GetY(), corners[2], corners[3],
                      corners[1], corners[0], corners[6], corners[7]);
  ComputeDepthPlanes(planes.mZ, clusters, frustum.GetPlanes()[CFrustumPlanes::kP_Near].AsNegated());
}

bool CRenderPass_ClusteredLightGather::GenerateSpotShadowMapData(
    CGraphicsDeviceContext& context, CSceneRenderContext& renderContext, CScene& scene, const CCameraSceneNode& camera,
    const CSceneRenderQueryResult& nodes, const CRenderPass_ShadowMap_SpotLight& pass, CLightGatherBin& lights,
    CClusteredData& data) const {
  const CLightArrays::CLightNodes spotLights = lights.mShadowMapLights.GetSpotLights();
  if (spotLights.size() != 0) {
    CClusteredData::TShadowData shadows;
    shadows.reserve(spotLights.size());
    TLightNodes shadowLights;
    shadowLights.reserve(spotLights.size());
    TLightNodes done;
    done.reserve(spotLights.size());
    for (const CLightSceneNode* light : spotLights) {
      if (!light->HasLuma2Attenuation()) {
        SSpotShadowMapData mapData =
            light->GetSpotShadowMapData() != nullptr ? *light->GetSpotShadowMapData() : SSpotShadowMapData::Default();
        NShadowMap::resolve_spot_shadow_map_data(mapData);
        const rstl::auto_ptr< CShadowMaterialData > shadow =
            pass.Render(context, renderContext, scene, *light, mapData, camera, nodes);
        if (shadow.get() == nullptr) {
          lights.mLights.InsertSpotLight(*light);
        } else {
          shadows.push_back(shadow);
          shadowLights.push_back(light);
        }
        done.push_back(light);
      }
      if (uint(shadowLights.size()) >= skMaxShadowMapLights) {
        break;
      }
    }
    data.mSpotLights.mShadows = rstl::move(shadows);
    data.mSpotLights.mLights = rstl::move(shadowLights);
    for (const CLightSceneNode* light : done) {
      lights.mShadowMapLights.RemoveSpotLight(*light);
    }
  }
  if (data.mSpotLights.mSharedTexture.get() == nullptr) {
    data.SetSpotSharedShadowMap(CGraphicsUtilCache::Get()->GetWhiteTexture(), rstl::rc_ptr< CGraphicsTextureSampler >());
  }
  return true;
}

bool CRenderPass_ClusteredLightGather::GeneratePointShadowMapData(
    CGraphicsDeviceContext& context, CSceneRenderContext& renderContext, CScene& scene, const CCameraSceneNode& camera,
    const CSceneRenderQueryResult& nodes, const CRenderPass_ShadowMap_PointLight& pass, CLightGatherBin& lights,
    CClusteredData& data) const {
  const CLightArrays::CLightNodes pointLights = lights.mShadowMapLights.GetPointLights();
  if (pointLights.size() != 0) {
    CClusteredData::TShadowData shadows;
    shadows.reserve(pointLights.size());
    TLightNodes shadowLights;
    shadowLights.reserve(pointLights.size());
    TLightNodes done;
    done.reserve(pointLights.size());
    for (const CLightSceneNode* light : pointLights) {
      if (!light->HasLuma2Attenuation()) {
        SPointShadowMapData mapData =
            light->GetPointShadowMapData() != nullptr ? *light->GetPointShadowMapData() : SPointShadowMapData::Default();
        NShadowMap::resolve_point_shadow_map_data(mapData);
        const rstl::auto_ptr< CShadowMaterialData > shadow =
            pass.Render(context, renderContext, scene, *light, mapData, camera, nodes);
        if (shadow.get() == nullptr) {
          lights.mLights.InsertPointLight(*light);
        } else {
          shadows.push_back(shadow);
          shadowLights.push_back(light);
        }
        done.push_back(light);
      }
      if (uint(shadowLights.size()) >= skMaxShadowMapLights) {
        break;
      }
    }
    data.mPointLights.mShadows = rstl::move(shadows);
    data.mPointLights.mLights = rstl::move(shadowLights);
    for (const CLightSceneNode* light : done) {
      lights.mShadowMapLights.RemovePointLight(*light);
    }
  }
  if (data.mPointLights.mSharedTexture.get() == nullptr) {
    data.SetPointSharedShadowMap(CGraphicsUtilCache::Get()->GetWhiteTexture(), rstl::rc_ptr< CGraphicsTextureSampler >());
  }
  return true;
}

void CRenderPass_ClusteredLightGather::SetupClusterContextResources(
    CClusterContext& clusters, NRenderDebugDefaults::EClusteredCullMethod method) const {
  if (method != NRenderDebugDefaults::kCCM_Raster) {
    return;
  }
  clusters.mData->SetClusterLightMaskSource(NClusteredLighting::kLMS_Texture);
  SetupClusterTexture(clusters, NClusteredLighting::kLG_Unshadowed);
  if (!clusters.mData->mSpotLights.mShadows.empty() || !clusters.mData->mPointLights.mShadows.empty()) {
    SetupClusterTexture(clusters, NClusteredLighting::kLG_ShadowMapped);
  }
}

static rstl::vector< CVector4f > BuildPlaneVectors(const rstl::vector< CPlane >& planes) {
  rstl::vector< CVector4f > vectors;
  vectors.reserve(planes.size());
  for (const CPlane& plane : planes) {
    vectors.push_back(CVector4f(plane.GetNormal().GetX(), plane.GetNormal().GetY(), plane.GetNormal().GetZ(),
                                plane.GetConstant()));
  }
  return vectors;
}

void CRenderPass_ClusteredLightGather::CullLightsGPU(CGraphicsDeviceContext& context, const CClusterContext& clusters,
                                                     bool shadowMapped) const {
  rstl::single_ptr< CMaterialInstanceData > material;
  if (clusters.mData->mLightMaskSource == NClusteredLighting::kLMS_Texture) {
    material = NMaterialClusteredCull::build_raster_instance();
  }
  CClusteredCullMaterialData* const cullData = static_cast< CClusteredCullMaterialData* >(
      material->ComplexData(NMaterialClusteredCull::get_cull_material_data_id()));
  if (cullData == nullptr) {
    return;
  }
  cullData->SetCullPlanesX(BuildPlaneVectors(clusters.mPlanes.mX));
  cullData->SetCullPlanesY(BuildPlaneVectors(clusters.mPlanes.mY));
  cullData->SetCullPlanesZ(BuildPlaneVectors(clusters.mPlanes.mZ));
  CullLightsGPUByType(context, clusters, *material, *cullData, clusters.mData->mUnshadowedLights, TLightNodes(),
                      NClusteredLighting::kLG_Unshadowed);
  if (shadowMapped) {
    CullLightsGPUByType(context, clusters, *material, *cullData, clusters.mData->mPointLights.mLights,
                        clusters.mData->mSpotLights.mLights, NClusteredLighting::kLG_ShadowMapped);
  }
}

void CRenderPass_ClusteredLightGather::ApplyToLightBuffers(CGraphicsDeviceContext& context,
                                                           const CCameraSceneNode& camera,
                                                           CGraphicsFrameBufferToken& target,
                                                           const NGBuffer::STextures& textures,
                                                           CMaterialInstanceData& lighting) {
  const rstl::single_ptr< CMaterialInstanceData > material = NMaterialClusteredLightPrePass::build_partial_instance(
      rstl::enum_bit_field< NMaterialClusteredLightPrePass::EFeatureFlag, int,
                            NMaterialClusteredLightPrePass::EFeatureFlag(2) >(),
      textures.mDepth, textures.mMaterial, textures.mFlags);
  CMaterialInstance instance;
  instance.Append(material.get());
  instance.Append(&lighting);
  RenderToLightBuffers(context, camera, instance, target);
}

void CRenderPass_ClusteredLightGather::RenderToLightBuffers(CGraphicsDeviceContext& context,
                                                            const CCameraSceneNode& camera,
                                                            const CMaterialInstance& material,
                                                            CGraphicsFrameBufferToken& target) {
  context.BindDefaultState();
  context.TransformCache().BindProjectionState(camera.GetProjectionState());
  context.TransformCache().BindCustom0(NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context));
  CRender2D::SetupTransforms(context.TransformCache());
  CRender2D::BindStateWithBlendMode(context, SBlendModeState(EBlendMode(1)));
  CRender2D::DrawOneTriangleFullTarget(context, target, material);
}

CRenderPass_ClusteredLightGather::SClusterBufferMapping::SClusterBufferMapping(void* data, uint size, uint rowPitch,
                                                                               uint slicePitch)
: mData(static_cast< uint* >(data), size), mWidth(size), mRowPitch(rowPitch / 4), mSlicePitch(slicePitch / 4) {}

CRenderPass_ClusteredLightGather::SClusterBitsTexture::SClusterBitsTexture()
: mScalable(SScalableTextureDesc{kTT_2D, kSTU_RenderTarget, ETextureFilter(0)}) {}

[[gnu::weak]] void CRenderPass_ClusteredLightGather::SetupClusterTexture(CClusterContext& clusters,
                                                           NClusteredLighting::ELightGroup group) const {
  SClusterBitsTexture& masks = mLightMasks[group];
  if (masks.mTexture.get() == nullptr ||
      masks.mTexture->GetWidth() * masks.mTexture->GetHeight() !=
          clusters.mData->mClusterCountX * clusters.mData->mClusterCountY * clusters.mData->mClusterCountZ) {
    if (!masks.mScalable.IsInitialized()) {
      masks.mScalable.InitializeMaximumTexture(
          SScalableTextureDim(GetClusterCount(skMaxViewportWidth, skMaxClustersX) *
                                  GetClusterCount(skMaxViewportHeight, skMaxClustersY),
                              GetClusterSlices(), 1, 1),
          group == NClusteredLighting::kLG_Unshadowed ? ETextureFormat(9) : ETextureFormat(0x22));
    }
    masks.mScalable.InitializeScaledTexture(
        SScalableTextureDim(clusters.mData->mClusterCountX * clusters.mData->mClusterCountY,
                            clusters.mData->mClusterCountZ, 1, 1),
        &masks.mTexture);
  }
  clusters.mData->SetClusterLightMaskTexture(group, masks.mTexture);
}

// Lights that are everywhere have spheres without an end.
static rstl::vector< CVector4f > BuildLightSpheres(const rstl::vector< const CLightSceneNode* >& lights) {
  rstl::vector< CVector4f > spheres;
  spheres.reserve(lights.size());
  for (const CLightSceneNode* node : lights) {
    const CLight& light = node->GetLight();
    if (light.GetType() == kLT_Ambient || light.GetType() == kLT_Directional ||
        light.GetDistanceAttn().mType == kLDA_None) {
      spheres.push_back(CVector4f(0.0f, 0.0f, 0.0f, __FLT_MAX__));
    } else {
      const CSphere& sphere = light.GetInfluenceSphere();
      spheres.push_back(CVector4f(sphere.GetCenter().GetX(), sphere.GetCenter().GetY(), sphere.GetCenter().GetZ(),
                                  sphere.GetRadius()));
    }
  }
  return spheres;
}

void CRenderPass_ClusteredLightGather::CullLightsGPUByType(CGraphicsDeviceContext& context,
                                                           const CClusterContext& clusters,
                                                           CMaterialInstanceData& material,
                                                           CClusteredCullMaterialData& cullData,
                                                           const TLightNodes& lights0, const TLightNodes& lights1,
                                                           NClusteredLighting::ELightGroup group) const {
  rstl::vector< CVector4f > spheres0 = BuildLightSpheres(lights0);
  rstl::vector< CVector4f > spheres1 = BuildLightSpheres(lights1);
  const int countX = clusters.mData->mClusterCountX;
  const int countY = clusters.mData->mClusterCountY;
  cullData.SetParams(CVector4i(spheres0.size(), spheres1.size(), countX * countY, countX));
  cullData.SetLightSpheres(0, rstl::move(spheres0));
  cullData.SetLightSpheres(1, rstl::move(spheres1));
  cullData.SetChannelCount(group == NClusteredLighting::kLG_Unshadowed ? 1 : 2);
  {
    const rstl::ncrc_ptr< CGraphicsTextureToken > texture = clusters.mData->mLightMaskTextures[group];
    mFrameBuffer->ReplaceAttachments(rstl::memory_array< const rstl::ncrc_ptr< CGraphicsTextureToken > >(&texture, 1),
                                     rstl::ncrc_ptr< CGraphicsTextureToken >());
  }
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::DrawOneTriangleFullTarget(context, *mFrameBuffer, material);
  context.InsertBarrier(kBT_WaitFor1);
  mFrameBuffer->ClearAttachments();
}

void CRenderPass_ClusteredLightGather::ComputeScreenPlanes(TPlanes& planes, uint count, float scale,
                                                           const CVector3f& nearStart, const CVector3f& nearEnd,
                                                           const CVector3f& nearStart2, const CVector3f& nearEnd2,
                                                           const CVector3f& farStart, const CVector3f& farEnd) const {
  planes.reserve(count + 1);
  planes.clear();
  for (int i = 0; i < planes.capacity(); ++i) {
    const float t = float(i) * scale / float(count);
    const float s = 1.0f - t;
    planes.emplace_back(nearStart * s + nearEnd * t, nearStart2 * s + nearEnd2 * t, farStart * s + farEnd * t);
  }
}

void CRenderPass_ClusteredLightGather::ComputeDepthPlanes(TPlanes& planes, const CClusterContext& clusters,
                                                          const CPlane& near) const {
  planes.reserve(clusters.mDepths.size() + 1);
  planes.clear();
  for (const float depth : clusters.mDepths) {
    planes.push_back(near.AsTranslatedAlongNormal(depth));
  }
  planes.push_back(near.AsTranslatedAlongNormal(clusters.mDepthRange));
}
