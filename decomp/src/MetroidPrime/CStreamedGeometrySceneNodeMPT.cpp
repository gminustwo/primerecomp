#include "MetroidPrime/CStreamedGeometrySceneNodeMPT.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the bound state
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/Materials/NMaterialBlurFilter.hpp"
#include "MetroidPrime/Materials/NMaterialDamageTint.hpp"
#include "MetroidPrime/Materials/NMaterialInterference.hpp"
#include "MetroidPrime/Materials/NMaterialPlayerDeath.hpp"

#include "libm.h"

// Compiled elsewhere.
extern template const rstl::ncrc_ptr< CGraphicsFrameBufferToken >
CGraphicsUtil::BuildFrameBufferFromTexture<>(const rstl::ncrc_ptr< CGraphicsTextureToken >&);

using namespace NCustomRender;

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
typedef TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > TTextureMaterial;
typedef TMaterialInstanceData_TypedSingle< CMaterialColorData > TColorMaterial;

// The bars and clouds over the visor. The names of the fields are guesses.
class CVisorInterferenceMaterialInstanceData : public CMaterialInstanceData_NullImplementation {
public:
  CVisorInterferenceMaterialInstanceData(const TTexture& screen, STextureUsageInfo screenUsage, const CObjectTag& bars,
                                         const CObjectTag& clouds, const CColor4f& params1, const CColor4f& params2,
                                         const CColor4f& params3, const CColor4f& params4);
  ~CVisorInterferenceMaterialInstanceData() override {}
  bool IsReady() const override { return true; }
  const CMaterialTextureData* GetTextureData(EMaterialDataId id) const override;
  const CColor4f* GetColor(EMaterialDataId id) const override;

private:
  CMaterialTextureRawData mScreen;
  CMaterialTextureTokenData mBars;
  CMaterialTextureTokenData mClouds;
  CColor4f mParams1;
  CColor4f mParams2;
  CColor4f mParams3;
  CColor4f mParams4;
};
CHECK_SIZEOF(CVisorInterferenceMaterialInstanceData, 0x158);

// Where a picture of a flip book is: the picture's row and height, its column and width.
CColor4f calculate_flip_coordinates(float rate, float time, uint rows, uint columns, uint total) {
  const uint picture = uint(rate * time) % total;
  const float height = 1.f / float(rows);
  const float width = 1.f / float(columns);
  return CColor4f(height * float(picture % rows), height, width * float(picture / rows), width);
}

namespace {

const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

// Slow at both ends.
inline float DeathCurve(float t, float exponent) {
  return powf(1.f - (cosf(t * 3.1415927f) * 0.5f + 0.5f), exponent);
}

} // namespace

CStreamedGeometrySceneNodeMPT::CStreamedGeometrySceneNodeMPT(
    TNodeId id, const CStreamedGeometrySceneNodeCreateData& createData,
    const rstl::ncrc_ptr< CStreamedGeometrySceneNodeMPTData >& data)
: CStreamedGeometrySceneNode(id, createData, data), xb0_(false) {}

CStreamedGeometrySceneNodeMPT::~CStreamedGeometrySceneNodeMPT() {}

void CStreamedGeometrySceneNodeMPT::RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                                            CSceneRenderContext& renderContext,
                                                            const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr) {
    return;
  }
  RebuildVertexBuffer(context);
  if (data->GetId() == kSGC_Priority) {
    RenderNormal(context, renderContext, static_cast< const CStreamedGeometryPriorityRenderCommandMPT& >(*data));
  }
}

void CStreamedGeometrySceneNodeMPT::RenderNormal(CGraphicsDeviceContext& context,
                                                 const CSceneRenderContext& renderContext,
                                                 const CStreamedGeometryPriorityRenderCommandMPT& command) const {
  if (command.x26_) {
    return;
  }
  const TTexture texture = command.mUseFrameBufferTexture ? mFrameBufferTexture : TTexture();
  rstl::single_ptr< CMaterialInstanceData > damageTint;
  if (command.mUseDamageTint) {
    const CColor4f color = GetCmdDrawRequest(command).mTextureModColor;
    CMaterialInstanceDataBuilder builder;
    builder.AddInt(NMaterialDamageTint::get_mode_id(), 0).AddColor(NMaterialDamageTint::get_params_id(), color);
    damageTint = builder.Finalize(NMaterialDamageTint::get_function_desc().mTypeId, TMaterialFlags());
  }
  CMaterialInstance material;
  if (damageTint.get() != nullptr) {
    material.Append(damageTint.get());
  }
  HandleDrawRequest(context, GetCmdDrawRequest(command), texture, material.HasParts() ? &material : nullptr);
}

