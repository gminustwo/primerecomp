#include "Kyoto/Graphics/CRenderPass_ShadowMap_SpotLight.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/LightSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/NModelLod.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

// What the light sees, and what throws a shadow in it.
struct SSpotLightView {
  CSceneRenderQueryResult mNodes;
  SProjectionState mProjection;
  CMatrix4f mViewToClip;
  CTransform4f mWorldToView;
  CTransform4f mViewToWorld;
  CFrustumPlanes mFrustum;
};

static inline void BuildLightView(SSpotLightView& view, const CLightSceneNode& node, const SSpotShadowMapData& data,
                                  const CSceneRenderQueryResult& nodes) {
  const CLight& light = node.GetLight();
  const CTransform4f viewToWorld = CTransform4f::LookAt(light.GetPosition(), light.GetPosition() + light.GetDirection(),
                                                        CVector3f::skUpVector, 0.001f);
  const CTransform4f worldToView = viewToWorld.GetQuickInverse();
  const float outer = light.GetAngleAttn().mOuter.AsRadians();
  const CAbsAngle fov = CAbsAngle::FromRadians(outer + outer);
  const float zNear = data.x4_;
  const float minFar = zNear + 0.01f;
  const float radius = light.GetInfluenceRadius();
  const SProjectionState projection =
      SProjectionState::BuildPerspective(fov, 1.0f, zNear, radius < minFar ? minFar : radius);
  const CMatrix4f viewToClip = CGraphicsMath::BuildProjectionMatrix(projection);
  const CFrustumPlanes frustum = CFrustumPlanes::BuildPerspectiveFromFOV(
      viewToWorld, projection.mFovY, projection.mAspect, projection.mNear, projection.mFar,
      CFrustumPlanes::TPlaneMask(0xff));
  for (CRenderSceneNode* item : nodes.GetNodes()) {
    const CAABox& bounds = item->GetBounds();
    if (!bounds.Invalid() && frustum.BoxInFrustumPlanes(bounds)) {
      view.mNodes.Add(item);
    }
  }
  view.mProjection = projection;
  view.mViewToClip = viewToClip;
  view.mWorldToView = worldToView;
  view.mViewToWorld = viewToWorld;
  view.mFrustum = frustum;
}

CRenderPass_ShadowMap_SpotLight::CRenderPass_ShadowMap_SpotLight() {}

CRenderPass_ShadowMap_SpotLight::~CRenderPass_ShadowMap_SpotLight() {}

rstl::auto_ptr< CShadowMaterialData > CRenderPass_ShadowMap_SpotLight::Render(
    CGraphicsDeviceContext& context, CSceneRenderContext& renderContext, CScene& scene, const CLightSceneNode& light,
    const SSpotShadowMapData& data, const CCameraSceneNode& camera, const CSceneRenderQueryResult& nodes) const {
  const uint width = NShadowMap::get_texture_size(data.mResolution);
  const uint height = NShadowMap::get_texture_size(data.mResolution);
  const TTexture texture =
      CGraphicsUtil::BuildTextureForRenderTarget(width, height, ETextureFormat(0x11), ETextureFilter(1),
                                                 ETextureWrap(0), SBuildTextureSamplerParams::skDefaultBorder);
  if (texture.get() == nullptr) {
    return rstl::auto_ptr< CShadowMaterialData >();
  }
  return Render(context, renderContext, texture, scene, light, data, camera, nodes);
}

rstl::auto_ptr< CShadowMaterialData >
CRenderPass_ShadowMap_SpotLight::Render(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                        const TTexture& texture, CScene& scene, const CLightSceneNode& light,
                                        const SSpotShadowMapData& data, const CCameraSceneNode& camera,
                                        const CSceneRenderQueryResult& nodes) const {
  SSpotLightView view;
  BuildLightView(view, light, data, nodes);
  if (view.mNodes.GetNodes().size() == 0) {
    return rstl::auto_ptr< CShadowMaterialData >();
  }
  {
    const CGraphicsUtil::TFrameBuffer frameBuffer = CGraphicsUtil::BuildFrameBufferFromTexture(texture);
    context.BindFrameBuffer(*frameBuffer);
    context.ClearTarget(CClearTargets(uchar(1 << kCT_Depth)));
    context.TransformCache().BindProjection(view.mViewToClip);
    context.TransformCache().BindRetroViewToWorld(view.mViewToWorld);
    context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
    {
      CSceneRenderQuery query(view.mFrustum);
      query.SetMeshDrawFilter(renderContext.mQuery->GetMeshDrawFilter());
      query.MeshDrawFilter().AppendExclusion(EMeshFlag(5));
      CSceneRenderContext shadowContext(scene, view.mViewToWorld, frameBuffer->GetViewport(), nullptr, query,
                                        NModelLod::BuildParamsFromCameraAndContext(camera), CSceneTonemapParams(),
                                        CSceneRenderContext::kRP_2,
                                        NSceneRenderContext::TFlags(1 << NSceneRenderContext::kF_Jobs));
      scene.PreRenderForContext(view.mNodes, context, shadowContext);
      const CScopedDepthRangeResetter depthRange(context, 0.0f, 1.0f);
      CGraphicsState state;
      state.SetDepthBias(data.mDepthBias);
      state.SetRasterControl(SRasterControlState(EDepthClipEnabled(0), data.mConservativeRaster));
      state.SetCullMode(ECullMode(data.mCullMode));
      state.SetColorMask(SColorMaskState::NoColorWrite(0xff));
      context.BindExplicitState(state);
      scene.RenderUnsorted(context, shadowContext, kMT_DepthOnly, nullptr);
    }
    context.UnBindFrameBuffer();
    NShadowMap::insert_barrier_for_shadow_map_generation(context);
  }

  CShadowMaterialData_SpotLight_ShadowMap* shadow = NEW CShadowMaterialData_SpotLight_ShadowMap(EMaterialDataId(0x5c));
  shadow->ScissorState() = NShadowMap::build_scissor_test(context.GetViewport(), camera.GetProjectionState(),
                                                          camera.GetCameraToWorld(), view.mFrustum);
  const CMatrix4f viewport = CGraphicsMath::BuildShadowMapViewportMatrix();
  const CTransform4f& gfxToRetro = CGraphicsMath::GetGfxToRetroSpaceTransform();
  const CTransform4f viewToLight = CGraphicsMath::GetRetroToGfxSpaceTransform() * view.mWorldToView *
                                   camera.GetCameraToWorld() * gfxToRetro;
  SShadowMaterialData_SpotLight_ShadowMap& out = shadow->Data();
  out.mProjection = view.mProjection;
  out.mViewToShadowMap = viewport * view.mViewToClip * viewToLight;
  out.mTexture = texture;
  out.mSampler = CGraphicsUtil::BuildTextureSamplerOverride(*texture, NShadowMap::skSamplerParams);
  return rstl::auto_ptr< CShadowMaterialData >(shadow);
}
