#pragma once

#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CRenderable.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CSceneRenderContext;

// A part of a mesh with its own material and state.
class CMeshRenderable : public CRenderable {
public:
  CMeshRenderable(const CTransform4f& xf, const TDrawFlags& flags,
                  const rstl::ncrc_ptr< CGraphicsVertexBufferToken >& vertexBuffer,
                  const rstl::ncrc_ptr< CGraphicsIndexBufferToken >& indexBuffer,
                  const CAABox& bounds, const rstl::auto_ptr< CMaterialInstanceData >& material,
                  EPrimitive primitive, uint indexOffset, uint indexCount);
  const CAABox& GetLocalBounds() const override;

  CGraphicsState& State();
  const CGraphicsState& GetState() const;

  void RenderZPass(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext) const;
  // With other data before its own.
  void RenderUnsorted(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                      const CMaterialInstanceData* data) const;
  void RenderSorted(const CSceneRenderContext& renderContext) const; // does nothing
  bool IsReadyToRender() const;
  void BindState(CGraphicsDeviceContext& context) const;

  uint GetIndexOffset() const;
  void SetIndexOffset(uint offset);

private:
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mVertexBuffer;
  rstl::ncrc_ptr< CGraphicsIndexBufferToken > mIndexBuffer;
  rstl::auto_ptr< CMaterialInstanceData > mMaterial;
  CGraphicsState mState;
  CAABox mBounds;
  EPrimitive mPrimitive;
  uint mIndexOffset;
  uint mIndexCount;
  mutable bool mReady; // its material is
};
CHECK_SIZEOF(CMeshRenderable, 0x1b0);
