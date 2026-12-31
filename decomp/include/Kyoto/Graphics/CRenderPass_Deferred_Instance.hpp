#pragma once

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "types.h"

class CCameraSceneNode;
class CGraphicsFrameBufferToken;
class CScene;
class CSceneRenderContext;

namespace NLightBuffer {
struct STextures;
}

// Draws a scene again, with the light that was gathered for it.
class CRenderPass_Deferred_Instance {
public:
  CRenderPass_Deferred_Instance();
  ~CRenderPass_Deferred_Instance();

  void Render(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, CScene& scene,
              CSceneRenderContext& renderContext, const CCameraSceneNode& camera, CClearTargets clear,
              const NLightBuffer::STextures& light) const;
};
