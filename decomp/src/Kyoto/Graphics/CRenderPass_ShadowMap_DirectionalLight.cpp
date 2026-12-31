#include "Kyoto/Graphics/CRenderPass_ShadowMap_DirectionalLight.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/LightSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/NModelLod.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CViewportMulticastDepthData.hpp"
#include "Kyoto/Materials/NMaterialAdvancedDepth.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

static const int kMaxCascades = 4;

// Part of the camera's view, by its depth, and what throws a shadow in it.
struct SCascade {
  CFrustumPlanes mCameraFrustum;
  float mStart;
  float mEnd;
  CSceneRenderQueryResult mNodes;
  CAABox mBounds = CAABox::skInvertedBox; // in the light's space
  SProjectionState mProjection;
  CMatrix4f mViewToClip = CMatrix4f::skIdentity;
  CTransform4f mWorldToView = CTransform4f::skIdentity;
  CTransform4f mViewToWorld = CTransform4f::skIdentity;
  CFrustumPlanes mFrustum;
};
CHECK_SIZEOF(SCascade, 0x290);

typedef rstl::reserved_vector< SCascade, kMaxCascades > TCascades;

// What all cascades see together, to draw them at once.
struct SDirectionalLightView {
  CSceneRenderQueryResult mNodes;
  CTransform4f mViewToWorld = CTransform4f::skIdentity;
  SProjectionState mProjection;
  CFrustumPlanes mFrustum;
};

static inline CFrustumPlanes BuildCameraFrustum(const CCameraSceneNode& camera, float zNear, float zFar) {
  const SProjectionState& projection = camera.GetProjectionState();
  const float start = CMath::FastMax(projection.mNear, zNear);
  const float end = CMath::FastMin(CMath::FastMax(start, zFar), projection.mFar);
  return CGraphicsMath::RebuildFrustumWithClipPlanes(camera.GetCameraToWorld(), projection, start, end);
}

// Finds what is in a frustum, and its bounds.
static void CollectNodes(CAABox& bounds, CSceneRenderQueryResult& out, const CSceneRenderQueryResult& nodes,
                         const CFrustumPlanes& frustum, const CTransform4f& worldToView) {
  bounds = CAABox::skInvertedBox;
  out.ReserveBack(nodes.GetNodes().size());
  for (CRenderSceneNode* node : nodes.GetNodes()) {
    const CAABox& box = node->GetBounds();
    if (!box.Invalid() && frustum.BoxInFrustumPlanes(box)) {
      out.Add(node);
      const CAABox inView = box.GetTransformedAABox(worldToView);
      bounds.AccumulateBounds(inView.GetMinPoint());
      bounds.AccumulateBounds(inView.GetMaxPoint());
    }
  }
}

static inline void LimitBounds(CAABox& bounds, const CAABox& view) {
  if (!bounds.Invalid() && bounds.GetVolume() > 0.0f && bounds.DoBoundsOverlap(view)) {
    bounds = bounds.GetBooleanIntersection(view);
  } else {
    bounds = view;
  }
}

// Moves in steps of a texel, so that the shadows' edges don't flicker.
static inline SProjectionState BuildSnappedProjection(const CAABox& box, uint size) {
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  const float texelX = (max.GetX() - min.GetX()) / float(size);
  const float texelY = (max.GetY() - min.GetY()) / float(size);
  const float perTexelX = FastReciprocalF(texelX);
  const float perTexelY = FastReciprocalF(texelY);
  const float minX = texelX * __builtin_floorf(min.GetX() * perTexelX);
  const float minY = texelY * __builtin_floorf(min.GetY() * perTexelY);
  const float maxX = texelX * CMath::CeilingF(max.GetX() * perTexelX);
  const float maxY = texelY * CMath::CeilingF(max.GetY() * perTexelY);
  return SProjectionState::BuildOrthographic(
      CAABox(CVector3f(minX, minY, min.GetZ()), CVector3f(maxX, maxY, max.GetZ())));
}

