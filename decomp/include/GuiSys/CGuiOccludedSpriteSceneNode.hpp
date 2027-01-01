#pragma once

#include "GuiSys/CGuiOccludedSpriteSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// What both sides exchange: the points for the next picture, and what became of older ones. The names of the fields of
// both classes are guesses.
class CGuiOccludedSpriteSceneNodeData : public CRenderSceneNodeData {
public:
  explicit CGuiOccludedSpriteSceneNodeData(uint maxInstances);
  ~CGuiOccludedSpriteSceneNodeData() override;

  rstl::vector< NGuiOccludedSprite::SOcclusionInstance, NGuiOccludedSprite::TAllocator > mInstances;
};
CHECK_SIZEOF(CGuiOccludedSpriteSceneNodeData, 0x50);

class CGuiOccludedSpriteSceneNode : public CRenderSceneNode {
public:
  CGuiOccludedSpriteSceneNode(TNodeId id, const CGuiOccludedSpriteSceneNodeCreateData& createData,
                              const rstl::ncrc_ptr< CGuiOccludedSpriteSceneNodeData >& data);
  ~CGuiOccludedSpriteSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

private:
  rstl::vector< NGuiOccludedSprite::SOcclusionInstance, NGuiOccludedSprite::TAllocator > mInstances; // to be asked about now
  rstl::vector< NGuiOccludedSprite::SOcclusionInstance, NGuiOccludedSprite::TAllocator > mPrevious;  // these have answers
};
CHECK_SIZEOF(CGuiOccludedSpriteSceneNode, 0x58);
