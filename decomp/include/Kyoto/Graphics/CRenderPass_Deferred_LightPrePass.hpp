#pragma once

#include "Kyoto/Graphics/CRenderPass_ClusteredLightGather.hpp"
#include "Kyoto/Graphics/CRenderPass_Deferred_Ambient.hpp"
#include "Kyoto/Graphics/CRenderPass_Deferred_ScalableAmbientObscurance.hpp"
#include "Kyoto/Graphics/CRenderPass_TiledLightGather.hpp"
#include "types.h"

class CAmbientSourceMaterialData;
class CLightGatherLightingData;
class CLightPrePassLightingData;
class CScene;
class CSceneRenderContext;

// Gathers the light for every pixel. The names of the fields are guesses.
class CRenderPass_Deferred_LightPrePass {
public:
  CRenderPass_Deferred_LightPrePass();
  ~CRenderPass_Deferred_LightPrePass();

  void Render(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, CScene& scene,
              CSceneRenderContext& renderContext, const CCameraSceneNode& camera, const NGBuffer::STextures& textures,
              CLightGatherLightingData& lighting, const SSSAOData* obscurance) const;

private:
  void RenderAmbient(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, CScene& scene,
                     const CCameraSceneNode& camera, const NGBuffer::STextures& textures,
                     CAmbientSourceMaterialData& ambient) const;
  void RenderClusteredLights(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                             const CCameraSceneNode& camera, const NGBuffer::STextures& textures,
                             CMaterialInstanceData& lighting) const;
  void RenderRemainderLights(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                             const CCameraSceneNode& camera, const NGBuffer::STextures& textures,
                             const CLightPrePassLightingData& lighting) const;

  CRenderPass_ClusteredLightGather mClusteredLightGather;
  CRenderPass_TiledLightGather mTiledLightGather;
  CRenderPass_Deferred_ScalableAmbientObscurance mAmbientObscurance;
  CRenderPass_Deferred_Ambient mAmbient;
};
CHECK_SIZEOF(CRenderPass_Deferred_LightPrePass, 0x5d8);
