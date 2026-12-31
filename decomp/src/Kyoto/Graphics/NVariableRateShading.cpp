#include "Kyoto/Graphics/NVariableRateShading.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/NFrameBufferUtil.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "rstl/new.hpp"

namespace NVariableRateShading {
// What is behind SData. The names of the fields are guesses.
class CVariableRateData {
public:
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer; // a quarter of the size, four samples a point
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mResolveFrameBuffer;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
};
CHECK_SIZEOF(CVariableRateData, 0x28);

// The states for the copies: color alone, depth alone and both.
class CCachedGfxState {
public:
  CCachedGfxState();
  ~CCachedGfxState();

  CGraphicsState mDefault;
  CGraphicsState mColor;
  CGraphicsState mDepth;
  CGraphicsState mColorAndDepth;
};

CCachedGfxState::CCachedGfxState() {
  mColor.SetCullMode(ECullMode(0));
  mColor.SetBlendMode(SBlendModeState(EBlendMode(0)));
  mColor.SetDepthMode(SDepthModeState(EDepthMode(1)));
  mColor.SetColorMask(SColorMaskState::FullColorWrite(0xff));
  mColor.SetScissorTest(SScissorTestState::Disabled());

  mDepth.SetCullMode(ECullMode(0));
  mDepth.SetBlendMode(SBlendModeState(EBlendMode(0)));
  mDepth.SetDepthMode(SDepthModeState(EDepthMode(3)));
  mDepth.SetColorMask(SColorMaskState::NoColorWrite(0xff));
  mDepth.SetScissorTest(SScissorTestState::Disabled());

  mColorAndDepth.SetCullMode(ECullMode(0));
  mColorAndDepth.SetBlendMode(SBlendModeState(EBlendMode(0)));
  mColorAndDepth.SetDepthMode(SDepthModeState(EDepthMode(3)));
  mColorAndDepth.SetColorMask(SColorMaskState::FullColorWrite(0xff));
  mColorAndDepth.SetScissorTest(SScissorTestState::Disabled());
}

CCachedGfxState::~CCachedGfxState() {}

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
typedef rstl::ncrc_ptr< CGraphicsFrameBufferToken > TFrameBuffer;

bool sEnabled;
static const CCachedGfxState sCopyStates;

CVariableRateData& internal_data(SData& data) { return *reinterpret_cast< CVariableRateData* >(data.mData); }

const CVariableRateData& get_internal_data(const SData& data) {
  return *reinterpret_cast< const CVariableRateData* >(data.mData);
}

bool is_initialized(const CVariableRateData& data) {
  return data.mFrameBuffer.get() != nullptr && data.mMaterial.get() != nullptr;
}

void init_vrs_material(CMaterialInstanceData& material, NMaterialVariableRateShading::EMode mode, const TTexture& color,
                       const TTexture& depth) {
  material.BindIntData(kMDI_SHID, mode);
  material.BindTextureData(NMaterialVariableRateShading::color_texture_id(), color);
  material.BindTextureData(NMaterialVariableRateShading::depth_texture_id(), depth);
}

void bind_target_copy_state(CGraphicsDeviceContext& context) {
  CGraphicsState state;
  state.SetCullMode(ECullMode(0));
  state.SetBlendMode(SBlendModeState(EBlendMode(0)));
  state.SetDepthMode(SDepthModeState(EDepthMode(3)));
  state.SetScissorTest(SScissorTestState::Disabled());
  context.BindState(state);
}

TTexture build_vrs_buffer_for_render_target(uint width, uint height, ETextureFormat format, EMultiSample multiSample,
                                            ETextureFilter filter, ETextureWrap wrap) {
  return CGraphicsUtil::BuildTexture(SBuildTextureParams(ETextureType(6), format, multiSample, width, height, 1, 0xff,
                                                         0x103, 0,
                                                         SBuildTextureSamplerParams::Simple(filter, wrap, kTB_None)));
}

bool get_is_enabled() { return sEnabled; }

void set_is_enabled(bool enabled) { sEnabled = enabled; }

uchar get_support_tier() { return 1; }

bool is_vrs_buffer(const CGraphicsFrameBufferToken& frameBuffer) { return frameBuffer.IsVrsBuffer(); }

CScopedShadingMode::CScopedShadingMode(CGraphicsDeviceContext& context, EShadingMode mode)
: mContext(&context)
, mPrevious(set_shading_mode(context, mode)) {}

EShadingMode set_shading_mode(CGraphicsDeviceContext& context, EShadingMode mode) {
  if (!sEnabled) {
    return kSM_Quarter;
  }
  const ESampleShading previous = context.GetSampleShading();
  switch (mode) {
  case kSM_Quarter:
    context.SetSampleShading(ESampleShading(1));
    break;
  case kSM_Full:
    context.SetSampleShading(ESampleShading(2));
    break;
  }
  return previous == ESampleShading(2) ? kSM_Full : kSM_Quarter;
}

CScopedShadingMode::~CScopedShadingMode() { set_shading_mode(*mContext, mPrevious); }

void init(SData& data) {
  CVariableRateData& own = *::new (static_cast< void* >(data.mData)) CVariableRateData();
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, NMaterialVariableRateShading::kM_ToFull)
      .AddTextureRaw(NMaterialVariableRateShading::color_texture_id(), TTexture())
      .AddTextureRaw(NMaterialVariableRateShading::depth_texture_id(), TTexture());
  own.mMaterial = builder.Finalize(NMaterialVariableRateShading::get_function_desc().mTypeId, TMaterialFlags());
  own.mResolveFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
}