static void BuildCascade(SCascade& cascade, const CCameraSceneNode& camera, const CSceneRenderQueryResult& nodes,
                         const CTransform4f& viewToWorld, const CTransform4f& worldToView, bool snapToTexels,
                         const SDirectionalShadowMapData& data, float start, float end) {
  const CFrustumPlanes cameraFrustum = BuildCameraFrustum(camera, start, end);
  const CAABox viewBounds = CGraphicsMath::BuildBoundsFromFrustum(cameraFrustum, worldToView);
  const CFrustumPlanes frustum =
      CFrustumPlanes::BuildOrthographicAroundBox(viewToWorld, viewBounds, CFrustumPlanes::skSkipNearPlane);
  CAABox bounds;
  CollectNodes(bounds, cascade.mNodes, nodes, frustum, worldToView);
  LimitBounds(bounds, viewBounds);

  // A sphere, so that the size doesn't change when the camera turns.
  const uint size = NShadowMap::get_texture_size(data.mResolution);
  const CFrustumPlanes::TCorners& corners = cameraFrustum.GetCorners();
  CVector3f center = CVector3f::skZeroVector;
  for (const CVector3f& corner : corners) {
    center += corner;
  }
  center *= FastReciprocalF(float(uint(corners.size())));
  float radiusSq = 0.0f;
  for (const CVector3f& corner : corners) {
    radiusSq = CMath::FastMax(radiusSq, (corner - center).MagSquared());
  }
  const CSphere sphere(center, FastSqrtF(radiusSq) + 0.01f);
  const CAABox box = sphere.CalculateAABox(worldToView);
  const SProjectionState projection =
      snapToTexels ? BuildSnappedProjection(box, size) : SProjectionState::BuildOrthographic(box);

  cascade.mCameraFrustum = cameraFrustum;
  cascade.mStart = start;
  cascade.mEnd = end;
  cascade.mBounds = bounds;
  cascade.mProjection = projection;
  cascade.mViewToClip = CGraphicsMath::BuildProjectionMatrix(projection);
  cascade.mWorldToView = worldToView;
  cascade.mViewToWorld = viewToWorld;
  cascade.mFrustum = frustum;
}

