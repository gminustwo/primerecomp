#include "Kyoto/Graphics/CRenderPass_Deferred_GBuffer.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"

CRenderPass_Deferred_GBuffer::CRenderPass_Deferred_GBuffer() {}

CRenderPass_Deferred_GBuffer::~CRenderPass_Deferred_GBuffer() {}

void CRenderPass_Deferred_GBuffer::Render(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                          const CScene& scene, CSceneRenderContext& renderContext,
                                          const CCameraSceneNode& camera) const {
  context.BindDefaultState();
  CGraphicsTransformCache& transforms = context.TransformCache();
  transforms.BindProjectionState(camera.GetProjectionState());
  transforms.BindRetroViewToWorld(camera.GetCameraToWorld());
  context.BindFrameBuffer(target);
  transforms.BindCustom0(NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context));
  scene.RenderUnsorted(context, renderContext, EMaterialTechnique(2), nullptr);
  target.GetDepthAttachment()->SaveZCullInformation(context);
  context.UnBindFrameBuffer();
}
