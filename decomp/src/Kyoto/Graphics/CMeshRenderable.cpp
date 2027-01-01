#include "Kyoto/Graphics/CMeshRenderable.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"

CMeshRenderable::CMeshRenderable(const CTransform4f& xf, const TDrawFlags& flags,
                                 const rstl::ncrc_ptr< CGraphicsVertexBufferToken >& vertexBuffer,
                                 const rstl::ncrc_ptr< CGraphicsIndexBufferToken >& indexBuffer,
                                 const CAABox& bounds,
                                 const rstl::auto_ptr< CMaterialInstanceData >& material,
                                 EPrimitive primitive, uint indexOffset, uint indexCount)
: CRenderable(xf, flags)
, mVertexBuffer(vertexBuffer)
, mIndexBuffer(indexBuffer)
, mMaterial(material)
, mBounds(bounds)
, mPrimitive(primitive)
, mIndexOffset(indexOffset)
, mIndexCount(indexCount)
, mReady(false) {
  mState.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
}

CGraphicsState& CMeshRenderable::State() { return mState; }

const CGraphicsState& CMeshRenderable::GetState() const { return mState; }

void CMeshRenderable::RenderZPass(CGraphicsDeviceContext& context,
                                  const CSceneRenderContext& renderContext) const {
  RenderUnsorted(context, renderContext, nullptr);
}

void CMeshRenderable::RenderUnsorted(CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext,
                                     const CMaterialInstanceData* data) const {
  if (!mReady) {
    mReady = mMaterial->IsReady();
    if (!mReady) {
      return;
    }
  }
  context.BindState(mState);
  context.TransformCache().BindModelToWorld(mTransform);
  CMaterialInstance material;
  material.Append(data);
  material.Append(renderContext.GetMaterialInstance());
  material.Append(mMaterial.get());
  CMaterialExec::DrawIndexedMesh(context, *mVertexBuffer, *mIndexBuffer, material, mPrimitive,
                                 mIndexOffset, mIndexCount, renderContext.GetTechnique());
}

bool CMeshRenderable::IsReadyToRender() const {
  if (!mReady) {
    mReady = mMaterial->IsReady();
  }
  return mReady;
}

void CMeshRenderable::BindState(CGraphicsDeviceContext& context) const {
  context.BindState(mState);
  context.TransformCache().BindModelToWorld(mTransform);
}

void CMeshRenderable::RenderSorted(const CSceneRenderContext&) const {}

const CAABox& CMeshRenderable::GetLocalBounds() const { return mBounds; }

uint CMeshRenderable::GetIndexOffset() const { return mIndexOffset; }

void CMeshRenderable::SetIndexOffset(uint offset) { mIndexOffset = offset; }
