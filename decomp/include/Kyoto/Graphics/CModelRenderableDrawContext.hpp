#pragma once

#include "Kyoto/Graphics/CModelRenderStateMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGraphicsVertexBufferToken;
class CModelRenderState;
class CSceneRenderContext;

// What a node hands to its model to be drawn with. The names of the fields are guesses.
class CModelRenderableDrawContext {
public:
  // Copies are drawn when there is a buffer for them. The custom instance is used for meshes with materials of their
  // own.
  CModelRenderableDrawContext(const CSceneRenderContext* renderContext, const CMaterialInstance* instance,
                              const CMaterialInstance* customInstance, const CModelRenderState* state,
                              const CAABox* bounds, const CGraphicsVertexBufferToken* instances, uint instanceCount,
                              uint firstInstance);

  void AdjustDiffuseColor(const CColor4f& color);
  void AddGBufferFlags(NGBuffer::TRenderFlags flags);

  const CSceneRenderContext* mRenderContext;
  CMaterialInstance mInstance;
  CMaterialInstance mCustomInstance;
  const CModelRenderState* mState;
  CModelRenderStateMaterialInstanceData mStateData;
  rstl::optional_object< CAABox > mBounds;
  const CGraphicsVertexBufferToken* mInstances;
  uint mInstanceCount;
  uint mFirstInstance;
  EMaterialTechnique mTechnique;
  EMaterialTechnique mFallbackTechnique;
  bool mNoDepthFx;
  bool mKeepGfxState;
};
CHECK_SIZEOF(CModelRenderableDrawContext, 0x4a8);
CHECK_OFFSETOF(CModelRenderableDrawContext, mCustomInstance, 0x208);
CHECK_OFFSETOF(CModelRenderableDrawContext, mStateData, 0x410);
CHECK_OFFSETOF(CModelRenderableDrawContext, mBounds, 0x468);
CHECK_OFFSETOF(CModelRenderableDrawContext, mInstances, 0x488);
CHECK_OFFSETOF(CModelRenderableDrawContext, mNoDepthFx, 0x4a0);