void shutdown(SData& data) { internal_data(data).~CVariableRateData(); }

void init_for_frame(SData& data, CGraphicsDeviceContext& context, const TFrameBuffer& target, bool copy,
                    TFrameBuffer* out) {
  CVariableRateData& own = internal_data(data);
  const uint width = target->GetWidth();
  const uint height = target->GetHeight();
  const ETextureFormat colorFormat = target->GetColorAttachment(0)->GetFormat();
  const ETextureFormat depthFormat = target->GetDepthAttachment()->GetFormat();
  if (own.mFrameBuffer.get() == nullptr ||
      !NFrameBufferUtil::size_and_color_format_match_2D(*own.mFrameBuffer, colorFormat, width / 2, height / 2) ||
      !NFrameBufferUtil::size_and_depth_format_match_2D(*own.mFrameBuffer, depthFormat, width / 2, height / 2)) {
    own.mFrameBuffer.reset();
    const TTexture color =
        build_vrs_buffer_for_render_target(width / 2, height / 2, colorFormat, kMS_4, ETextureFilter(1), kTW_Wrap);
    const TTexture depth =
        build_vrs_buffer_for_render_target(width / 2, height / 2, depthFormat, kMS_4, ETextureFilter(1), kTW_Wrap);
    own.mFrameBuffer = static_cast< const TFrameBuffer& >(CGraphicsUtil::BuildFrameBufferFromTextures({color, depth}));
    own.mFrameBuffer->SetIsVrsBuffer(true);
  }
  set_msaa_grid_enabled(context, true);
  set_is_enabled(true);
  set_shading_mode(context, kSM_Quarter);
  if (copy) {
    full_to_vrs_buffer(data, context, target);
  }
  if (out != nullptr) {
    *out = own.mFrameBuffer;
  }
}

void set_msaa_grid_enabled(CGraphicsDeviceContext& context, bool enabled) {
  SRasterControlState::SetDefaultSamplePattern(EMultiSamplePattern(enabled));
  CGraphicsState state;
  state.SetRasterControl(SRasterControlState());
  context.BindState(state);
}

void full_to_vrs_buffer(SData& data, CGraphicsDeviceContext& context, const TFrameBuffer& source) {
  CVariableRateData& own = internal_data(data);
  context.InsertBarrier(kBT_WaitFor1);
  context.SetSampleShading(ESampleShading(1));
  init_vrs_material(*own.mMaterial, NMaterialVariableRateShading::kM_ToQuarter, source->GetColorAttachment(0),
                    source->GetDepthAttachment());
  bind_target_copy_state(context);
  const CScopedDepthRangeResetter depthRange(context, 0.0f, 1.0f);
  context.BindFrameBuffer(*own.mFrameBuffer);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *own.mMaterial);
}

void resolve_depth_full_res(SData& data, CGraphicsDeviceContext& context, TTexture* out) {
  CVariableRateData& own = internal_data(data);
  own.mResolveFrameBuffer->ReplaceAttachments(TTexture(), *out);
  context.BindState(sCopyStates.mDepth);
  vrs_to_buffer(data, context, own.mResolveFrameBuffer, NMaterialVariableRateShading::kM_DepthToFull);
  context.BindExplicitState(CGraphicsState());
  own.mResolveFrameBuffer->ClearAttachments();
}

void vrs_to_buffer(SData& data, CGraphicsDeviceContext& context, const TFrameBuffer& target,
                   NMaterialVariableRateShading::EMode mode) {
  CVariableRateData& own = internal_data(data);
  context.InsertBarrier(kBT_WaitFor1);
  init_vrs_material(*own.mMaterial, mode, own.mFrameBuffer->GetColorAttachment(0),
                    own.mFrameBuffer->GetDepthAttachment());
  const CScopedDepthRangeResetter depthRange(context, 0.0f, 1.0f);
  const ESampleShading shading = context.GetSampleShading();
  context.SetSampleShading(kSSh_Default);
  {
    const NRenderUtil::CScopedFrameBufferBinding binding(context, *target);
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *own.mMaterial);
  }
  context.SetSampleShading(shading);
}

void resolve_color_quarter_res(SData& data, CGraphicsDeviceContext& context, TTexture* out) {
  CVariableRateData& own = internal_data(data);
  own.mResolveFrameBuffer->ReplaceAttachments(*out, TTexture());
  context.BindState(sCopyStates.mColor);
  vrs_to_buffer(data, context, own.mResolveFrameBuffer, NMaterialVariableRateShading::kM_ColorToQuarter);
  context.BindExplicitState(CGraphicsState());
  own.mResolveFrameBuffer->ClearAttachments();
}

void finalize_for_frame(SData& data, CGraphicsDeviceContext& context, const TFrameBuffer* target) {
  if (target != nullptr) {
    context.InsertBarrier(kBT_WaitFor1);
    vrs_to_full_buffer(data, context, *target);
  }
  set_is_enabled(false);
  set_msaa_grid_enabled(context, false);
  context.SetSampleShading(kSSh_Default);
}

void vrs_to_full_buffer(SData& data, CGraphicsDeviceContext& context, const TFrameBuffer& target) {
  context.BindState(sCopyStates.mColorAndDepth);
  vrs_to_buffer(data, context, target, NMaterialVariableRateShading::kM_ToFull);
}

CVector2i get_effective_resolution(const CGraphicsFrameBufferToken& frameBuffer) {
  return CVector2i(frameBuffer.GetWidth() * 2, frameBuffer.GetHeight() * 2);
}

SData::SData() { init(*this); }

SData::~SData() { shutdown(*this); }

} // namespace NVariableRateShading
