#include "Kyoto/Graphics/CRenderPass_Bloom.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Materials/NMaterialBloom.hpp"
#include "Kyoto/Materials/NMaterialBlur.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/algorithm.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
typedef rstl::ncrc_ptr< CGraphicsFrameBufferToken > TFrameBuffer;

static const uint skMaxWidth = 1600;
static const uint skMaxHeight = 900;

CRenderPass_Bloom::SBloomTarget::SBloomTarget() : mTexture(SScalableTextureDesc::RenderTarget()) {}

CRenderPass_Bloom::SBloomTarget::~SBloomTarget() {}

CRenderPass_Bloom::CRenderPass_Bloom()
: mBrightPass(NMaterialBloom::build_bloom_bright_pass_instance(TTexture(), CVector4f::skZeroVector))
, mReduceBy16(NMaterialBloom::build_bloom_reduce_by_16_instance(TTexture(), CVector4f::skZeroVector))
, mReduceBy16AndBrightPass(NMaterialBloom::build_bloom_reduce_by_16_and_bright_pass_instance(
      TTexture(), CVector4f::skZeroVector, CVector4f::skZeroVector))
, mReduceBy4Blur(NMaterialBloom::build_bloom_reduce_by_4_blur_instance(TTexture(), CVector4f::skZeroVector))
, mReduceBy4BlurAndBrightPass(NMaterialBloom::build_bloom_reduce_by_4_blur_and_bright_pass_instance(
      TTexture(), CVector4f::skZeroVector, CVector4f::skZeroVector))
, mUpscaleBy4Blur(NMaterialBloom::build_bloom_upscale_by_4_blur_instance(TTexture(), CVector4f::skZeroVector))
, mApply(NMaterialBloom::build_bloom_apply_instance(TTexture()))
, mBlurAcross(NMaterialBlur::build_blur_instance(NMaterialBlur::EBlurPass(0), NMaterialBlur::EBlurKernelSize(2),
                                                 NMaterialBlur::EBlurKernelWeight(0), TTexture()))
, mBlurDown(NMaterialBlur::build_blur_instance(NMaterialBlur::EBlurPass(1), NMaterialBlur::EBlurKernelSize(2),
                                               NMaterialBlur::EBlurKernelWeight(0), TTexture())) {
  mReduce4.mFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
  mReduce8.mFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
  mBlur.mFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
  mReduce16.mFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
  mReduce32.mFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
  mReduce64.mFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
}

CRenderPass_Bloom::~CRenderPass_Bloom() {}

void CRenderPass_Bloom::Render(CGraphicsDeviceContext& context, float exposure, const SBloomData& data,
                               CGraphicsFrameBufferToken& source, CGraphicsFrameBufferToken& target,
                               const SScissorTestState& scissor, const SBloomCompositeCallback* composite) {
  const TFrameBuffer bloom = RenderContribution(context, exposure, data, source);
  if (bloom.get() == nullptr) {
    return;
  }
  if (composite != nullptr && composite->mFunction != nullptr) {
    composite->mFunction(context, target, EBlendMode(1), scissor, bloom->GetColorAttachment(0), composite->mUser);
  } else {
    Composite(context, target, EBlendMode(1), scissor, bloom->GetColorAttachment(0));
  }
}

// Makes the target's texture the size of the source divided by a number.
static void SetupBloomTarget(CRenderPass_Bloom::SBloomTarget& target, const CGraphicsTextureToken& source,
                             uint divisor) {
  const ETextureFormat format = source.GetFormat();
  if (!target.mTexture.IsInitialized() || target.mTexture.GetFormat() != format) {
    target.mTexture.InitializeMaximumTexture(SScalableTextureDim(rstl::max_val(skMaxWidth / divisor, 1u),
                                                                 rstl::max_val(skMaxHeight / divisor, 1u), 1, 1),
                                             format);
  }
  TTexture texture;
  target.mTexture.InitializeScaledTexture(SScalableTextureDim(rstl::max_val(source.GetWidth() / divisor, 1u),
                                                              rstl::max_val(source.GetHeight() / divisor, 1u), 1, 1),
                                          &texture);
  target.mFrameBuffer->ReplaceAttachments(texture, TTexture());
}