// False when nothing throws a shadow.
static inline bool BuildLightView(TCascades& cascades, SDirectionalLightView& view, uint count, const CLightSceneNode& light,
                                  const SDirectionalShadowMapData& data, const CCameraSceneNode& camera,
                                  const CSceneRenderQueryResult& nodes) {
  const float padding = NShadowMap::get_cascade_padding();
  const CTransform4f viewToWorld =
      CTransform4f::LookAt(CVector3f::skZeroVector, CVector3f::skZeroVector + light.GetLight().GetDirection(),
                           CVector3f::skUpVector, 0.001f);
  const CTransform4f worldToView = viewToWorld.GetQuickInverse();
  const bool snapToTexels = !light.HasMoved();
  const float zNear = camera.GetProjectionState().mNear;
  float zFar;
  bool any = false;
  if (!data.mDistances.empty()) {
    zFar = CMath::FastMin(CMath::FastMax(zNear, data.mDistances[data.mDistances.size() - 1]),
                          camera.GetProjectionState().mFar);
    cascades.resize(count);
    float start = zNear;
    for (ulong i = 0; i != count; ++i) {
      SCascade& cascade = cascades[i];
      const float end = CMath::FastMin(CMath::FastMax(start, data.mDistances[i]), zFar);
      const float paddedStart = CMath::FastMax(zNear, start - padding);
      const float paddedEnd = CMath::FastMin(CMath::FastMax(paddedStart, end), zFar);
      BuildCascade(cascade, camera, nodes, viewToWorld, worldToView, snapToTexels, data, paddedStart, paddedEnd);
      cascade.mStart = start;
      cascade.mEnd = end;
      any = any || cascade.mNodes.GetNodes().size() != 0;
      start = end;
    }
  } else {
    // Between even parts and parts that each are the same number of times as deep as the one before.
    zFar = CMath::FastMin(data.mMaximumDistance, camera.GetProjectionState().mFar);
    const float logarithmic = data.x18_;
    cascades.resize(count);
    float start = zNear;
    for (ulong i = 0; i != count; ++i) {
      SCascade& cascade = cascades[i];
      const float t = float(uint(i + 1)) / float(count);
      const float even = zNear + (zFar - zNear) * t;
      const float end = even + logarithmic * (zNear * powf(zFar / zNear, t) - even);
      const float paddedStart = CMath::FastMax(zNear, start - padding);
      const float paddedEnd = CMath::FastMin(CMath::FastMax(paddedStart, end), zFar);
      BuildCascade(cascade, camera, nodes, viewToWorld, worldToView, snapToTexels, data, paddedStart, paddedEnd);
      cascade.mStart = start;
      cascade.mEnd = end;
      any = any || cascade.mNodes.GetNodes().size() != 0;
      start = paddedEnd;
    }
  }

  if (NRenderDebugDefaults::skShadowMap_Directional_AllowViewportMulticast) {
    const CFrustumPlanes cameraFrustum = BuildCameraFrustum(camera, zNear, zFar);
    const CAABox viewBounds = CGraphicsMath::BuildBoundsFromFrustum(cameraFrustum, worldToView);
    const CFrustumPlanes frustum =
        CFrustumPlanes::BuildOrthographicAroundBox(viewToWorld, viewBounds, CFrustumPlanes::skSkipNearPlane);
    CAABox bounds;
    CollectNodes(bounds, view.mNodes, nodes, frustum, worldToView);
    LimitBounds(bounds, viewBounds);
    view.mViewToWorld = viewToWorld;
    view.mProjection = SProjectionState::BuildOrthographic(bounds);
    view.mFrustum = frustum;
  }
  return any;
}

static inline CGraphicsUtil::TFrameBuffer BuildFrameBufferFromLayers(const TTexture& texture, uint first, uint count) {
  SBuildFrameBufferParams params(0);
  params.AttachTexture(SRenderTargetBuildParams::BuildTextureTarget(
      NTextureFormat::is_depth_format(texture->GetFormat()) ? kTA_Depth : kTA_Color, texture, first, count));
  return CGraphicsUtil::BuildFrameBufferFromParams(params);
}

// The least a cascade's rectangle may start at, for its viewport to stay in the range the graphics chip has.
static inline float LimitToViewportRange(float min, float wholeMin, float wholeMax, float size) {
  static const int sRangeMin = CGraphicsServerDevice::GetViewportBoundsRangeMin();
  static const int sRangeMax = CGraphicsServerDevice::GetViewportBoundsRangeMax();
  const float below = min + (min - wholeMin) * size / float(-sRangeMin);
  const float above = min + (wholeMax - min) * size / float(sRangeMax);
  return rstl::max_val(above, below);
}

static inline CSceneRenderQuery BuildQuery(const CFrustumPlanes& frustum, const CSceneRenderContext& renderContext) {
  CSceneRenderQuery query(frustum);
  query.SetMeshDrawFilter(renderContext.mQuery->GetMeshDrawFilter());
  query.MeshDrawFilter().AppendExclusion(EMeshFlag(5));
  return query;
}

