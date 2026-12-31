#pragma once

#include "Kyoto/Graphics/CRenderPass_Deferred_GBuffer.hpp"
#include "Kyoto/Graphics/CRenderPass_Deferred_Instance.hpp"
#include "Kyoto/Graphics/CRenderPass_Deferred_LightPrePass.hpp"
#include "Kyoto/Graphics/NGBuffer.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Draws a scene in three steps: what it is made of, its light, and both together. The names of the fields are guesses.
class CRenderPass_Deferred {
public:
  CRenderPass_Deferred();
  ~CRenderPass_Deferred();

  NGBuffer::STextures RenderGBuffer(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, CScene& scene,
                                    CSceneRenderContext& renderContext, const CCameraSceneNode& camera);
  NLightBuffer::STextures RenderLightPrePass(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                             CScene& scene, CSceneRenderContext& renderContext,
                                             const CCameraSceneNode& camera, const NGBuffer::STextures& textures,
                                             CLightGatherLightingData& lighting, ETextureFormat diffuseFormat,
                                             ETextureFormat specularFormat, const SSSAOData* obscurance);
  void RenderInstance(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, CScene& scene,
                      CSceneRenderContext& renderContext, const CCameraSceneNode& camera, CClearTargets clear,
                      const NGBuffer::STextures& textures, const NLightBuffer::STextures& light) const;

private:
  const NGBuffer::STextures& InitializeGBufferTextures(CGraphicsDeviceContext& context,
                                                       CGraphicsFrameBufferToken& target);
  const NLightBuffer::STextures& InitializeLightBufferTextures(CGraphicsDeviceContext& context, uint width, uint height,
                                                               ETextureFormat diffuseFormat,
                                                               ETextureFormat specularFormat);

  CRenderPass_Deferred_GBuffer mGBuffer;
  CRenderPass_Deferred_LightPrePass mLightPrePass;
  CRenderPass_Deferred_Instance mInstance;
  rstl::single_ptr< NGBuffer::STextures > mGBufferTextures;
  rstl::single_ptr< NLightBuffer::STextures > mLightBufferTextures;
};
CHECK_SIZEOF(CRenderPass_Deferred, 0x5f8);