TFrameBuffer CRenderPass_Bloom::RenderContribution(CGraphicsDeviceContext& context, float exposure,
                                                   const SBloomData& data, CGraphicsFrameBufferToken& source) {
  // The frame buffer keeps it.
  const CGraphicsTextureToken& texture = *source.GetColorAttachment(0);
  switch (NRenderDebugDefaults::skBloom_Type) {
  case 0:
  case 2:
    SetupBloomTarget(mReduce4, texture, 4);
    SetupBloomTarget(mReduce8, texture, 8);
    SetupBloomTarget(mReduce16, texture, 16);
    SetupBloomTarget(mReduce32, texture, 32);
    SetupBloomTarget(mReduce64, texture, 64);
    RenderDualFilter(context, exposure, data, source, *mReduce4.mFrameBuffer, *mReduce8.mFrameBuffer,
                     *mReduce16.mFrameBuffer, *mReduce32.mFrameBuffer, *mReduce64.mFrameBuffer);
    return mReduce4.mFrameBuffer;
  case 1:
    SetupBloomTarget(mReduce4, texture, 4);
    SetupBloomTarget(mReduce8, texture, 8);
    SetupBloomTarget(mBlur, texture, 8);
    Render_Reduce16_Reduce8Exp_Blur(context, exposure, data, source, *mReduce4.mFrameBuffer, *mReduce8.mFrameBuffer,
                                    *mBlur.mFrameBuffer);
    return mBlur.mFrameBuffer;
  default:
    return TFrameBuffer();
  }
}

void CRenderPass_Bloom::Composite(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, EBlendMode mode,
                                  const SScissorTestState& scissor, const TTexture& bloom) {
  mApply->BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), bloom);
  CRender2D::BindStateWithScissor(context, mode, scissor);
  CRender2D::DrawFullTarget_Untransformed(context, target, *mApply);
  context.InsertBarrier(kBT_WaitFor1);
  mApply->BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), TTexture());
}

void CRenderPass_Bloom::Render_Reduce16_Reduce8Exp_Blur(CGraphicsDeviceContext& context, float exposure,
                                                        const SBloomData& data, CGraphicsFrameBufferToken& source,
                                                        CGraphicsFrameBufferToken& reduced,
                                                        CGraphicsFrameBufferToken& bright,
                                                        CGraphicsFrameBufferToken& spare) {
  CRender2D::SetupTransforms(context.TransformCache());
  CRender2D::BindState(context, EBlendMode(0));
  Filter(context, *mReduceBy16, source, reduced);
  BrightPass(context, *mBrightPass, exposure, data, reduced, bright);
  Blur(context, bright, spare, bright);
  Blur(context, bright, spare, bright);
  Blur(context, bright, spare, bright);
}

void CRenderPass_Bloom::RenderDualFilter(CGraphicsDeviceContext& context, float exposure, const SBloomData& data,
                                         CGraphicsFrameBufferToken& source, CGraphicsFrameBufferToken& reduce4,
                                         CGraphicsFrameBufferToken& reduce8, CGraphicsFrameBufferToken& reduce16,
                                         CGraphicsFrameBufferToken& reduce32, CGraphicsFrameBufferToken& reduce64) {
  CRender2D::SetupTransforms(context.TransformCache());
  CRender2D::BindState(context, EBlendMode(0));
  const uint level = NRenderDebugDefaults::skBloom_DebugLevel;
  BrightPassAndFilter(context, *mReduceBy16AndBrightPass, exposure, data, source, reduce4, data.mColors[4]);
  if (level > 3) {
    return;
  }
  const bool blend = NRenderDebugDefaults::skBloom_BlendUpscale;
  Filter(context, *mReduceBy4Blur, reduce4, reduce8);
  if (level < 3) {
    Filter(context, *mReduceBy4Blur, reduce8, reduce16);
    if (level < 2) {
      Filter(context, *mReduceBy4Blur, reduce16, reduce32);
      if (level < 1) {
        Filter(context, *mReduceBy4Blur, reduce32, reduce64);
        FilterUp(context, *mUpscaleBy4Blur, reduce64, reduce32, blend, data.mColors[0]);
      }
      FilterUp(context, *mUpscaleBy4Blur, reduce32, reduce16, blend, data.mColors[1]);
    }
    FilterUp(context, *mUpscaleBy4Blur, reduce16, reduce8, blend, data.mColors[2]);
  }
  FilterUp(context, *mUpscaleBy4Blur, reduce8, reduce4, blend, data.mColors[3]);
}