// All cascades with one pass over the scene. False when there is nothing to draw to.
static inline bool RenderAtOnce(TCascades& cascades, const SDirectionalLightView& view, CGraphicsState& state, CGraphicsDeviceContext& context,
                                const TTexture& texture, CScene& scene, CSceneRenderContext& renderContext,
                                const CCameraSceneNode& camera) {
  rstl::reserved_vector< CAABox2f, kMaxCascades > viewports;
  rstl::reserved_vector< CVector2f, kMaxCascades > depthRanges;
  rstl::reserved_vector< CAABox2i, kMaxCascades > scissors;
  TMaterialInstanceData_TypedSingle< CViewportMulticastDepthData > data(
      skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x68), CViewportMulticastDepthData::EDepthType(0));
  CViewportMulticastDepthData& depthData =
      static_cast< CViewportMulticastDepthData& >(*data.ComplexData(NMaterialAdvancedDepth::get_cascaded_depth_data_id()));
  CViewportMulticastDepthData::TVectors& scales = depthData.ViewportScale();
  CViewportMulticastDepthData::TVectors& translates = depthData.ViewportTranslate();
  const uint width = texture->GetWidth();
  const uint height = texture->GetHeight();
  scales.clear();
  scales.reserve(cascades.size());
  translates.clear();
  translates.reserve(cascades.size());

  const SProjectionState& whole = view.mProjection;
  const float perWidth = FastReciprocalF(whole.mRight - whole.mLeft);
  const float perHeight = FastReciprocalF(whole.mTop - whole.mBottom);
  const float perDepth = FastReciprocalF(whole.mFar - whole.mNear);
  for (SCascade& cascade : cascades) {
    SProjectionState& part = cascade.mProjection;
    // The box is seen from behind: its smallest x is what the projection has as the right.
    const float minX = -part.mRight;
    const float minY = part.mBottom;
    float maxX = -part.mLeft;
    float maxY = part.mTop;
    const float leastX = LimitToViewportRange(minX, -whole.mRight, -whole.mLeft, float(width));
    const float leastY = LimitToViewportRange(minY, whole.mBottom, whole.mTop, float(height));
    if (leastX > maxX || leastY > maxY) {
      maxX = leastX > maxX ? leastX : maxX;
      maxY = leastY > maxY ? leastY : maxY;
      part.mLeft = -maxX;
      part.mTop = maxY;
      cascade.mViewToClip = CGraphicsMath::BuildProjectionMatrix(part);
    }
    // Where the part is in the whole, from 0 to 1.
    const float partMinX = perWidth * (minX + whole.mRight);
    const float partMinY = perHeight * (minY - whole.mBottom);
    const float partMinZ = perDepth * (part.mNear - whole.mNear);
    const float partMaxX = perWidth * (maxX + whole.mRight);
    const float partMaxY = perHeight * (maxY - whole.mBottom);
    const float partMaxZ = perDepth * (part.mFar - whole.mNear);
    const float scaleX = FastReciprocalF(partMaxX - partMinX);
    const float scaleY = FastReciprocalF(partMaxY - partMinY);
    const float scaleZ = FastReciprocalF(partMaxZ - partMinZ);
    const float offsetX = -partMinX * scaleX;
    const float offsetY = -partMinY * scaleY;
    const float offsetZ = partMinZ * scaleZ;
    viewports.emplace_back(offsetX * float(width), offsetY * float(height),
                           scaleX * float(width) + offsetX * float(width),
                           scaleY * float(height) + offsetY * float(height));
    scissors.emplace_back(0, 0, width, height);
    const float zMin = partMinZ + partMinZ + -1.0f;
    const float zMax = partMaxZ + partMaxZ + -1.0f;
    const float depth = zMin - zMax;
    depthRanges.emplace_back((zMin + 1.0f) / depth, (zMin + -1.0f) / depth);
    scales.push_back(CVector4f(scaleX, scaleY, scaleZ, 0.0f));
    translates.push_back(CVector4f(scaleX + (offsetX + offsetX) + -1.0f, scaleY + (offsetY + offsetY) + -1.0f,
                                   scaleZ - (offsetZ + offsetZ) + -1.0f, 0.0f));
  }

  context.TransformCache().BindProjectionState(whole);
  context.TransformCache().BindRetroViewToWorld(view.mViewToWorld);
  context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
  const CSceneRenderQuery query = BuildQuery(view.mFrustum, renderContext);
  const CMaterialInstance instance({&data});
  CSceneRenderContext shadowContext(
      scene, view.mViewToWorld, CAABox2i(0, 0, texture->GetWidth(), texture->GetHeight()), &instance, query,
      NModelLod::BuildParamsFromCameraAndContext(camera), CSceneTonemapParams(), CSceneRenderContext::kRP_2,
      NSceneRenderContext::TFlags(1 << NSceneRenderContext::kF_Jobs));
  scene.PreRenderForContext(view.mNodes, context, shadowContext);
  CGraphicsUtil::TFrameBuffer frameBuffer;
  {
    const SBuildFrameBufferParams params = SBuildFrameBufferParams::FromRenderTargets(
        {SRenderTargetBuildParams::BuildTextureTarget(kTA_Depth, texture, 0, 0, texture->GetDepthRange().mCount)});
    frameBuffer = CGraphicsUtil::BuildFrameBufferFromParams(params);
    if (frameBuffer.get() == nullptr) {
      return false;
    }
  }
  context.BindFrameBuffer(*frameBuffer);
  {
    const CScopedDepthRangeResetter clearDepthRange(context, 0.0f, 1.0f);
    context.ClearTarget(CClearTargets(uchar(1 << kCT_Depth)));
    context.SetViewports(viewports.data(), viewports.size());
    const CScopedDepthRangeResetter depthRange(context, depthRanges.data(), depthRanges.size());
    state.SetScissorTest(SScissorTestState::Enabled(scissors));
    context.BindExplicitState(state);
    TMaterialDataMask mask;
    mask.Set(NMaterialAdvancedDepth::get_cascaded_depth_data_id());
    const CScopedMaterialDataCache cache(context, instance, mask);
    scene.RenderUnsorted(context, shadowContext, kMT_DepthOnly, nullptr);
  }
  context.UnBindFrameBuffer();
  NShadowMap::insert_barrier_for_shadow_map_generation(context);
  return true;
}

