#pragma once

#include "Kyoto/Graphics/CFogVolumeSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CFogVolumeMaterialData;
class CMaterialTextureRawData;

// The names of the fields are guesses.
class CFogVolumeSceneNodeData : public CRenderSceneNodeData {
public:
  CFogVolumeSceneNodeData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  CColor4f mFogColor;
  float mFogColorIntensity;
};
CHECK_SIZEOF(CFogVolumeSceneNodeData, 0x58);

// Fog in a model: the denser, the deeper one looks into it.
class CFogVolumeSceneNode : public CRenderSceneNode {
public:
  CFogVolumeSceneNode(CScene& scene, TNodeId id, const CFogVolumeSceneNodeCreateData& createData,
                      const rstl::ncrc_ptr< CFogVolumeSceneNodeData >& data);
  ~CFogVolumeSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void HandleMsg(CScene& scene, const CSceneNodeMsg& msg) override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;
  void Simulate(CScene& scene, float dt) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  static CSceneNodeMsg BuildBlendDensitySplineMsg(const SFogDensitySplineBlendParams& params);

private:
  bool UpdateDensitySplineFromBlend(CGraphicsDeviceContext& context, const SFogDensitySplineBlendParams& params);
  void UpdateDirtyStatusAndContextFlags(CSceneRenderBins& bins);

  CAABox mBounds;
  CModelRenderable mRenderable;
  rstl::single_ptr< CMaterialInstanceData > mFogParams;
  rstl::single_ptr< CMaterialInstanceData > mFogColors;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  rstl::single_ptr< CMaterialInstanceData > mDepthFxMaterial;
  rstl::single_ptr< CMaterialInstanceData > mAdditiveDepthFxMaterial;
  CMaterialTextureRawData* mDepthTextureData; // these two belong to the material
  CFogVolumeMaterialData* mVolumeData;
  rstl::ncrc_ptr< CGraphicsTextureToken > mDensityRamp;
  CVector3f mTextureVelocity;
  float mTime;
  bool mRenderOnce;
  bool mDirty;
  bool mUniversalBounds;
  uint mRenderTargetsLostId;
};
CHECK_SIZEOF(CFogVolumeSceneNode, 0x1a0);
