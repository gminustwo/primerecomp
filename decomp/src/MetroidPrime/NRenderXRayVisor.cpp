#include "MetroidPrime/NRenderXRayVisor.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CBakedLightingFrameDataCache.hpp"
#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the bound state
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CXRayContextSceneNode.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Graphics/STonemapParams.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Materials/NMaterialXRay.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"

// Compiled elsewhere.
extern template const rstl::ncrc_ptr< CGraphicsFrameBufferToken >
CGraphicsUtil::BuildFrameBufferFromTexture<>(const rstl::ncrc_ptr< CGraphicsTextureToken >&);

using namespace NRenderDebugDefaults;

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
typedef TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > TTextureMaterial;

namespace {

const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
const CColor4f skStartColor(1.f, 0.58f, 1.f, 1.f); // replaced before anything is drawn

// Besides reading the depth; what the other two do isn't known.
const NSceneRenderContext::TFlags skRenderFlags(1 << NSceneRenderContext::kF_ReadsDepth | 1 << 9 | 1 << 10);
const EMaterialDataId skDepthTextureId = EMaterialDataId(2); // a guess

// The picture is bent along a grid.
const uint skGridColumns = 7;
const uint skGridRows = 6;
const uint skGridVertices = skGridColumns * skGridRows * 6;

struct SGridVertex {
  CVector3f mPosition;
  CVector2f mTexCoord;
};
CHECK_SIZEOF(SGridVertex, 0x14);

// Slow in the middle, the more the smaller the scale. From 0 to 1, and gives -1 to 1.
inline float Distort(float v, float scale) {
  const float centered = 2.f * (v - 0.5f);
  const float curved = (centered * (centered * centered) + 1.f) * 0.5f;
  return 2.f * (scale * v + (1.f - scale) * curved) - 1.f;
}

inline float ScaleTexCoord(float v, float scale) { return scale * (v - 0.5f) + 0.5f; }

inline uint ScaleSize(float size) { return rstl::max_val(uint(skXRayResolution * size), 1u); }

} // namespace

namespace NRenderXRayVisor {

// The names of the fields are guesses.
class CData : public IData {
public:
  CData(const STonemapParams& tonemap);
  ~CData() override;
  void InitializeXRayDistortionGeometry();

