#include "Kyoto/Graphics/CRenderPass_FXAA.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/NMaterialFXAA.hpp"
#include "Kyoto/Materials/NMaterialLumaStats.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/memory_array.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

static const CColor4f skWhite(1.0f, 1.0f, 1.0f, 1.0f);

static inline CMaterialTextureData* BuildTextureData(EMaterialDataId id, const TTexture& texture) {
  return NEW CMaterialTextureRawData(id, texture);
}

CRenderPass_FXAA::CRenderPass_FXAA()
: mLumaMaterial(NMaterialLumaStats::build_luma_stats_calc_luma_copy_rgb_instance(TTexture()))
, mMaterial(NMaterialFXAA::build_fxaa_instance(NMaterialFXAA::kFXAASM_Default, CVector4f::skZeroVector, CVector4f::skZeroVector,
                                               TTexture(), TTexture()))
, mCopyMaterial(NMaterialSimpleTexture::build_single_channel_texture_sample_mod_color_untransformed_instance(
      rstl::single_ptr< CMaterialTextureData >(
          BuildTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(), TTexture())),
      skWhite))
, mFrameBuffer(CGraphicsUtil::BuildEmptyFrameBuffer()) {}

CRenderPass_FXAA::~CRenderPass_FXAA() {}

void CRenderPass_FXAA::Render(CGraphicsDeviceContext& context, NFXAA::EQuality quality,
                              const SScissorTestState& scissor, CGraphicsFrameBufferToken& target,
                              const TTexture& luma, const TTexture& color) {
  mMaterial->BindIntData(kMDI_SHID, uchar(quality) == 1);
  {
    const TTexture textures[] = {luma, color};
    mFrameBuffer->ReplaceAttachments(rstl::memory_array< const TTexture >(textures, 2), TTexture());
  }
  CRender2D::SetupTransforms(context.TransformCache());
  CRender2D::BindState(context, EBlendMode(0));
  RenderFullscreenForLumaPass(context, *mFrameBuffer, target.GetColorAttachment(0));
  context.InsertBarrier(kBT_WaitFor1);
  mFrameBuffer->ClearAttachments();
  RenderFullscreenForMainPass(context, target, scissor, luma, color);
}

void CRenderPass_FXAA::RenderFullscreenForLumaPass(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                                   const TTexture& texture) {
  mLumaMaterial->BindTextureData(NMaterialLumaStats::get_luma_stats_texture_data_id(), texture);
  CRender2D::DrawFullTarget_Untransformed(context, target, *mLumaMaterial);
  context.InsertBarrier(kBT_WaitFor1);
  mLumaMaterial->BindTextureData(NMaterialLumaStats::get_luma_stats_texture_data_id(), TTexture());
}

void CRenderPass_FXAA::RenderFullscreenForMainPass(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                                   const SScissorTestState& scissor, const TTexture& luma,
                                                   const TTexture& color) {
  const float x = ReciprocalEstimateF(float(luma->GetWidth()));
  const float y = ReciprocalEstimateF(float(luma->GetHeight()));
  const CColor4f pixel(x, y, 0.0f, 0.0f);
  const CColor4f pixelOptions(x + x, y + y, x * 0.5f, y * 0.5f);
  mMaterial->BindTextureData(NMaterialFXAA::get_fxaa_luma_texture_data_id(), luma);
  mMaterial->BindTextureData(NMaterialFXAA::get_fxaa_texture_data_id(), color);
  mMaterial->BindColorData(NMaterialFXAA::get_fxaa_rcpFrame_data_id(), pixel);
  mMaterial->BindColorData(NMaterialFXAA::get_fxaa_rcpFrameOpt_data_id(), pixelOptions);
  CRender2D::BindStateWithScissor(context, EBlendMode(0), scissor);
  CRender2D::DrawFullTarget_Untransformed(context, target, *mMaterial);
  context.InsertBarrier(kBT_WaitFor1);
  mMaterial->BindTextureData(NMaterialFXAA::get_fxaa_luma_texture_data_id(), TTexture());
  mMaterial->BindTextureData(NMaterialFXAA::get_fxaa_texture_data_id(), TTexture());
}

void CRenderPass_FXAA::RenderFullscreen(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                        const TTexture& texture, const SScissorTestState& scissor, EBlendMode mode) {
  mCopyMaterial->BindTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(), texture);
  CRender2D::BindStateWithScissor(context, mode, scissor);
  CRender2D::DrawFullTarget_Untransformed(context, target, *mCopyMaterial);
  context.InsertBarrier(kBT_WaitFor1);
  mCopyMaterial->BindTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(), TTexture());
}
