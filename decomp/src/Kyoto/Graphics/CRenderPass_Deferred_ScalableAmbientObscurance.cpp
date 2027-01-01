#include "Kyoto/Graphics/CRenderPass_Deferred_ScalableAmbientObscurance.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CSSAOContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NGBuffer.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/NMaterialBloom.hpp"
#include "Kyoto/Materials/NMaterialBlur.hpp"
#include "Kyoto/Materials/NMaterialSSAO.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

#include "libm.h"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

static inline rstl::single_ptr< CMaterialInstanceData > BuildBlur(NMaterialBlur::EBlurPass pass) {
  return NMaterialBlur::build_blur_instance(pass, NMaterialBlur::EBlurKernelSize(1),
                                            NMaterialBlur::EBlurKernelWeight(0), TTexture());
}

CRenderPass_Deferred_ScalableAmbientObscurance::CRenderPass_Deferred_ScalableAmbientObscurance() {
  const rstl::rc_ptr< CGraphicsTextureSampler > wrap = CGraphicsUtil::BuildTextureSampler(
      SBuildTextureSamplerParams::Simple(ETextureFilter(0), kTW_Wrap, kTB_None));
  const rstl::rc_ptr< CGraphicsTextureSampler > clamp = CGraphicsUtil::BuildTextureSampler(
      SBuildTextureSamplerParams::Simple(ETextureFilter(0), ETextureWrap(1), kTB_None));
  mCameraZMaterial = NMaterialSSAO::build_depth_to_camera_z_instance(CVector4f::skZeroVector, TTexture(), wrap);
  mDownsampleMaterial =
      NMaterialSSAO::build_depth_to_camera_z_with_downsample_instance(CVector4f::skZeroVector, TTexture(), wrap);
  mObscuranceMaterial = NMaterialSSAO::build_scalable_ambient_obscurance_instance(
      CVector4f::skZeroVector, CVector4f::skZeroVector, CVector4f::skZeroVector, TTexture(), wrap, TTexture(),
      wrap, TTexture(), clamp);
  mBlurAcrossMaterial = BuildBlur(NMaterialBlur::EBlurPass(0));
  mBlurDownMaterial = BuildBlur(NMaterialBlur::EBlurPass(1));
  mApplyMaterial = NMaterialSSAO::build_apply_ao_instance(TTexture(), TTexture());
}

CRenderPass_Deferred_ScalableAmbientObscurance::~CRenderPass_Deferred_ScalableAmbientObscurance() {}

void CRenderPass_Deferred_ScalableAmbientObscurance::BuildFrameBuffers(uint width, uint height) const {
  if (mObscurance) {
    const uint oldWidth = mObscurance->GetViewport().GetWidth();
    const uint oldHeight = mObscurance->GetViewport().GetHeight();
    if (oldWidth == width && oldHeight == height) {
      return;
    }
  }
  const TTexture texture = CGraphicsUtil::BuildTextureForRenderTarget(width, height, kTFmt_Rgba8Unorm);
  mObscurance = CGraphicsUtil::BuildFrameBufferFromTexture(texture);
  mCameraZ = CGraphicsUtil::BuildTextureMipForRenderTarget(width, height, CGraphicsMath::CalcMipCount(width, height),
                                                           kTFmt_R32Float);
  mCameraZMips = CGraphicsUtil::BuildFrameBuffersFromTextureMipLevels(mCameraZ);
}

void CRenderPass_Deferred_ScalableAmbientObscurance::BuildBlurFrameBuffers(uint width, uint height) const {
  if (mBlurDown) {
    const uint oldWidth = mBlurDown->GetViewport().GetWidth();
    const uint oldHeight = mBlurDown->GetViewport().GetHeight();
    if (oldWidth == width && oldHeight == height) {
      return;
    }
  }
  const TTexture down = CGraphicsUtil::BuildTextureForRenderTarget(width, height, kTFmt_R8Unorm);
  const TTexture across = CGraphicsUtil::BuildTextureForRenderTarget(width, height, kTFmt_R8Unorm);
  mBlurDown = CGraphicsUtil::BuildFrameBufferFromTexture(down);
  mBlurAcross = CGraphicsUtil::BuildFrameBufferFromTexture(across);
}

void CRenderPass_Deferred_ScalableAmbientObscurance::DownsampleCameraZ(CGraphicsDeviceContext& context,
                                                                       uint mip) const {
  const TFrameBuffer& source = mCameraZMips[mip];
  const TFrameBuffer& target = mCameraZMips[mip + 1];
  mDownsampleMaterial->BindTextureData(NMaterialSSAO::get_ssao_depth_id(), source->GetColorAttachment(0));
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::DrawOneTriangleFullTarget(context, *target, *mDownsampleMaterial);
  context.InsertBarrier(kBT_WaitFor1);
}

