#include "Kyoto/Graphics/CRenderPass_ChromaticAberration.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NMaterialChromaticAberration.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

static const CColor4f skBlack(0.0f, 0.0f, 0.0f, 1.0f);

CRenderPass_ChromaticAberration::CRenderPass_ChromaticAberration() {}

CRenderPass_ChromaticAberration::~CRenderPass_ChromaticAberration() {}

void CRenderPass_ChromaticAberration::Initialize() {
  if (mMaterial.get() != nullptr && mCopyMaterial.get() != nullptr) {
    return;
  }
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddTextureRaw(NMaterialChromaticAberration::get_texture_id(), TTexture())
        .AddColor(NMaterialChromaticAberration::get_params_id(), skBlack);
    mMaterial = builder.Finalize(NMaterialChromaticAberration::get_function_desc().mTypeId, TMaterialFlags());
  }
  mCopyMaterial = NMaterialSimpleTexture::build_texture_sample_untransformed_instance(TTexture());
}

void CRenderPass_ChromaticAberration::Render(CGraphicsDeviceContext& context, const SChromaticAberrationParams& params,
                                             CGraphicsFrameBufferToken& target, CGraphicsFrameBufferToken& spare) {
  Initialize();
  CRender2D::BindState(context, EBlendMode(0));

  const float strength = params.mStrength;
  const float start = params.mStart;
  const float scale = FastReciprocalF(params.mRange <= 0.001f ? 0.001f : params.mRange);
  const float power = params.mPower;
  mMaterial->BindTextureData(NMaterialChromaticAberration::get_texture_id(), target.GetColorAttachment(0));
  mMaterial->BindColorData(NMaterialChromaticAberration::get_params_id(),
                           CColor4f(strength / 2000.0f, scale, -start * scale, power));
  CRender2D::DrawFullTarget_Untransformed(context, spare, *mMaterial);
  context.InsertBarrier(kBT_WaitFor1);
  mMaterial->BindTextureData(NMaterialChromaticAberration::get_texture_id(), TTexture());

  mCopyMaterial->BindTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(), spare.GetColorAttachment(0));
  CRender2D::DrawFullTarget_Untransformed(context, target, *mCopyMaterial);
  context.InsertBarrier(kBT_WaitFor1);
  mCopyMaterial->BindTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(), TTexture());

  CGraphicsState state;
  state.SetColorMask(SColorMaskState::FullColorWrite(0xff));
  state.SetDepthMode(kDM_TestAndWrite);
  state.SetCullMode(kCM_Back);
  context.BindState(state);
}
