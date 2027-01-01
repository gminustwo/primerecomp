#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CStreamedGeometrySceneNodeProxy.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMaterialInstance;

// What the game's side leaves for the node. The names of the fields are guesses.
class CStreamedGeometrySceneNodeData : public CRenderSceneNodeData {
public:
  CStreamedGeometrySceneNodeData();
  ~CStreamedGeometrySceneNodeData() override {}

  bool mSorted;
  CAABox mBounds;
  rstl::vector< SStreamedGeometryVertex > mVertices;
  rstl::vector< SStreamedGeometryDrawRequest > mDrawRequests;
};
CHECK_SIZEOF(CStreamedGeometrySceneNodeData, 0x78);

// Draws vertices that are new for every picture. The names of the fields are guesses.
class CStreamedGeometrySceneNode : public CRenderSceneNode {
public:
  CStreamedGeometrySceneNode(TNodeId id, const CStreamedGeometrySceneNodeCreateData& createData,
                             const rstl::ncrc_ptr< CStreamedGeometrySceneNodeData >& data);
  ~CStreamedGeometrySceneNode() override;
  void PullTransferData(CScene& scene) override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext,
                                     const SSceneRenderSortEntry& entry) const override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  void Render(CGraphicsDeviceContext& context) const;

protected:
  void RebuildVertexBuffer(CGraphicsDeviceContext& context) const;
  // With another texture or another material than its own when they are given.
  void HandleDrawRequest(CGraphicsDeviceContext& context, const SStreamedGeometryDrawRequest& request,
                         const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                         const CMaterialInstance* material) const;
  void BindDrawRequestState(const SStreamedGeometryDrawRequest& request, CGraphicsDeviceContext& context) const;
  void UnbindDrawRequestState(const SStreamedGeometryDrawRequest& request, CGraphicsDeviceContext& context) const;

  bool mSorted;
  mutable bool mVertexBufferReady; // it has this picture's vertices
  CAABox mBounds;
  rstl::vector< SStreamedGeometryVertex > mVertices;
  rstl::vector< SStreamedGeometryDrawRequest > mDrawRequests;
  mutable uint mVertexBufferSize;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mVertexBuffer;
  rstl::single_ptr< CMaterialInstanceData > mVertexColorMaterial;
  rstl::single_ptr< CMaterialInstanceData > mTextureMaterial;
  rstl::single_ptr< CMaterialInstanceData > mUntransformedTextureMaterial;
};
CHECK_SIZEOF(CStreamedGeometrySceneNode, 0xa0);