  CScalableRenderTargetTexture mColorTexture;
  CScalableRenderTargetTexture mDepthTexture;
  STonemapParams mTonemap;
  SGameCommandXRayState mState;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  rstl::single_ptr< CMaterialInstanceData > mUpscaleMaterial;
  rstl::single_ptr< CMaterialInstanceData > mCopyMaterial;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mGrid;
  float mGridScaleX; // that the grid was made for
  float mGridScaleY;
  NSceneRenderContext::TFlags mRenderFlags;
  CColor4f mParams0; // one by gamma, range compression, pass, one by exposure
  CColor4f mParams1; // the first color, base color amount
  CColor4f mParams2; // vignette's color, low depth
  CColor4f mParams3; // the last color, high depth
  CColor4f mParams4; // vignette's alpha, depth amount, vignette's exponent and width
  CColor4f mParams5; // blur in both directions, its samples, time
  CColor4f mParams6; // the middle color, where it is
  CColor4f mParams7; // the noise's opacity and speed
  float mBlurCoefficient;
  float mBlurSamples;
};
CHECK_SIZEOF(CData, 0x5f0);

void CData::InitializeXRayDistortionGeometry() {
  const float scaleX = skXRayViewportScaleX;
  const float scaleY = skXRayViewportScaleY;
  const float stepX = 1.f / float(skGridColumns);
  const float stepY = 1.f / float(skGridRows);
  mGridScaleX = scaleX;
  mGridScaleY = scaleY;

  rstl::auto_ptr< uchar > data(NEW uchar[skGridVertices * sizeof(SGridVertex)]);
  SGridVertex* vertices = reinterpret_cast< SGridVertex* >(data.get());
  uint count = 0;
  for (float y = 0.f; y < 1.f;) {
    const float top = Distort(1.f - y, scaleY);
    const float bottom = Distort((1.f - y) - stepY, scaleY);
    const float topV = 1.f - ScaleTexCoord(y, scaleY);
    y += stepY;
    const float bottomV = 1.f - ScaleTexCoord(y, scaleY);
    for (float x = 0.f; x < 1.f;) {
      const float left = Distort(x, scaleX);
      const float leftU = ScaleTexCoord(x, scaleX);
      x += stepX;
      const float right = Distort(x, scaleX);
      const float rightU = ScaleTexCoord(x, scaleX);

      const SGridVertex corners[] = {
          {CVector3f(left, top, 0.f), CVector2f(leftU, topV)},
          {CVector3f(left, bottom, 0.f), CVector2f(leftU, bottomV)},
          {CVector3f(right, top, 0.f), CVector2f(rightU, topV)},
          {CVector3f(left, bottom, 0.f), CVector2f(leftU, bottomV)},
          {CVector3f(right, bottom, 0.f), CVector2f(rightU, bottomV)},
          {CVector3f(right, top, 0.f), CVector2f(rightU, topV)},
      };
      for (const SGridVertex& corner : corners) {
        vertices[count++] = corner;
      }
    }
  }

  CGraphicsVertexComponentCollector components(2);
  components.Add(kVC_Position, kVDF_Float3);
  components.Add(kVC_TexCoord0, kVDF_Float2);
  components.Finalize();
  mGrid = CGraphicsUtil::BuildVertexBuffer(components.Components(), data, skGridVertices, sizeof(SGridVertex));
}

rstl::single_ptr< IData > create_render_data() {
  SLdrRenderLooseDataMP1 looseData;
  if (NRenderLooseDataMP1::load_render_data(looseData, *gpResourceFactory, *gpResourceStore)) {
    const SLdrXRayVisorLooseData& xray = looseData.mXRayVisorLooseData;
    const STonemapParams tonemap(xray.mExposure, xray.x4_, xray.x8_, xray.xc_, xray.x10_);
    return rstl::single_ptr< IData >(NEW CData(tonemap));
  }
  return rstl::single_ptr< IData >();
}

CData::CData(const STonemapParams& tonemap)
: mColorTexture(SScalableTextureDesc::RenderTarget()), mDepthTexture(SScalableTextureDesc::RenderTarget())
, mTonemap(tonemap)
, mUpscaleMaterial(NMaterialSimpleTexture::build_texture_sample_mod_color_untransformed_instance(TTexture(), skStartColor))
, mCopyMaterial(NMaterialSimpleTexture::build_texture_sample_mod_color_untransformed_instance(TTexture(), skStartColor))
, mGridScaleX(0.f), mGridScaleY(0.f), mRenderFlags(skRenderFlags), mParams0(skWhite)
, mParams1(skXRayColorR0, skXRayColorG0, skXRayColorB0, skXRayBaseColorAmount)
, mParams2(skXRayVignetteR, skXRayVignetteG, skXRayVignetteB, skXRayDepthLow / skXRayUIConst)
, mParams3(skXRayColorR1, skXRayColorG1, skXRayColorB1, skXRayDepthHigh / skXRayUIConst)
, mParams4(skXRayVignetteA, skXRayDepthAmount, skXRayVignetteExponent, skXRayVignetteWidth), mParams5(skWhite)
, mParams6(skXRayColorR05, skXRayColorG05, skXRayColorB05, skXRayColorMidPoint)
, mParams7(skXRayNoiseOpacity, skXRayNoiseSpeed, 0.f, 0.f), mBlurCoefficient(skXRayBlurCoeff)
, mBlurSamples(skXRayBlurTaps) {
  InitializeXRayDistortionGeometry();

  CMaterialInstanceDataBuilder builder;
  builder.AddTextureRaw(NMaterialXRay::get_screen_texture_id(), TTexture())
      .AddTextureRaw(skDepthTextureId, TTexture(),
                     STextureUsageInfo(0, ETextureFilter(0), kTW_Wrap, kTW_Wrap, kTW_Wrap, kTB_None))
      .AddColor(NMaterialXRay::get_params0_id(), mParams0)
      .AddColor(NMaterialXRay::get_params1_id(), mParams1)
      .AddColor(NMaterialXRay::get_params2_id(), mParams2)
      .AddColor(NMaterialXRay::get_params3_id(), mParams3)
      .AddColor(NMaterialXRay::get_params4_id(), mParams4)
      .AddColor(NMaterialXRay::get_params5_id(), mParams5)
      .AddColor(NMaterialXRay::get_params6_id(), mParams6)
      .AddColor(NMaterialXRay::get_params7_id(), mParams7);
  mMaterial = builder.Finalize(NMaterialXRay::get_function_desc().mTypeId, TMaterialFlags());
}

CData::~CData() {}

rstl::ncrc_ptr< CGraphicsFrameBufferToken > init_frame(const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target,
                                                       const SGameCommandXRayState& state,
                                                       NBakedLighting::CBakedLightingFrameDataCache& bakedLighting,
                                                       IData& renderData) {
  CData& data = static_cast< CData& >(renderData);
  bakedLighting.GetManager()->SetModulationColorOverride(
      CColor4f(skXRayShadowMod, skXRayShadowMod, skXRayShadowMod, 1.f));
  if (data.mGridScaleX != skXRayViewportScaleX || data.mGridScaleY != skXRayViewportScaleY) {
    data.InitializeXRayDistortionGeometry();
  }
  data.mState = state;

  const ETextureFormat colorFormat = target->GetColorAttachment(0)->GetFormat();
  const ETextureFormat depthFormat = target->GetDepthAttachment()->GetFormat();
  if (!data.mFrameBuffer) {
    const SScalableTextureDim maximum(ScaleSize(1600.f), ScaleSize(900.f), 1, 1);
    data.mColorTexture.InitializeMaximumTexture(maximum, colorFormat);
    data.mDepthTexture.InitializeMaximumTexture(maximum, depthFormat);
    data.mFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
  }
  const uint width = ScaleSize(uint(target->GetWidth()));
  const uint height = ScaleSize(uint(target->GetHeight()));
  {
    TTexture color;
    TTexture depth;
    const SScalableTextureDim size(width, height, 1, 1);
    data.mColorTexture.InitializeScaledTexture(size, &color);
    data.mDepthTexture.InitializeScaledTexture(size, &depth);
    data.mFrameBuffer->ReplaceAttachments(color, depth);
  }

  const float blur = CMath::FastMax(data.mState.mAmount * 0.5f * data.mBlurCoefficient, 0.001f);
  data.mParams5 = CColor4f(data.mState.x4_ * 0.25f * blur, data.mState.x8_ * 0.25f * blur, data.mBlurSamples,
                           data.mState.mTime);
  data.mMaterial->BindColorData(NMaterialXRay::get_params5_id(), data.mParams5);
  return data.mFrameBuffer;
}

void init_render_context(CSceneRenderContext& renderContext, const IData& data) {
  NSceneRenderContext::TFlags& flags = renderContext.mBins.Flags();
  flags = NSceneRenderContext::TFlags(flags.GetBits() | static_cast< const CData& >(data).mRenderFlags.GetBits());
}

// The average of the rooms'.
[[gnu::always_inline]] static inline void AccumulateXRay(const CScene& scene, float& backgroundGamma, float& depthHigh,
                                                         float& depthLow, float& shadowMod) {
  uint count = 0;
  if (const auto* nodes = scene.GetContextNodes(CXRayContextSceneNode::kListId)) {
    for (const CContextSceneNode* node = nodes->first(); node != nullptr; node = nodes->next(*node)) {
      const SXRayData& data = static_cast< const CXRayContextSceneNode* >(node)->GetXRayData();
      backgroundGamma += data.mBackgroundGamma;
      depthHigh += data.mDepthHigh;
      depthLow += data.mDepthLow;
      shadowMod += data.mShadowMod;
      ++count;
    }
  }
  if (count != 0) {
    backgroundGamma /= float(count);
    depthHigh /= float(count);
    depthLow /= float(count);
    shadowMod /= float(count);
  } else {
    backgroundGamma = skXRayBackgroundGamma;
    depthLow = skXRayDepthLow / skXRayUIConst;
    depthHigh = skXRayDepthHigh / skXRayUIConst;
    shadowMod = skXRayShadowMod;
  }
}

void accumulate_xray_from_scene_nodes(const CScene& scene, float& backgroundGamma, float& depthHigh, float& depthLow,
                                      float& shadowMod) {
  AccumulateXRay(scene, backgroundGamma, depthHigh, depthLow, shadowMod);
}

// What was drawn so far, for the shader to read.
[[gnu::always_inline]] static inline TTexture CopyFrameBuffer(CGraphicsDeviceContext& context,
                                                              CGraphicsFrameBufferToken& frameBuffer,
                                                              CMaterialInstanceData& copyMaterial) {
  const TTexture color = frameBuffer.GetColorAttachment(0);
  const ETextureFormat format = color->GetFormat();
  const uint width = uint(float(color->GetWidth()) + 0.5f);
  const uint height = uint(float(color->GetHeight()) + 0.5f);
  const STextureUsageInfo usage(0, ETextureFilter(1), kTW_Wrap, kTW_Wrap, kTW_Wrap, kTB_None);
  TTexture copy;
  copy = NRenderTargets::alloc_target_texture_2D(NRenderTargets::SAllocRequest(
      NRenderTargets::SAllocDim::FullResolution(1), NRenderTargets::SAllocDim(width, height, 1), format,
      ETextureFilter(1), NRenderTargets::kAR_0));
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken > target = CGraphicsUtil::BuildFrameBufferFromTexture(copy);
  const TTextureMaterial textureData(skUnknownMaterialId, TMaterialFlags(),
                                     NMaterialSimpleTexture::get_texture_sample_data_id(), color, usage);
  copyMaterial.BindColorData(NMaterialSimpleTexture::get_color_sample_data_id(), skWhite);
  const CMaterialInstance material({&textureData, &copyMaterial});

  {
    const CGraphicsState previous = context.GetBoundState();
    CGraphicsTransformCache& transforms = context.TransformCache();
    const CGraphicsTransformCache previousTransforms = transforms;
    CRender2D::BindState(context, kBM_Opaque);
    CRender2D::SetupTransforms(transforms);
    context.InsertBarrier(kBT_WaitFor1);
    context.BindFrameBuffer(*target);
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, material);
    context.InsertBarrier(kBT_WaitFor1);
    transforms = previousTransforms;
    context.BindState(previous);
    context.BindFrameBuffer(frameBuffer);
  }
  return target->GetColorAttachment(0);
}

