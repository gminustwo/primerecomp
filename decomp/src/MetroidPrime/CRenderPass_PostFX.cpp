#include "MetroidPrime/CRenderPass_PostFX.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Graphics/STonemapParams.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "MetroidPrime/Materials/NMaterialHeatDistortion.hpp"
#include "MetroidPrime/SHeatDistortionData.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
typedef rstl::ncrc_ptr< CGraphicsFrameBufferToken > TFrameBuffer;

CRenderPass_PostFX::CRenderPass_PostFX()
: mBloom(NEW CRenderPass_Bloom()), mTonemap(NEW CRenderPass_Tonemap())
, mSpareTexture(SScalableTextureDesc::RenderTarget()) {}

void CRenderPass_PostFX::Render(CGraphicsDeviceContext& context, const SPostFXData& data,
                                const SScissorTestState& scissor, const TFrameBuffer& source,
                                const TFrameBuffer& target) {
  const TFrameBuffer original = source;
  TFrameBuffer distorted;
  CGraphicsFrameBufferToken* current = source.get();
  if (data.mHeatDistortion != nullptr) {
    const CVector2i size = original->GetViewportDimensions();
    {
      const TTexture texture = CGraphicsUtil::BuildTextureForRenderTarget(
          size.GetX(), size.GetY(), original->GetColorAttachment(0)->GetFormat(), ETextureFilter(0), ETextureWrap(0),
          SBuildTextureSamplerParams::skDefaultBorder);
      distorted = CGraphicsUtil::BuildFrameBufferFromTexture(texture);
    }
    context.InsertBarrier(kBT_WaitFor1);
    RenderScreenSpaceHeatDistortion(context, current->GetColorAttachment(0), *distorted, *data.mHeatDistortion);
    current = distorted.get();
  }
  static const STonemapParams skDefaultTonemap = STonemapParams::BuildLinear(3.0f);
  const STonemapParams& tonemap = data.mTonemap != nullptr ? *data.mTonemap : skDefaultTonemap;
  if (target.get() != source.get()) {
    context.InsertBarrier(kBT_WaitFor1);
    mTonemap->Render(context, *target, current->GetColorAttachment(0), tonemap, data.mColorGrade);
  }
  if (data.mBloom != nullptr) {
    context.InsertBarrier(kBT_WaitFor1);
    mBloom->Render(context, NTonemap::build_exposure_scalar_from_exposure_value(tonemap.x0_), *data.mBloom, *current,
                   *target, scissor, data.mBloomComposite);
  }
  if (data.mChromaticAberration != nullptr) {
    context.InsertBarrier(kBT_WaitFor1);
    const TTexture texture = target->GetColorAttachment(0);
    SetupSpareLDRTarget(texture->GetFormat(), texture->GetWidth(), texture->GetHeight());
    mChromaticAberration.Render(context, *data.mChromaticAberration, *target, *mSpare);
  }
}

void CRenderPass_PostFX::RenderScreenSpaceHeatDistortion(CGraphicsDeviceContext& context, const TTexture& source,
                                                         CGraphicsFrameBufferToken& target,
                                                         const SHeatDistortionData& data) {
  if (!data.mTexture.valid() || !data.mTexture->HasLoaded()) {
    return;
  }
  rstl::single_ptr< CMaterialInstanceData > material;
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddInt(NMaterialHeatDistortion::get_mode_id(), data.mDebug)
        .AddTextureRaw(NMaterialHeatDistortion::get_screen_texture_id(), source)
        .AddTextureToken(NMaterialHeatDistortion::get_indirect_texture_id(),
                         TCachedToken< CGraphicsTextureToken >(*data.mTexture), STextureUsageInfo())
        .AddColor(NMaterialHeatDistortion::get_params_id(), CColor4f(data.mOffset.GetX(), data.mOffset.GetY(),
                                                                     data.mScale.GetX(), data.mScale.GetY()));
    material = builder.Finalize(NMaterialHeatDistortion::get_function_desc().mTypeId, TMaterialFlags());
  }
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::DrawFullTarget_Untransformed(context, target, *material);
}

void CRenderPass_PostFX::SetupSpareLDRTarget(ETextureFormat format, uint width, uint height) {
  if (!mSpareTexture.IsInitialized() || mSpareTexture.GetFormat() != format) {
    mSpareTexture.InitializeMaximumTexture(SScalableTextureDim(1600, 900, 1, 1), format);
  }
  TTexture texture;
  mSpareTexture.InitializeScaledTexture(SScalableTextureDim(width, height, 1, 1), &texture);
  if (mSpare.get() == nullptr) {
    mSpare = CGraphicsUtil::BuildEmptyFrameBuffer();
  }
  mSpare->ReplaceAttachments(texture, TTexture());
}
