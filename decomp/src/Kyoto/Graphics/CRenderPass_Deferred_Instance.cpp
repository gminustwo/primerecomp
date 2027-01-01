#include "Kyoto/Graphics/CRenderPass_Deferred_Instance.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"

CRenderPass_Deferred_Instance::CRenderPass_Deferred_Instance() {}

CRenderPass_Deferred_Instance::~CRenderPass_Deferred_Instance() {}

void CRenderPass_Deferred_Instance::Render(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                           CScene& scene, CSceneRenderContext& renderContext,
                                           const CCameraSceneNode& camera, CClearTargets clear,
                                           const NLightBuffer::STextures& light) const {
  context.BindDefaultState();
  context.TransformCache().BindProjectionState(camera.GetProjectionState());
  context.TransformCache().BindRetroViewToWorld(camera.GetCameraToWorld());
  context.BindFrameBuffer(target);
  target.GetDepthAttachment()->RestoreZCullInformation(context);
  if (clear.GetBits() != 0) {
    context.ClearTarget(clear);
  }
  const NRenderUtil::CScopedLightBufferContextOverride lightOverride(renderContext, light);
  scene.RenderUnsorted(context, renderContext, EMaterialTechnique(3), nullptr);
  renderContext.mMaterialInstance = nullptr;
  context.UnBindFrameBuffer();
}
