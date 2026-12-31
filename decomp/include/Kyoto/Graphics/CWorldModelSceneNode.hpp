#pragma once

#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CWorldModelRenderable.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

namespace NRenderDecal {
class CDecalForwardRenderCommand;
}

// A room's own model in a scene. The names of the fields are guesses.
class CWorldModelSceneNode : public CRenderSceneNode {
public:
  CWorldModelSceneNode(CScene& scene, TNodeId id, const CModelSceneNodeCreateData& createData,
                       const rstl::ncrc_ptr< CModelSceneNodeData >& data);
  ~CWorldModelSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;
  void Simulate(CScene& scene, float dt) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext,
                                     const SSceneRenderSortEntry& entry) const override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  void RenderZPass(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                   const SSceneRenderSortEntry& entry) const override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  void RenderDecalCustom(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                         const NRenderDecal::CDecalForwardRenderCommand& command) const;

protected:
  CAABox mBounds; // where it was in the last picture
  CWorldModelRenderable mRenderable;
  CModelRenderState mState;
  uchar mGBufferFlags;
};
CHECK_SIZEOF(CWorldModelSceneNode, 0x210);