void CStreamedGeometrySceneNodeMPT::RenderPrioritySortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                                               const CSceneRenderContext& renderContext,
                                                               const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr) {
    return;
  }
  RebuildVertexBuffer(context);
  switch (data->GetId()) {
  case kSGC_Priority:
    RenderNormal(context, renderContext, static_cast< const CStreamedGeometryPriorityRenderCommandMPT& >(*data));
    break;
  case kSGC_BlurFrame:
    RenderFullScreenEffect(context, renderContext,
                           static_cast< const CStreamedGeometryBlurFrameRenderCommandMPT& >(*data));
    break;
  case kSGC_FrameCapture:
    switch (static_cast< const CStreamedGeometryFrameCaptureRenderCommandMPT* >(data)->mType) {
    case CStreamedGeometryFrameCaptureRenderCommandMPT::kCCT_Capture:
      mFrameBufferTexture = CopyFrameBuffer(context, 1.f, NRenderTargets::kAR_1);
      break;
    case CStreamedGeometryFrameCaptureRenderCommandMPT::kCCT_Release:
      if (mFrameBufferTexture) {
        mFrameBufferTexture = TTexture();
      }
      break;
    }
    break;
  case kSGC_Interference:
    RenderInterference(context, renderContext,
                       static_cast< const CStreamedGeometryInterferenceRenderCommandMPT& >(*data));
    break;
  case kSGC_PlayerDeath:
    RenderPlayerDeath(context, renderContext,
                      static_cast< const CStreamedGeometryPlayerDeathRenderCommandMPT& >(*data));
    break;
  }
}

TTexture CStreamedGeometrySceneNodeMPT::CopyFrameBuffer(CGraphicsDeviceContext& context, float scale,
                                                        NRenderTargets::EAllocResidence residence) const {
  CGraphicsFrameBufferToken& frameBuffer = *context.GetBoundFrameBuffer();
  const TTexture color = frameBuffer.GetColorAttachment(0);
  const ETextureFormat format = color->GetFormat();
  const uint width = uint(float(color->GetWidth()) * scale + 0.5f);
  const uint height = uint(float(color->GetHeight()) * scale + 0.5f);
  const STextureUsageInfo usage(0, ETextureFilter(1), kTW_Wrap, kTW_Wrap, kTW_Wrap, kTB_None);
  TTexture copy;
  copy = NRenderTargets::alloc_target_texture_2D(
      NRenderTargets::SAllocRequest(NRenderTargets::SAllocDim::FullResolution(1),
                                    NRenderTargets::SAllocDim(width, height, 1), format, ETextureFilter(1), residence));
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken > target = CGraphicsUtil::BuildFrameBufferFromTexture(copy);
  const TTextureMaterial textureData(skUnknownMaterialId, TMaterialFlags(),
                                     NMaterialSimpleTexture::get_texture_sample_data_id(), color, usage);
  const TColorMaterial colorData(skUnknownMaterialId, TMaterialFlags(),
                                 NMaterialSimpleTexture::get_color_sample_data_id(), skWhite);
  const CMaterialInstance material({&textureData, &colorData, mUntransformedTextureMaterial.get()});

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

void CStreamedGeometrySceneNodeMPT::RenderFullScreenEffect(
    CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const CStreamedGeometryBlurFrameRenderCommandMPT& command) const {
  RenderBlur(context, renderContext, command);
}

void CStreamedGeometrySceneNodeMPT::RenderInterference(
    CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const CStreamedGeometryInterferenceRenderCommandMPT& command) const {
  using namespace NRenderDebugDefaults;
  if (!skInterferenceEnable) {
    return;
  }
  TTexture screen = mFrameBufferTexture;
  if (command.mMode == CStreamedGeometryInterferenceRenderCommandMPT::kRM_FullScreen || !mFrameBufferTexture) {
    screen = CopyFrameBuffer(context, 0.4f, NRenderTargets::kAR_0);
  }

  CGraphicsState state;
  const CGraphicsState previous = context.GetBoundState();
  const SBlendModeState blend(kBM_Opaque);
  const SDepthModeState depth(kDM_Always);
  CGraphicsTransformCache& transforms = context.TransformCache();
  const CGraphicsTransformCache previousTransforms = transforms;
  state.SetBlendMode(blend);
  state.SetDepthMode(depth);
  state.SetCullMode(kCM_None);
  context.BindState(state);
  transforms.BindModelToWorld(CTransform4f::skIdentity);
  transforms.BindRetroViewToWorld(CTransform4f::skIdentity);
  transforms.BindProjectionState(SProjectionState::BuildNormalizedOrthographic());

  const float strength = command.mStrength;
  const float blockSize = CGraphicsServerDevice::GetHardwareMode() == NHardwareContext::kM_Console
                              ? skInterferenceBlockSizeFull
                              : skInterferenceBlockSizeHeld;
  const CColor4f params1(blockSize, strength * skInterferenceBarsOpacity * skInterferenceFadeSpeedBars,
                         strength * skInterferenceCloudsOpacity * skInterferenceFadeSpeedClouds, 0.f);
  const CColor4f params2(command.mNormalizedRandom * 511.f,
                         CMath::Clamp(0.f, strength * (1.f - skInterferenceSaturate) + 0.f, 1.f),
                         skInterferenceScanlineWidth, skInterferenceScanlineSpacing);
  const STextureUsageInfo usage(0, ETextureFilter(0), kTW_Wrap, kTB_None);
  const CColor4f params3 =
      calculate_flip_coordinates(skInterferenceFlipbookBarsFreq * 60.f, command.mTime, skInterferenceFlipbookBarsRows,
                                 skInterferenceFlipbookBarsCols, skInterferenceFlipbookBarsTotal);
  const CColor4f params4 =
      calculate_flip_coordinates(skInterferenceFlipbookCloudsFreq * 60.f, command.mTime, skInterferenceFlipbookCloudsRows,
                                 skInterferenceFlipbookCloudsCols, skInterferenceFlipbookCloudsTotal);
  const CVisorInterferenceMaterialInstanceData material(screen, usage, command.mBarTexture, command.mCloudTexture,
                                                        params1, params2, params3, params4);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, material);
  transforms = previousTransforms;
  context.BindState(previous);
  if (command.mMode == CStreamedGeometryInterferenceRenderCommandMPT::kRM_PauseScreen) {
    mFrameBufferTexture = CopyFrameBuffer(context, 1.f, NRenderTargets::kAR_1);
  }
}