void render_xray_effect(const CScene& scene, NBakedLighting::CBakedLightingFrameDataCache& bakedLighting,
                        CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext, IData& renderData,
                        EXRayPass pass) {
  CData& data = static_cast< CData& >(renderData);
  const TTexture screen = CopyFrameBuffer(context, *context.GetBoundFrameBuffer(), *data.mCopyMaterial);

  float backgroundGamma = 0.f;
  float depthHigh = 0.f;
  float depthLow = 0.f;
  float shadowMod = 0.f;
  AccumulateXRay(scene, backgroundGamma, depthHigh, depthLow, shadowMod);

  data.mParams0 = CColor4f(1.f / backgroundGamma, skXRayBackgroundRangeCompress, float(int(pass)),
                           FastReciprocalF(renderContext.mTonemapParams.GetExposure(kEU_Auto)));
  data.mMaterial->BindTextureData(NMaterialXRay::get_screen_texture_id(), screen);
  data.mMaterial->BindTextureData(skDepthTextureId, renderContext.mBuffers.x30_);
  data.mMaterial->BindColorData(NMaterialXRay::get_params0_id(), data.mParams0);
  data.mParams2 = CColor4f(skXRayVignetteR, skXRayVignetteG, skXRayVignetteB, depthLow);
  data.mMaterial->BindColorData(NMaterialXRay::get_params2_id(), data.mParams2);
  data.mParams3 = CColor4f(skXRayColorR1, skXRayColorG1, skXRayColorB1, depthHigh);
  data.mMaterial->BindColorData(NMaterialXRay::get_params3_id(), data.mParams3);
  bakedLighting.GetManager()->SetModulationColorOverride(CColor4f(shadowMod, shadowMod, shadowMod, 1.f));

  {
    CGraphicsState state;
    const CGraphicsState previous = context.GetBoundState();
    const SBlendModeState blendMode(kBM_Opaque);
    const SDepthModeState depthMode(kDM_Always);
    CGraphicsTransformCache& transforms = context.TransformCache();
    const CGraphicsTransformCache previousTransforms = transforms;
    state.SetBlendMode(blendMode);
    state.SetDepthMode(depthMode);
    state.SetCullMode(kCM_None);
    context.BindState(state);
    transforms.BindModelToWorld(CTransform4f::skIdentity);
    transforms.BindRetroViewToWorld(CTransform4f::skIdentity);
    transforms.BindProjectionState(SProjectionState::BuildNormalizedOrthographic());
    CMaterialExec::DrawMesh(context, *data.mGrid, *data.mMaterial, EPrimitive(3), 0, skGridVertices,
                            kMT_Invalid);
    transforms = previousTransforms;
    context.BindState(previous);
  }
  data.mMaterial->BindTextureData(NMaterialXRay::get_screen_texture_id(), TTexture());
  data.mMaterial->BindTextureData(skDepthTextureId, TTexture());
}

