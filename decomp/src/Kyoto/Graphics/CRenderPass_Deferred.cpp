#include "Kyoto/Graphics/CRenderPass_Deferred.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneDecalManager.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

CRenderPass_Deferred::CRenderPass_Deferred() {}

CRenderPass_Deferred::~CRenderPass_Deferred() {}

NGBuffer::STextures CRenderPass_Deferred::RenderGBuffer(CGraphicsDeviceContext& context,
                                                        CGraphicsFrameBufferToken& target, CScene& scene,
                                                        CSceneRenderContext& renderContext,
                                                        const CCameraSceneNode& camera) {
  const NGBuffer::STextures& textures = InitializeGBufferTextures(context, target);
  const CGraphicsUtil::TFrameBuffer frameBuffer =
      CGraphicsUtil::BuildFrameBufferFromTextures({textures.mMaterial, textures.mFlags, textures.mDepth});
  mGBuffer.Render(context, *frameBuffer, scene, renderContext, camera);
  context.InsertBarrier(kBT_WaitFor1);
  const CGraphicsUtil::TFrameBuffer decalFrameBuffer =
      CGraphicsUtil::BuildFrameBufferFromTextures({textures.mMaterial, textures.mDepth});
  scene.DecalManager().RenderForGBufferPass(context, scene, renderContext, textures, *decalFrameBuffer);
  context.InsertBarrier(kBT_WaitFor1);
  return textures;
}

const NGBuffer::STextures& CRenderPass_Deferred::InitializeGBufferTextures(CGraphicsDeviceContext& context,
                                                                           CGraphicsFrameBufferToken& target) {
  const TTexture depth = target.GetDepthAttachment();
  const uint width = depth->GetWidth();
  const uint height = depth->GetHeight();
  if (mGBufferTextures.get() == nullptr || mGBufferTextures->mDepth != depth) {
    const TTexture material = CGraphicsUtil::BuildTextureForRenderTarget(
        width, height, ETextureFormat(0x29), ETextureFilter(0), kTW_Wrap, kTB_None);
    const TTexture flags = CGraphicsUtil::BuildTextureForRenderTarget(width, height, ETextureFormat(2),
                                                                      ETextureFilter(0), kTW_Wrap, kTB_None);
    mGBufferTextures = rstl::single_ptr< NGBuffer::STextures >(NEW NGBuffer::STextures{material, flags, depth});
  }
  return *mGBufferTextures;
}

NLightBuffer::STextures CRenderPass_Deferred::RenderLightPrePass(
    CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, CScene& scene,
    CSceneRenderContext& renderContext, const CCameraSceneNode& camera, const NGBuffer::STextures& textures,
    CLightGatherLightingData& lighting, ETextureFormat diffuseFormat, ETextureFormat specularFormat,
    const SSSAOData* obscurance) {
  const TTexture depth = target.GetDepthAttachment();
  const NLightBuffer::STextures& light =
      InitializeLightBufferTextures(context, depth->GetWidth(), depth->GetHeight(), diffuseFormat, specularFormat);
  const CGraphicsUtil::TFrameBuffer frameBuffer =
      CGraphicsUtil::BuildFrameBufferFromTextures({light.mDiffuse, light.mSpecular});
  mLightPrePass.Render(context, *frameBuffer, scene, renderContext, camera, textures, lighting, obscurance);
  context.InsertBarrier(kBT_WaitFor1);
  context.BindDefaultState();
  return light;
}

const NLightBuffer::STextures&
CRenderPass_Deferred::InitializeLightBufferTextures(CGraphicsDeviceContext& context, uint width, uint height,
                                                    ETextureFormat diffuseFormat, ETextureFormat specularFormat) {
  if (mLightBufferTextures.get() == nullptr || mLightBufferTextures->mDiffuse->GetWidth() != width ||
      mLightBufferTextures->mDiffuse->GetHeight() != height) {
    const TTexture diffuse = CGraphicsUtil::BuildTextureForRenderTarget(width, height, diffuseFormat, ETextureFilter(0),
                                                                        kTW_Wrap, kTB_None);
    const TTexture specular = CGraphicsUtil::BuildTextureForRenderTarget(width, height, specularFormat,
                                                                         ETextureFilter(0), kTW_Wrap, kTB_None);
    mLightBufferTextures =
        rstl::single_ptr< NLightBuffer::STextures >(NEW NLightBuffer::STextures(diffuse, specular));
  }
  return *mLightBufferTextures;
}

void CRenderPass_Deferred::RenderInstance(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                          CScene& scene, CSceneRenderContext& renderContext,
                                          const CCameraSceneNode& camera, CClearTargets clear,
                                          const NGBuffer::STextures& textures, const NLightBuffer::STextures& light) const {
  // The depth and stencil are still needed.
  mInstance.Render(context, target, scene, renderContext, camera,
                   CClearTargets(uchar(clear.GetBits() & ~(1 << kCT_Depth | 1 << kCT_Stencil))), light);
  const NRenderUtil::CScopedLightBufferContextOverride lightOverride(renderContext, light);
  scene.DecalManager().RenderForColorPass(context, scene, renderContext, textures, target);
}
