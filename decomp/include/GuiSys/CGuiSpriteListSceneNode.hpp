#pragma once

#include "GuiSys/CGuiSpriteListSceneNodeProxy.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsTextureToken;
class CGraphicsVertexBufferToken;
class CMaterialInstanceData;

class CGuiSpriteListSceneNode : public CRenderSceneNode {
public:
  CGuiSpriteListSceneNode(TNodeId id, const CGuiSpriteListSceneNodeCreateData& createData,
                          const rstl::ncrc_ptr< CGuiSpriteListSceneNodeData >& data);
  ~CGuiSpriteListSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void PreRenderForScene(CScene& scene) override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

private:
  // The names are guesses.
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mInstances;
  int mInstanceStride;
  TCachedToken< CGraphicsTextureToken > mTexture;
  CGuiSpriteListSceneNodeData mSpriteData;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mQuad;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  CAABox mBounds;
  int mNumSprites;
};
CHECK_SIZEOF(CGuiSpriteListSceneNode, 0xf0);
