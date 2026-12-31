#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"

#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"

CModelRenderableDrawContext::CModelRenderableDrawContext(const CSceneRenderContext* renderContext,
                                                         const CMaterialInstance* instance,
                                                         const CMaterialInstance* customInstance,
                                                         const CModelRenderState* state, const CAABox* bounds,
                                                         const CGraphicsVertexBufferToken* instances,
                                                         uint instanceCount, uint firstInstance)
: mRenderContext(renderContext)
, mState(state)
, mInstances(instances)
, mInstanceCount(instanceCount)
, mFirstInstance(firstInstance)
, mTechnique(renderContext->mTechnique)
, mFallbackTechnique(renderContext->mFallbackTechnique)
, mNoDepthFx(false)
, mKeepGfxState(false) {
  mInstance.Append(instance);
  mStateData.SetFromRenderState(*state);
  mInstance.Append(&mStateData);
  mCustomInstance.Append(customInstance);
  if (bounds != nullptr) {
    mBounds = *bounds;
  }
}

void CModelRenderableDrawContext::AdjustDiffuseColor(const CColor4f& color) {
  mStateData.AddDiffuseColor(color);
  mInstance.RecacheMasks();
}

void CModelRenderableDrawContext::AddGBufferFlags(NGBuffer::TRenderFlags flags) {
  mStateData.AddGBufferFlags(flags);
  mInstance.RecacheMasks();
}
