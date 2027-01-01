#pragma once

#include "types.h"

class CCameraSceneNode;
class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CScene;
class CSceneRenderContext;

// Draws what the materials of a scene are made of, for the light to be added later.
class CRenderPass_Deferred_GBuffer {
public:
  CRenderPass_Deferred_GBuffer();
  ~CRenderPass_Deferred_GBuffer();

  void Render(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, const CScene& scene,
              CSceneRenderContext& renderContext, const CCameraSceneNode& camera) const;
};