void CStreamedGeometrySceneNodeMPT::RenderPlayerDeath(
    CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const CStreamedGeometryPlayerDeathRenderCommandMPT& command) const {
  using namespace NRenderDebugDefaults;
  const float exponent = skPlayerDeathTimeCurve;
  const float alpha = DeathCurve(command.mStrength, exponent);
  const float testAlpha = DeathCurve(skPlayerDeathTestAlpha, exponent);
  const CColor4f params0(skPlayerDeathTestAlpha >= 0.f ? testAlpha : alpha, skPlayerDeathVTime,
                         skPlayerDeathCircleMin, skPlayerDeathHTime);
  const CColor4f params1(skPlayerDeathGlowBand, skPlayerDeathGlowFalloff, 0.f, 0.f);
  rstl::single_ptr< CMaterialInstanceData > material;
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddColor(NMaterialPlayerDeath::get_params0_id(), params0)
        .AddColor(NMaterialPlayerDeath::get_params1_id(), params1);
    material = builder.Finalize(NMaterialPlayerDeath::get_function_desc().mTypeId, TMaterialFlags());
  }

  CGraphicsState state;
  const CGraphicsState previous = context.GetBoundState();
  const SBlendModeState blend(kBM_Alpha);
  const SDepthModeState depth(kDM_Always);
  CGraphicsTransformCache& transforms = context.TransformCache();
  const CGraphicsTransformCache previousTransforms = transforms;
  state.SetBlendMode(blend);
  state.SetDepthMode(depth);
  state.SetCullMode(kCM_None);
  context.BindState(state);
  transforms.BindModelToWorld(CTransform4f::skIdentity);
  transforms.BindRetroViewToWorld(CTransform4f::skIdentity);
  transforms.BindProjectionState(SProjectionState::BuildNormalizedOrthographic());
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, *material);
  transforms = previousTransforms;
  context.BindState(previous);
}

const SStreamedGeometryDrawRequest&
CStreamedGeometrySceneNodeMPT::GetCmdDrawRequest(const CStreamedGeometryPriorityRenderCommandMPT& command) const {
  return mDrawRequests[command.mRequest];
}

void CStreamedGeometrySceneNodeMPT::HandleExternalRequest(CGraphicsDeviceContext& context,
                                                          const SStreamedGeometryDrawRequest& request,
                                                          const CMaterialInstance* material) const {
  RebuildVertexBuffer(context);
  HandleDrawRequest(context, request, TTexture(), material);
}