void CRenderPass_Deferred_ScalableAmbientObscurance::Render(CGraphicsDeviceContext& context,
                                                            CGraphicsFrameBufferToken& target, const SSSAOData& data,
                                                            const CCameraSceneNode& camera,
                                                            const NGBuffer::STextures& textures) const {
  uint width = textures.mDepth->GetWidth() >> 1;
  uint height = textures.mDepth->GetHeight() >> 1;
  width = width < 2 ? 1 : width;
  height = height < 2 ? 1 : height;
  BuildFrameBuffers(width, height);
  BuildBlurFrameBuffers(width >> 1 < 2 ? 1 : width >> 1, height >> 1 < 2 ? 1 : height >> 1);

  context.TransformCache().BindProjectionState(camera.GetProjectionState());
  const CMatrix4f inverseProjection =
      NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context) *
      CMatrix4f(2.0f, 0.0f, 0.0f, -1.0f, 0.0f, 2.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
  {
    const CVector2f z = NRenderUtil::BuildZReconstructionParams(inverseProjection);
    const CVector4f params(z.GetX(), z.GetY(), 0.0f, 0.0f);
    mCameraZMaterial->BindVec4Data(NMaterialSSAO::get_ssao_params0_id(), params);
    mDownsampleMaterial->BindVec4Data(NMaterialSSAO::get_ssao_params0_id(), params);
  }
  {
    const CVector4f unproject(-inverseProjection.Get(0, 0), -inverseProjection.Get(1, 1),
                              -inverseProjection.Get(0, 3), -inverseProjection.Get(1, 3));
    const float pixels = CGraphicsMath::PixelsPerUnit(CVector2i(width, height), camera.GetProjectionState());
    const CVector4f params(pixels, data.x0_, data.x8_, data.xc_ / powf(data.x0_, 6.0f));
    const TTexture noise = CGraphicsUtilCache::Get()->GetNoiseTexture(CGraphicsUtilCache::ENoiseTextureType(3));
    const CVector4f sizes(1.0f / float(width), 1.0f / float(height), FastReciprocalF(float(noise->GetWidth())),
                          FastReciprocalF(float(noise->GetHeight())));
    mObscuranceMaterial->BindTextureData(NMaterialSSAO::get_ssao_noise_id(), noise);
    mObscuranceMaterial->BindVec4Data(NMaterialSSAO::get_ssao_params0_id(), unproject);
    mObscuranceMaterial->BindVec4Data(NMaterialSSAO::get_ssao_params1_id(), params);
    mObscuranceMaterial->BindVec4Data(NMaterialSSAO::get_ssao_params2_id(), sizes);
  }

  // The distance of each pixel, in five sizes.
  mCameraZMaterial->BindTextureData(NMaterialSSAO::get_ssao_depth_id(), textures.mDepth);
  mDownsampleMaterial->BindTextureData(NMaterialSSAO::get_ssao_depth_id(), textures.mDepth);
  mDownsampleMaterial->BindIntData(kMDI_SHID, 2);
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::DrawOneTriangleFullTarget(context, *mCameraZMips[0], *mCameraZMaterial);
  context.InsertBarrier(kBT_WaitFor1);
  mDownsampleMaterial->BindIntData(kMDI_SHID, 1);
  for (uint i = 0; i < 4; ++i) {
    DownsampleCameraZ(context, i);
  }
  mCameraZMaterial->BindTextureData(NMaterialSSAO::get_ssao_depth_id(), TTexture());
  mDownsampleMaterial->BindTextureData(NMaterialSSAO::get_ssao_depth_id(), TTexture());

  mObscuranceMaterial->BindTextureData(NMaterialSSAO::get_ssao_gbuffer_id(), textures.mMaterial);
  mObscuranceMaterial->BindTextureData(NMaterialSSAO::get_ssao_depth_id(), mCameraZ);
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::DrawOneTriangleFullTarget(context, *mObscurance, *mObscuranceMaterial);
  context.InsertBarrier(kBT_WaitFor1);
  mObscuranceMaterial->BindTextureData(NMaterialSSAO::get_ssao_gbuffer_id(), TTexture());
  mObscuranceMaterial->BindTextureData(NMaterialSSAO::get_ssao_depth_id(), TTexture());

  const TTexture result = mBlurDown->GetColorAttachment(0);
  {
    const rstl::single_ptr< CMaterialInstanceData > copy =
        NMaterialSimpleTexture::build_texture_sample_untransformed_instance(mObscurance->GetColorAttachment(0));
    CRender2D::BindState(context, EBlendMode(0));
    CRender2D::DrawFullTarget_Untransformed(context, *mBlurDown, *copy);
    context.InsertBarrier(kBT_WaitFor1);
  }
  mBlurAcrossMaterial->BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), mBlurDown->GetColorAttachment(0));
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::DrawFullTarget_Untransformed(context, *mBlurAcross, *mBlurAcrossMaterial);
  context.InsertBarrier(kBT_WaitFor1);
  mBlurAcrossMaterial->BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), TTexture());
  mBlurDownMaterial->BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), mBlurAcross->GetColorAttachment(0));
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::DrawFullTarget_Untransformed(context, *mBlurDown, *mBlurDownMaterial);
  context.InsertBarrier(kBT_WaitFor1);
  mBlurDownMaterial->BindTextureData(NMaterialBloom::get_bloom_texture_data_id(), TTexture());

  mApplyMaterial->BindTextureData(NMaterialSSAO::get_ssao_ao_id(), result);
  mApplyMaterial->BindTextureData(NMaterialSSAO::get_ssao_flags_id(), textures.mFlags);
  CRender2D::BindState(context, EBlendMode(3));
  CRender2D::DrawFullTarget_Untransformed(context, target, *mApplyMaterial);
  context.InsertBarrier(kBT_WaitFor1);
  mApplyMaterial->BindTextureData(NMaterialSSAO::get_ssao_flags_id(), TTexture());
  mApplyMaterial->BindTextureData(NMaterialSSAO::get_ssao_ao_id(), TTexture());
}