void xray_blend_upscale(CGraphicsDeviceContext& context, IData& renderData) {
  CData& data = static_cast< CData& >(renderData);
  const CGraphicsState previous = context.GetBoundState();
  CGraphicsTransformCache& transforms = context.TransformCache();
  const CGraphicsTransformCache previousTransforms = transforms;
  CRender2D::BindState(context, kBM_Opaque);
  CRender2D::SetupTransforms(transforms);
  context.InsertBarrier(kBT_WaitFor1);
  {
    const STextureUsageInfo usage(0, ETextureFilter(1), kTW_Wrap, kTW_Wrap, kTW_Wrap, kTB_None);
    const TTextureMaterial textureData(skUnknownMaterialId, TMaterialFlags(),
                                       NMaterialSimpleTexture::get_texture_sample_data_id(),
                                       data.mColorTexture.GetLastTexture(), usage);
    data.mUpscaleMaterial->BindColorData(NMaterialSimpleTexture::get_color_sample_data_id(), skWhite);
    const CMaterialInstance material({&textureData, data.mUpscaleMaterial.get()});
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, material);
    context.InsertBarrier(kBT_WaitFor1);
    transforms = previousTransforms;
    context.BindState(previous);
  }
}

bool load_xray_material_state(CMaterialInstance& instance) {
  typedef TToken< NMaterialInstance::CMaterialInstanceResource > TMaterialToken;
  SLdrRenderLooseDataMP1 looseData;
  if (NRenderLooseDataMP1::load_render_data(looseData, *gpResourceFactoryImpl, *gpResourceStore)) {
    const rstl::optional_object< CToken > token(gpResourceStore->GetObj(
        NMaterialInstanceFormat::build_tag(looseData.mXRayModelMaterialData.x0_, CObjectId::Invalid())));
    if (token.valid()) {
      const rstl::single_ptr< TMaterialToken > locked(NEW TMaterialToken(*token));
      locked->Lock();
      TMaterialToken use(*locked);
      const NMaterialInstance::CMaterialInstanceResource* material = use.GetT();
      if (material->IsLoadedAndReady()) {
        instance.Append(material->GetData());
        return true;
      }
    }
  }
  return false;
}

