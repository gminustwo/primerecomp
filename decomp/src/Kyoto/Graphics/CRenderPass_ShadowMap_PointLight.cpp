#include "Kyoto/Graphics/CRenderPass_ShadowMap_PointLight.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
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
#include "Kyoto/Graphics/NTextureSelection.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

static const uchar kFaceCount = 6;

// What the light sees in each direction, and what throws a shadow in it.
struct SPointLightView {
  struct SFace {
    CSceneRenderQueryResult mNodes;
    CTransform4f mWorldToView;
    CTransform4f mViewToWorld;
    CFrustumPlanes mFrustum;
  };
  CHECK_SIZEOF(SFace, 0x140);

  SProjectionState mProjection;
  CMatrix4f mViewToClip;
  CTransform4f mWorldToLight;
  CTransform4f mLightToWorld;
  SFace mFaces[kFaceCount];
};

static inline bool DoesSphereTouchBox(const CSphere& sphere, const CAABox& box) {
  const CVector3f& center = sphere.GetCenter();
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  float distanceSq = 0.0f;
  if (center.GetX() < min.GetX()) {
    distanceSq += (center.GetX() - min.GetX()) * (center.GetX() - min.GetX());
  } else if (center.GetX() > max.GetX()) {
    distanceSq += (center.GetX() - max.GetX()) * (center.GetX() - max.GetX());
  }
  if (center.GetY() < min.GetY()) {
    distanceSq += (center.GetY() - min.GetY()) * (center.GetY() - min.GetY());
  } else if (center.GetY() > max.GetY()) {
    distanceSq += (center.GetY() - max.GetY()) * (center.GetY() - max.GetY());
  }
  if (center.GetZ() < min.GetZ()) {
    distanceSq += (center.GetZ() - min.GetZ()) * (center.GetZ() - min.GetZ());
  } else if (center.GetZ() > max.GetZ()) {
    distanceSq += (center.GetZ() - max.GetZ()) * (center.GetZ() - max.GetZ());
  }
  return distanceSq == 0.0f || distanceSq < sphere.GetRadius() * sphere.GetRadius();
}

// False when nothing throws a shadow.
static inline bool BuildLightView(SPointLightView& view, const CLightSceneNode& node, const SPointShadowMapData& data,
                                  const CSceneRenderQueryResult& nodes) {
  const CLight& light = node.GetLight();
  const float zNear = data.x4_;
  const float minFar = zNear + 0.01f;
  const float radius = light.GetInfluenceRadius();
  view.mProjection = CGraphicsMath::BuildProjectionStateForCube(zNear, radius < minFar ? minFar : radius);
  view.mViewToClip = CMatrix4f(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                               0.0f, 1.0f) *
                     CGraphicsMath::BuildProjectionMatrix(view.mProjection);
  view.mWorldToLight = CTransform4f::Translate(-light.GetPosition());
  view.mLightToWorld = view.mWorldToLight.GetQuickInverse();

  CSceneRenderQueryResult inReach;
  for (CRenderSceneNode* item : nodes.GetNodes()) {
    const CAABox& bounds = item->GetBounds();
    if (!bounds.Invalid() && DoesSphereTouchBox(light.GetInfluenceSphere(), bounds)) {
      inReach.Add(item);
    }
  }
  bool any = false;
  for (uchar i = 0; i != kFaceCount; ++i) {
    const ETextureSelection selection = ETextureSelection(i);
    SPointLightView::SFace& face = view.mFaces[NTextureSelection::get_cube_face_index(selection)];
    face.mViewToWorld = CGraphicsMath::BuildCameraTransformForCubeFace(light.GetPosition(), selection);
    face.mWorldToView = face.mViewToWorld.GetQuickInverse();
    const CAbsAngle fov = view.mProjection.mFovY;
    face.mFrustum =
        CFrustumPlanes::BuildPerspectiveFromFOV(face.mViewToWorld, fov, view.mProjection.mAspect, view.mProjection.mNear,
                                                view.mProjection.mFar, CFrustumPlanes::TPlaneMask(0xff));
    for (CRenderSceneNode* item : inReach.GetNodes()) {
      const CAABox& bounds = item->GetBounds();
      if (!bounds.Invalid() && face.mFrustum.BoxInFrustumPlanes(bounds)) {
        face.mNodes.Add(item);
      }
    }
    any = any || face.mNodes.GetNodes().size() != 0;
  }
  return any;
}

CRenderPass_ShadowMap_PointLight::CRenderPass_ShadowMap_PointLight() {}

CRenderPass_ShadowMap_PointLight::~CRenderPass_ShadowMap_PointLight() {}

