#pragma once

#include "Kyoto/Graphics/CLavaFlowSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Lava that flows over a model. The names of the fields are guesses.
class CLavaFlowSceneNode final : public CRenderSceneNode {
public:
  CLavaFlowSceneNode(CScene& scene, TNodeId id, const CLavaFlowSceneNodeCreateData& createData,
                     const rstl::ncrc_ptr< CLavaFlowSceneNodeData >& data);
  ~CLavaFlowSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void Simulate(CScene& scene, float dt) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext,
                                     const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

private:
  void SetupMaterialData(const CLavaFlowSceneNodeCreateData& createData);
  void UpdateModelReadiness(CScene& scene);
  void UpdateMaterialReadiness();

  CModelRenderable mModel;
  CAABox mBounds;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  float mTime; // in the period
  float mPeriod;
  float x150_;
  float x154_;
  float x158_;
  bool mMaterialReady : 1;
};
CHECK_SIZEOF(CLavaFlowSceneNode, 0x160);
