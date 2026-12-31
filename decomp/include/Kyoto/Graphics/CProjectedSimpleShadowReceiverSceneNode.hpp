#pragma once

#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Graphics/CProjectedSimpleShadowReceiverSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMaterialTextureTokenPtrData;
class CProjectedSimpleShadowMaterialData;

// What the game's side leaves for the receiver.
class CProjectedSimpleShadowReceiverSceneNodeData : public CRenderSceneNodeData {
public:
  CProjectedSimpleShadowReceiverSceneNodeData();
  ~CProjectedSimpleShadowReceiverSceneNodeData() override;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  rstl::vector< SProjectedSimpleShadowCasterData > mCasters;
};
CHECK_SIZEOF(CProjectedSimpleShadowReceiverSceneNodeData, 0x50);

// The names of the fields are guesses.
class CProjectedSimpleShadowReceiverSceneNode : public CRenderSceneNode {
public:
  CProjectedSimpleShadowReceiverSceneNode(CScene& scene, TNodeId id,
                                          const CProjectedSimpleShadowReceiverSceneNodeCreateData& createData,
                                          const rstl::ncrc_ptr< CProjectedSimpleShadowReceiverSceneNodeData >& data);
  ~CProjectedSimpleShadowReceiverSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;
  void Simulate(CScene& scene, float dt) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  const CMaterialInstanceData* GetOverrideData() const; // null until it is ready

private:
  CAABox mBounds;
  rstl::vector< SProjectedSimpleShadowCasterData > mCasters;
  CModelRenderable mRenderable;
  CModelRenderState mState;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  CProjectedSimpleShadowMaterialData* mShadowData; // the material's, as the next
  CMaterialTextureTokenPtrData* mTextureData;
  SRenderDepthBiasOverrideData mDepthBias;
};
CHECK_SIZEOF(CProjectedSimpleShadowReceiverSceneNode, 0x1b8);
