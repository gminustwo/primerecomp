#pragma once

#include "GuiSys/CGuiMorphSpriteSceneNodeProxy.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsFrameBufferToken;
class CGraphicsTextureToken;
class CGraphicsVertexBufferToken;
class CMaterialInstanceData;

namespace NGuiMorphSpriteRender {
class CGuiMorphSpriteRangeRenderCommand;
class CGuiMorphSpriteRenderCommand;
} // namespace NGuiMorphSpriteRender

class CGuiMorphSpriteSceneNode : public CRenderSceneNode {
public:
  CGuiMorphSpriteSceneNode(TNodeId id, const CGuiMorphSpriteSceneNodeCreateData& createData,
                           const rstl::ncrc_ptr< CGuiMorphSpriteSceneNodeData >& data);
  ~CGuiMorphSpriteSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void PreRenderForScene(CScene& scene) override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

private:
  void RenderRanges(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                    const NGuiMorphSpriteRender::CGuiMorphSpriteRangeRenderCommand& command) const;
  void RenderInternal(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                      const NGuiMorphSpriteRender::CGuiMorphSpriteRenderCommand& command, uint firstVertex,
                      uint vertexCount) const;
  // What has been drawn so far, in a texture of its own.
  rstl::ncrc_ptr< CGraphicsTextureToken > CopyFrameBuffer(CGraphicsDeviceContext& context) const;

  // The names are guesses.
  EPrimitive mPrimitive;
  rstl::optional_object< TCachedToken< CGraphicsTextureToken > > mTexture;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mVertices;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  CAABox mBounds; // never set
  bool mZoom;
  mutable CScalableRenderTargetTexture mCopy;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mCopyFrameBuffer;
};
CHECK_SIZEOF(CGuiMorphSpriteSceneNode, 0x310);
