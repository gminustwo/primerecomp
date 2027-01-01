#include "Kyoto/Graphics/CRenderPass_Deferred_Ambient.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NGBuffer.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Materials/CAmbientSourceMaterialData.hpp"
#include "Kyoto/Materials/NMaterialAmbientBasePass.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

CRenderPass_Deferred_Ambient::CRenderPass_Deferred_Ambient()
: mMaterial(NMaterialAmbientBasePass::build_partial_instance_data(TTexture()).release()) {}

CRenderPass_Deferred_Ambient::~CRenderPass_Deferred_Ambient() {}

void CRenderPass_Deferred_Ambient::RenderBasePass(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                                  const NGBuffer::STextures& textures, const CCameraSceneNode& camera,
                                                  CAmbientSourceMaterialData& ambient) const {
  CGraphicsTransformCache& transforms = context.TransformCache();
  transforms.BindProjectionState(camera.GetProjectionState());
  transforms.BindCustom0(NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context));
  const NRenderUtil::CScopedMaterialInstanceOverride material(mMaterial.get(), &ambient);
  CRender2D::BindState(context, EBlendMode(0));
  mMaterial->BindTextureData(NMaterialAmbientBasePass::get_gbuffer_mtrl_data_id(), textures.mMaterial);
  CRender2D::DrawFullTarget_Untransformed(context, target, material.GetMergedMtrlInst());
  mMaterial->BindTextureData(NMaterialAmbientBasePass::get_gbuffer_mtrl_data_id(), TTexture());
}