void CRenderPass_Bloom::Filter(CGraphicsDeviceContext& context, CMaterialInstanceData& material,
                               CGraphicsFrameBufferToken& source, CGraphicsFrameBufferToken& target) {
  const CVector4f size = NMaterialBloom::build_bloom_texture_size_params(source.GetColorAttachment(0)->GetWidth(),
                                                                         source.GetColorAttachment(0)->GetHeight());
  material.BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), source.GetColorAttachment(0));
  material.BindColorData(NMaterialBloom::get_bloom_texture_size_params_data_id(), CColor4f::FromVector4f(size));
  CRender2D::DrawFullTarget_Untransformed(context, target, material);
  context.InsertBarrier(kBT_WaitFor1);
  material.BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), TTexture());
}

void CRenderPass_Bloom::BrightPass(CGraphicsDeviceContext& context, CMaterialInstanceData& material, float exposure,
                                   const SBloomData& data, CGraphicsFrameBufferToken& source,
                                   CGraphicsFrameBufferToken& target) {
  const CVector4f params = NMaterialBloom::build_bloom_bright_pass_params(exposure, data.mThreshold);
  material.BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), source.GetColorAttachment(0));
  material.BindColorData(NMaterialBloom::get_bloom_bright_pass_params_data_id(), CColor4f::FromVector4f(params));
  CRender2D::DrawFullTarget_Untransformed(context, target, material);
  context.InsertBarrier(kBT_WaitFor1);
  material.BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), TTexture());
}

void CRenderPass_Bloom::Blur(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& source,
                             CGraphicsFrameBufferToken& spare, CGraphicsFrameBufferToken& target) {
  {
    const TTexture texture = source.GetColorAttachment(0);
    mBlurAcross->BindTextureData(NMaterialBlur::get_blur_texture_data_id(), texture);
    CRender2D::DrawFullTarget_Untransformed(context, spare, *mBlurAcross);
    context.InsertBarrier(kBT_WaitFor1);
    mBlurAcross->BindTextureData(NMaterialBlur::get_blur_texture_data_id(), TTexture());
  }
  {
    const TTexture texture = spare.GetColorAttachment(0);
    mBlurDown->BindTextureData(NMaterialBlur::get_blur_texture_data_id(), texture);
    CRender2D::DrawFullTarget_Untransformed(context, target, *mBlurDown);
    context.InsertBarrier(kBT_WaitFor1);
    mBlurDown->BindTextureData(NMaterialBlur::get_blur_texture_data_id(), TTexture());
  }
}

void CRenderPass_Bloom::BrightPassAndFilter(CGraphicsDeviceContext& context, CMaterialInstanceData& material,
                                            float exposure, const SBloomData& data, CGraphicsFrameBufferToken& source,
                                            CGraphicsFrameBufferToken& target, const CColor4f& color) {
  const CVector4f size = NMaterialBloom::build_bloom_texture_size_params(source.GetColorAttachment(0)->GetWidth(),
                                                                         source.GetColorAttachment(0)->GetHeight());
  const CVector4f params = NMaterialBloom::build_bloom_bright_pass_params(exposure, data.mThreshold);
  material.BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), source.GetColorAttachment(0));
  material.BindColorData(NMaterialBloom::get_bloom_texture_size_params_data_id(), CColor4f::FromVector4f(size));
  material.BindColorData(NMaterialBloom::get_bloom_bright_pass_params_data_id(), CColor4f::FromVector4f(params));
  material.BindColorData(NMaterialBloom::get_bloom_color_mod_data_id(), color);
  CRender2D::DrawFullTarget_Untransformed(context, target, material);
  context.InsertBarrier(kBT_WaitFor1);
  material.BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), TTexture());
}

void CRenderPass_Bloom::FilterUp(CGraphicsDeviceContext& context, CMaterialInstanceData& material,
                                 CGraphicsFrameBufferToken& source, CGraphicsFrameBufferToken& target, bool add,
                                 const CColor4f& color) {
  const CVector4f size = NMaterialBloom::build_bloom_texture_size_params(source.GetColorAttachment(0)->GetWidth(),
                                                                         source.GetColorAttachment(0)->GetHeight());
  material.BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), source.GetColorAttachment(0));
  material.BindColorData(NMaterialBloom::get_bloom_texture_size_params_data_id(), CColor4f::FromVector4f(size));
  if (add) {
    CRender2D::BindState(context, EBlendMode(1));
  }
  material.BindColorData(NMaterialBloom::get_bloom_color_mod_data_id(), color);
  CRender2D::DrawFullTarget_Untransformed(context, target, material);
  context.InsertBarrier(kBT_WaitFor1);
  material.BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), TTexture());
}
