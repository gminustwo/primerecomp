#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CHeightfieldSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Terrain/NTerrainUtils.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CHeightfieldMaterialData;

// What the game's side leaves for the ground.
class CHeightfieldSceneNodeData : public CRenderSceneNodeData {
public:
  CHeightfieldSceneNodeData();
  ~CHeightfieldSceneNodeData() override;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  CFrustumPlanes mCameraFrustum;
  CTransform4f mHeightfieldTransform;
  float mMetersPerSample;
  float mElevationMin;
  float mElevationRange;
  bool mShouldDraw;
};
CHECK_SIZEOF(CHeightfieldSceneNodeData, 0x150);

// A flat grid that the material lifts. The names of the fields are guesses.
class CHeightfieldSceneNode : public CRenderSceneNode {
public:
  CHeightfieldSceneNode(TNodeId id, const CHeightfieldSceneNodeCreateData& createData,
                        const rstl::ncrc_ptr< CHeightfieldSceneNodeData >& data);
  ~CHeightfieldSceneNode() override;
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
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

private:
  NTerrainUtils::TMeshBuffers mGrid; // made when it is first drawn
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  CHeightfieldMaterialData* mMaterialData; // the material's
  CAABox mBounds;
  float mMetersPerSample;
  float mElevationMin;
  float mElevationRange;
  CFrustumPlanes mCameraFrustum;
  CTransform4f mTransform;
  int mSampleCount; // on each side
  TCachedToken< CGraphicsTextureToken > mHeightMap;
  bool mShouldDraw;
};
CHECK_SIZEOF(CHeightfieldSceneNode, 0x1b0);
