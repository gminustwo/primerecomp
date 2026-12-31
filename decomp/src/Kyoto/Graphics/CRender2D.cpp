#include "Kyoto/Graphics/CRender2D.hpp"

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

void CRender2D::SetupTransforms(CGraphicsTransformCache& transforms) {
  transforms.BindModelToWorld(CTransform4f::skIdentity);
  transforms.BindRetroViewToWorld(CTransform4f::skIdentity);
  transforms.BindProjectionState(SProjectionState::BuildNormalizedOrthographic());
}

void CRender2D::BindState(CGraphicsDeviceContext& context, EBlendMode mode) {
  CGraphicsState state;
  state.SetCullMode(kCM_None);
  state.SetBlendMode(mode);
  state.SetDepthMode(kDM_Always);
  state.SetScissorTest(SScissorTestState::Disabled());
  context.BindExplicitState(state);
}

void CRender2D::BindStateWithScissor(CGraphicsDeviceContext& context, EBlendMode mode,
                                     const SScissorTestState& scissor) {
  CGraphicsState state;
  state.SetCullMode(kCM_None);
  state.SetBlendMode(mode);
  state.SetDepthMode(kDM_Always);
  state.SetScissorTest(scissor);
  context.BindExplicitState(state);
}

void CRender2D::BindStateWithBlendMode(CGraphicsDeviceContext& context, const SBlendModeState& mode) {
  CGraphicsState state;
  state.SetCullMode(kCM_None);
  state.SetBlendMode(mode);
  state.SetDepthMode(kDM_Always);
  state.SetScissorTest(SScissorTestState::Disabled());
  context.BindExplicitState(state);
}

void CRender2D::ClearTarget(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                            const CClearTargets& targets) {
  context.BindFrameBuffer(target);
  context.ClearTarget(targets);
  context.UnBindFrameBuffer();
}

void CRender2D::DrawFullTarget_Untransformed(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                    const CMaterialInstance& material) {
  context.BindFrameBuffer(target);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, material);
  context.UnBindFrameBuffer();
}

void CRender2D::DrawFullTarget_Untransformed(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                    const CMaterialInstanceData& material) {
  context.BindFrameBuffer(target);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, material);
  context.UnBindFrameBuffer();
}

void CRender2D::DrawFullTarget_Untransformed_PositionOnly(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                    const CMaterialInstance& material) {
  context.BindFrameBuffer(target);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionOnly_Untransformed(context, material);
  context.UnBindFrameBuffer();
}

void CRender2D::DrawFullTarget_Untransformed_PositionOnly(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                    const CMaterialInstanceData& material) {
  context.BindFrameBuffer(target);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionOnly_Untransformed(context, material);
  context.UnBindFrameBuffer();
}

void CRender2D::DrawFullTarget_Transformed(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                    const CMaterialInstance& material) {
  context.BindFrameBuffer(target);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, material);
  context.UnBindFrameBuffer();
}

void CRender2D::DrawFullTarget_Transformed(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                    const CMaterialInstanceData& material) {
  context.BindFrameBuffer(target);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, material);
  context.UnBindFrameBuffer();
}

void CRender2D::DrawOneTriangleFullTarget(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                    const CMaterialInstance& material) {
  context.BindFrameBuffer(target);
  CGraphicsUtilCache::Get()->DrawOneTriangleFullscreen_PositionTexCoord(context, material);
  context.UnBindFrameBuffer();
}

void CRender2D::DrawOneTriangleFullTarget(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                    const CMaterialInstanceData& material) {
  context.BindFrameBuffer(target);
  CGraphicsUtilCache::Get()->DrawOneTriangleFullscreen_PositionTexCoord(context, material);
  context.UnBindFrameBuffer();
}