void CStreamedGeometrySceneNodeMPT::RenderBlur(CGraphicsDeviceContext& context,
                                               const CSceneRenderContext& renderContext,
                                               const CStreamedGeometryBlurFrameRenderCommandMPT& command) const {
  const float amount = command.mAmount * 0.5f;
  CGraphicsFrameBufferToken& frameBuffer = *context.GetBoundFrameBuffer();
  TTexture half;
  const NRenderTargets::SAllocRequest request(
      NRenderTargets::SAllocDim::QuarterResolution(1),
      NRenderTargets::SAllocDim(uint(frameBuffer.GetWidth()) >> 1, uint(frameBuffer.GetHeight()) >> 1, 1),
      frameBuffer.GetColorAttachment(0)->GetFormat(), ETextureFilter(1), NRenderTargets::kAR_0);
  half = NRenderTargets::alloc_target_texture_2D(request);
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken > target = CGraphicsUtil::BuildFrameBufferFromTexture(half);

  CGraphicsState state = CGraphicsState::BuildAllSetDefault();
  const CGraphicsState previous = context.GetBoundState();
  CGraphicsTransformCache& transforms = context.TransformCache();
  const CGraphicsTransformCache previousTransforms = transforms;
  state.SetCullMode(kCM_None);
  state.SetBlendMode(kBM_Opaque);
  state.SetDepthMode(kDM_Always);
  context.BindState(state);
  transforms.BindModelToWorld(CTransform4f::skIdentity);
  transforms.BindRetroViewToWorld(CTransform4f::skIdentity);
  transforms.BindProjectionState(SProjectionState::BuildNormalizedOrthographic());

  // Smaller and blurred, then back over the whole picture.
  context.BindFrameBuffer(*target);
  const float width = float(uint(frameBuffer.GetWidth()));
  const float height = float(uint(frameBuffer.GetHeight()));
  rstl::single_ptr< CMaterialInstanceData > blur;
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddTextureRaw(NMaterialBlurFilter::get_screen_texture_id(), frameBuffer.GetColorAttachment(0))
        .AddColor(NMaterialBlurFilter::get_params0_id(), CColor4f(amount / width, amount / height, 0.f, 0.f));
    blur = builder.Finalize(NMaterialBlurFilter::get_function_desc().mTypeId, TMaterialFlags());
  }
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *blur);
  context.InsertBarrier(kBT_WaitFor1);
  context.BindFrameBuffer(frameBuffer);
  {
    const STextureUsageInfo usage(0, ETextureFilter(1), kTW_Wrap, kTW_Wrap, kTW_Wrap, kTB_None);
    const TTextureMaterial textureData(skUnknownMaterialId, TMaterialFlags(),
                                       NMaterialSimpleTexture::get_texture_sample_data_id(),
                                       target->GetColorAttachment(0), usage);
    const TColorMaterial colorData(skUnknownMaterialId, TMaterialFlags(),
                                   NMaterialSimpleTexture::get_color_sample_data_id(), skWhite);
    const CMaterialInstance material({&textureData, &colorData, mUntransformedTextureMaterial.get()});
    state.SetBlendMode(kBM_Opaque);
    context.BindState(state);
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, material);
  }
  transforms = previousTransforms;
  context.BindState(previous);
}

CVisorInterferenceMaterialInstanceData::CVisorInterferenceMaterialInstanceData(
    const TTexture& screen, STextureUsageInfo screenUsage, const CObjectTag& bars, const CObjectTag& clouds,
    const CColor4f& params1, const CColor4f& params2, const CColor4f& params3, const CColor4f& params4)
: CMaterialInstanceData_NullImplementation(NMaterialInterference::get_function_desc().mTypeId, TMaterialFlags())
, mScreen(NMaterialInterference::get_screen_texture_id(), screen, screenUsage)
, mBars(NMaterialInterference::get_bars_texture_id(),
        TCachedToken< CGraphicsTextureToken >(gpResourceStore->GetObj(bars)))
, mClouds(NMaterialInterference::get_clouds_texture_id(),
          TCachedToken< CGraphicsTextureToken >(gpResourceStore->GetObj(clouds)))
, mParams1(params1)
, mParams2(params2)
, mParams3(params3)
, mParams4(params4) {
  TMaterialDataMask mask;
  mask.Set(NMaterialInterference::get_screen_texture_id());
  mask.Set(NMaterialInterference::get_bars_texture_id());
  mask.Set(NMaterialInterference::get_clouds_texture_id());
  mask.Set(NMaterialInterference::get_params1_id());
  mask.Set(NMaterialInterference::get_params2_id());
  mask.Set(NMaterialInterference::get_params3_id());
  mask.Set(NMaterialInterference::get_params4_id());
  mDataMask.Add(mask);
}

const CMaterialTextureData* CVisorInterferenceMaterialInstanceData::GetTextureData(EMaterialDataId id) const {
  if (mScreen.GetId() == id) {
    return &mScreen;
  }
  if (mBars.GetId() == id) {
    return &mBars;
  }
  return mClouds.GetId() == id ? &mClouds : nullptr;
}

const CColor4f* CVisorInterferenceMaterialInstanceData::GetColor(EMaterialDataId id) const {
  if (id == NMaterialInterference::get_params1_id()) {
    return &mParams1;
  }
  if (id == NMaterialInterference::get_params2_id()) {
    return &mParams2;
  }
  if (id == NMaterialInterference::get_params3_id()) {
    return &mParams3;
  }
  return id == NMaterialInterference::get_params4_id() ? &mParams4 : nullptr;
}
