#pragma once

#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSkyboxSceneNodeProxy.hpp"
#include "Kyoto/Graphics/IRenderSceneNodeCustomData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "types.h"

// Asks the sky to be drawn, at one depth behind everything else.
class CSkyboxRenderCommand : public IRenderSceneNodeCustomData {
public:
  static constexpr int kId = 0; // the name is a guess

  explicit CSkyboxRenderCommand(float depth);
  ~CSkyboxRenderCommand() override;
  int GetId() const override;

  float mDepth; // the name is a guess
};
CHECK_SIZEOF(CSkyboxRenderCommand, 0x10);

// What the game's side leaves for the sky.
class CSkyboxSceneNodeData : public CRenderSceneNodeData {
public:
  CSkyboxSceneNodeData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  CColor4f mColorModulate;
};
CHECK_SIZEOF(CSkyboxSceneNodeData, 0x50);

// A model around the camera, as far away as anything can be. The names of the fields are guesses.
class CSkyboxSceneNode : public CRenderSceneNode {
public:
  CSkyboxSceneNode(CScene& scene, TNodeId id, const CSkyboxSceneNodeCreateData& createData,
                   const rstl::ncrc_ptr< CSkyboxSceneNodeData >& data);
  ~CSkyboxSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;
  void Simulate(CScene& scene, float dt) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

private:
  void UpdateModelReadiness(CScene& scene);

  CAABox mBounds;
  CModelRenderable mRenderable;
  CColor4f mColorModulate;
};
CHECK_SIZEOF(CSkyboxSceneNode, 0x150);