rstl::auto_ptr< CShadowMaterialData > CRenderPass_ShadowMap_PointLight::Render(
    CGraphicsDeviceContext& context, CSceneRenderContext& renderContext, CScene& scene, const CLightSceneNode& light,
    const SPointShadowMapData& data, const CCameraSceneNode& camera, const CSceneRenderQueryResult& nodes) const {
  const uint width = NShadowMap::get_texture_size(data.mResolution);
  const uint height = NShadowMap::get_texture_size(data.mResolution);
  const TTexture texture = CGraphicsUtil::BuildCubeTextureForRenderTarget(width, height, ETextureFormat(0x11),
                                                                          ETextureFilter(1), ETextureWrap(0));
  if (texture.get() == nullptr) {
    return rstl::auto_ptr< CShadowMaterialData >();
  }
  return Render(context, renderContext, texture, scene, light, data, camera, nodes);
}

rstl::auto_ptr< CShadowMaterialData >
CRenderPass_ShadowMap_PointLight::Render(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                         const TTexture& texture, CScene& scene, const CLightSceneNode& light,
                                         const SPointShadowMapData& data, const CCameraSceneNode& camera,
                                         const CSceneRenderQueryResult& nodes) const {
  SPointLightView view;
  if (!BuildLightView(view, light, data, nodes)) {
    return rstl::auto_ptr< CShadowMaterialData >();
  }
  {
    CGraphicsState state;
    state.SetDepthBias(data.mDepthBias);
    state.SetRasterControl(SRasterControlState(EDepthClipEnabled(0), data.mConservativeRaster));
    state.SetCullMode(ECullMode(data.mCullMode));
    state.SetFrontFace(EFrontFace(0));
    state.SetColorMask(SColorMaskState::NoColorWrite(0xff));
    for (uchar i = 0; i != kFaceCount; ++i) {
      const ETextureSelection selection = ETextureSelection(i);
      const SPointLightView::SFace& face = view.mFaces[NTextureSelection::get_cube_face_index(selection)];
      const TTexture faceTexture = CGraphicsServerDevice::BuildTextureViewFromCubeFace(*texture, selection, 0);
      const CGraphicsUtil::TFrameBuffer frameBuffer = CGraphicsUtil::BuildFrameBufferFromTexture(faceTexture);
      context.BindFrameBuffer(*frameBuffer);
      context.ClearTarget(CClearTargets(uchar(1 << kCT_Depth)));
      context.TransformCache().BindProjection(view.mViewToClip);
      context.TransformCache().BindRetroViewToWorld(face.mViewToWorld);
      context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
      {
        CSceneRenderQuery query(face.mFrustum);
        query.SetMeshDrawFilter(renderContext.mQuery->GetMeshDrawFilter());
        query.MeshDrawFilter().AppendExclusion(EMeshFlag(5));
        CSceneRenderContext shadowContext(scene, face.mViewToWorld, frameBuffer->GetViewport(), nullptr, query,
                                          NModelLod::BuildParamsFromCameraAndContext(camera), CSceneTonemapParams(),
                                          CSceneRenderContext::kRP_2,
                                          NSceneRenderContext::TFlags(1 << NSceneRenderContext::kF_Jobs));
        scene.PreRenderForContext(face.mNodes, context, shadowContext);
        const CScopedDepthRangeResetter depthRange(context, 0.0f, 1.0f);
        context.BindExplicitState(state);
        scene.RenderUnsorted(context, shadowContext, kMT_DepthOnly, nullptr);
      }
      context.UnBindFrameBuffer();
    }
  }
  NShadowMap::insert_barrier_for_shadow_map_generation(context);

  CShadowMaterialData_PointLight_ShadowMap* shadow =
      NEW CShadowMaterialData_PointLight_ShadowMap(EMaterialDataId(0x5c));
  if (light.GetLight().GetDistanceAttn().mType != 0) {
    shadow->ScissorState() =
        NShadowMap::build_scissor_test(context.GetViewport(), camera.GetProjectionState(), camera.GetCameraToWorld(),
                                       light.GetLight().GetInfluenceSphere());
  }
  const CTransform4f& gfxToRetro = CGraphicsMath::GetGfxToRetroSpaceTransform();
  const CTransform4f viewToLight = view.mWorldToLight * camera.GetCameraToWorld() * gfxToRetro;
  SShadowMaterialData_PointLight_ShadowMap& out = shadow->Data();
  out.mProjection = view.mProjection;
  out.mViewToLight = CMatrix4f(viewToLight);
  out.mTexture = texture;
  out.mSampler = CGraphicsUtil::BuildTextureSamplerOverride(*texture, NShadowMap::skSamplerParams);
  return rstl::auto_ptr< CShadowMaterialData >(shadow);
}