void end_frame(NBakedLighting::CBakedLightingFrameDataCache& bakedLighting) {
  bakedLighting.GetManager()->SetModulationColorOverride(rstl::optional_object< CColor4f >());
}

float get_distance_faded_xray_opacity(const CVector3f& position, const CVector3f& camera, float fadeStart,
                                      float fadeEnd) {
  const float distance = (position - camera).Magnitude();
  const float faded = CMath::FastMax(0.f, (distance - fadeStart) / (fadeEnd - fadeStart));
  return skXRayModelAlpha * CMath::FastFSel(faded - 1.f, 0.f, 1.f - faded);
}

void queue_model_render_xray_distance_faded(CModelSceneNodeProxyMP1& proxy, CGameRenderCommandState& state,
                                            const CColor4f& color, const CGameCamera& camera, float fadeStart,
                                            float fadeEnd) {
  const float opacity = get_distance_faded_xray_opacity(proxy.GetTransform().GetTranslation(), camera.GetPlacement().mTranslation,
                                                        fadeStart, fadeEnd);
  if (opacity > 0.f) {
    proxy.QueueRenderXRay(state, CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), opacity));
  }
}

void queue_skinned_model_render_xray_distance_faded(CSkinnedModelSceneNodeProxyMP1& proxy,
                                                    CGameRenderCommandState& state, const CColor4f& color,
                                                    const CGameCamera& camera, float fadeStart, float fadeEnd) {
  const float opacity = get_distance_faded_xray_opacity(proxy.GetTransform().GetTranslation(), camera.GetPlacement().mTranslation,
                                                        fadeStart, fadeEnd);
  if (opacity > 0.f) {
    proxy.QueueRenderXRay(state, CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), opacity));
  }
}

} // namespace NRenderXRayVisor