static inline void RenderOneByOne(const TCascades& cascades, uint count, const CGraphicsState& state,
                                  CGraphicsDeviceContext& context, const TTexture& texture, CScene& scene,
                                  CSceneRenderContext& renderContext, const CCameraSceneNode& camera) {
  {
    const CGraphicsUtil::TFrameBuffer frameBuffer = BuildFrameBufferFromLayers(texture, 0, count);
    context.BindFrameBuffer(*frameBuffer);
    context.ClearTarget(CClearTargets(uchar(1 << kCT_Depth)));
    context.UnBindFrameBuffer();
  }
  for (uint i = 0; i != count; ++i) {
    const CGraphicsUtil::TFrameBuffer frameBuffer = BuildFrameBufferFromLayers(texture, i, 1);
    context.BindFrameBuffer(*frameBuffer);
    const SCascade& cascade = cascades[i];
    context.TransformCache().BindProjection(cascade.mViewToClip);
    context.TransformCache().BindRetroViewToWorld(cascade.mViewToWorld);
    context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
    const CSceneRenderQuery query = BuildQuery(cascade.mFrustum, renderContext);
    CSceneRenderContext shadowContext(scene, cascade.mViewToWorld, frameBuffer->GetViewport(), nullptr, query,
                                      NModelLod::BuildParamsFromCameraAndContext(camera), CSceneTonemapParams(),
                                      CSceneRenderContext::kRP_2,
                                      NSceneRenderContext::TFlags(1 << NSceneRenderContext::kF_Jobs));
    scene.PreRenderForContext(cascade.mNodes, context, shadowContext);
    const CScopedDepthRangeResetter depthRange(context, 0.0f, 1.0f);
    context.BindExplicitState(state);
    scene.RenderUnsorted(context, shadowContext, kMT_DepthOnly, nullptr);
    context.UnBindFrameBuffer();
    NShadowMap::insert_barrier_for_shadow_map_generation(context);
  }
}

CRenderPass_ShadowMap_DirectionalLight::CRenderPass_ShadowMap_DirectionalLight() {}

CRenderPass_ShadowMap_DirectionalLight::~CRenderPass_ShadowMap_DirectionalLight() {}

rstl::auto_ptr< CShadowMaterialData > CRenderPass_ShadowMap_DirectionalLight::Render(
    CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext, const CLightSceneNode& light,
    const SDirectionalShadowMapData& data, const CCameraSceneNode& camera, const CSceneRenderQueryResult& nodes) const {
  const uint width = NShadowMap::get_texture_size(data.mResolution);
  const uint height = NShadowMap::get_texture_size(data.mResolution);
  const TTexture texture = CGraphicsUtil::BuildTextureArrayForRenderTarget(
      width, height, data.GetCascadeCount(), ETextureFormat(0x11), ETextureFilter(1), ETextureWrap(0));
  if (!texture) {
    return rstl::auto_ptr< CShadowMaterialData >();
  }
  return Render(context, texture, scene, renderContext, light, data, camera, nodes);
}

rstl::auto_ptr< CShadowMaterialData > CRenderPass_ShadowMap_DirectionalLight::Render(
    CGraphicsDeviceContext& context, const TTexture& texture, CScene& scene, CSceneRenderContext& renderContext,
    const CLightSceneNode& light, const SDirectionalShadowMapData& data, const CCameraSceneNode& camera,
    const CSceneRenderQueryResult& nodes) const {
  const uint cascadeCount = data.GetCascadeCount();
  TCascades cascades;
  SDirectionalLightView view;
  if (!BuildLightView(cascades, view, cascadeCount, light, data, camera, nodes)) {
    return rstl::auto_ptr< CShadowMaterialData >();
  }
  CGraphicsState state;
  state.SetDepthBias(data.mDepthBias);
  state.SetRasterControl(SRasterControlState(EDepthClipEnabled(0), data.mConservativeRaster));
  state.SetCullMode(ECullMode(data.mCullMode));
  state.SetColorMask(SColorMaskState::NoColorWrite(0xff));
  if (NRenderDebugDefaults::skShadowMap_Directional_AllowViewportMulticast) {
    if (!RenderAtOnce(cascades, view, state, context, texture, scene, renderContext, camera)) {
      return rstl::auto_ptr< CShadowMaterialData >();
    }
  } else {
    RenderOneByOne(cascades, cascadeCount, state, context, texture, scene, renderContext, camera);
  }
  context.ResetToSaneState(CResetToSaneStateFlags(0xff));

  CShadowMaterialData_DirectionalLight_ShadowMap* shadow =
      NEW CShadowMaterialData_DirectionalLight_ShadowMap(EMaterialDataId(0x5c));
  const uint count = cascades.size();
  SShadowMaterialData_DirectionalLight_ShadowMap& out = shadow->Data();
  out.mCascades.reserve(count);
  out.mTexture = texture;
  out.mSampler = CGraphicsUtil::BuildTextureSamplerOverride(*out.mTexture, NShadowMap::skSamplerParams);
  const CMatrix4f clipToMap = CGraphicsMath::BuildShadowMapViewportMatrix();
  const CTransform4f& gfxToRetro = CGraphicsMath::GetGfxToRetroSpaceTransform();
  const CTransform4f& retroToGfx = CGraphicsMath::GetRetroToGfxSpaceTransform();
  for (ulong i = 0; i != count; ++i) {
    const SCascade& cascade = cascades[i];
    const CTransform4f viewToLight = retroToGfx * cascade.mWorldToView * camera.GetCameraToWorld() * gfxToRetro;
    const CMatrix4f viewToClip = cascade.mViewToClip * viewToLight;
    SShadowMaterialData_DirectionalLight_ShadowMapCascade item;
    item.mRangeStart = cascade.mStart;
    item.mRangeEnd = cascade.mEnd;
    item.mProjection = cascade.mProjection;
    item.mViewToShadowMap = clipToMap * viewToClip;
    out.mCascades.push_back(item);
  }
  return rstl::auto_ptr< CShadowMaterialData >(shadow);
}
