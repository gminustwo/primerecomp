#pragma once

#include "Kyoto/Graphics/CBakedLightingProbeBin.hpp"
#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSceneRenderInstanced.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Materials/CBakedLightingAtlasMaterialLookupData.hpp"
#include "Kyoto/Materials/NMaterialSilhouette.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CModelRenderableDrawContext;
class CScene;
class CSceneNodeMsg;
class CSceneRenderBins;
class CSceneRenderContext;
class CSceneRenderInstanced;
class CSceneRenderInstancedParams;
class CSceneRenderQuery;
class CSceneRenderQueryResult;
class CSceneRenderSort;
class CScopedGraphicsDepthBias;
class IRenderSceneNodeCustomData;
struct SSceneRenderSortEntry;

namespace NRenderDecal {
class CDecalDynamicForwardRenderCommand;
class CDecalForwardRenderCommand;
} // namespace NRenderDecal

// A model in a scene. The names of the fields are guesses.
class CModelSceneNode : public CRenderSceneNode {
public:
  class CSceneRenderInstanceData;
  class CSceneVertexBlendInstanceData;

  CModelSceneNode(CScene& scene, TNodeId id, const CModelSceneNodeCreateData& createData,
                  const rstl::ncrc_ptr< CModelSceneNodeData >& data);
  ~CModelSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void HandleMsg(CScene& scene, const CSceneNodeMsg& msg) override;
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
  float GetDepthBias() const override;

  static CSceneNodeMsg BuildUpdateBakedLightingAtlasLookupMsg(const NBakedLighting::SAtlasLookup& lookup);

  void InitializeBakedLightingMaterialData(const CRenderModel& model);
  void UpdateModelReadiness(CScene& scene);
  void RenderablePreRenderForContext(const CScene& scene, const CSceneRenderContext& renderContext,
                                     CSceneRenderBins& bins);
  void RequestLightProbeIfApplicable(const CSceneRenderContext& renderContext, CSceneRenderBins& bins);
  void AddToUnsortedBin(const CSceneRenderContext& renderContext, uchar lod, CSceneRenderBins& bins);
  bool AddUnsortedToInstancingBin(const CSceneRenderContext& renderContext, uchar lod, CSceneRenderBins& bins);
  void AddSortEntryToBin(CSceneRenderSort& sort, float bias, uchar lod) const;
  void BindUnsortedMaterialData(CModelRenderableDrawContext& drawContext,
                                const CSceneRenderContext& renderContext) const;
  void BindSortedMaterialData(CModelRenderableDrawContext& drawContext,
                              const CSceneRenderContext& renderContext) const;
  void BindBakedLightingMaterialData(CModelRenderableDrawContext& drawContext,
                                     const CSceneRenderContext& renderContext) const;
  void RenderUnsortedMeshes(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                            uint lod) const;
  void RenderSortedMeshes(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                          uint lod) const;
  void ConstructDepthBias(CGraphicsDeviceContext& context,
                          rstl::optional_object< CScopedGraphicsDepthBias >& bias) const;
  void SetupInstanceDataDescription();

  const CRenderModel* GetRenderModel() const;
  const CColor4f& GetInstanceColor() const;
  const CBakedLightingProbeHandle& GetBakedLightingProbeHandle() const;
  const CMaterialInstanceData* GetOverrideData() const;
  void RenderMeshesNoState(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                           EMeshGroup group, uint lod) const;
  void RenderDecalCustom(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                         const NRenderDecal::CDecalForwardRenderCommand& command) const;
  void RenderDecalDynamicCustom(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                const NRenderDecal::CDecalDynamicForwardRenderCommand& command) const;
  void WriteBaseInstancingComponents(NRenderInstanced::CSerializationInfo& info) const;
  template < typename T >
  void AddInstanceToBin(const CSceneRenderContext& renderContext, CSceneRenderInstanced& instanced,
                        const CRenderModel& model, uchar lod) const;

protected:
  CAABox mBounds; // where it was in the last picture
  CModelRenderable mRenderable;
  CModelRenderState mState;
  rstl::single_ptr< CMaterialInstanceData > mOverrideData;
  rstl::optional_object< NRenderInstanced::SInstanceDataDesc > mInstanceDesc; // made when it is needed
  NRenderInstanced::SInstancingSlot mTransformSlot;
  NRenderInstanced::SInstancingSlot mAtlasSlot;
  NRenderInstanced::SInstancingSlot mProbeSlot;
  SRenderDepthBiasOverrideData mDepthBias;
  TMaterialInstanceData_TypedSingle< CBakedLightingAtlasMaterialLookupData > mAtlasData;
  rstl::single_ptr< CMaterialInstanceData > mProbeData;
  CBakedLightingProbeHandle mProbeHandle;
  int mBakedLightingType; // what the copies have: none, 1 the texture, 2 probes
  float mSortBias;
  CModelSceneNodeData::TDataSourceDirtyFlags mDirtyDataSources;
  CModelSceneNodeData::TCommands mCommands;
  CModelSceneNodeData::TCommands mNewCommands;
  uchar mSortType; // NSceneRenderSort::ESortType
  uchar mGBufferFlags;
  bool x2da_0_ : 1;
  bool x2da_1_ : 1;
  bool x2da_2_ : 1;
  bool mAllowInstancing : 1; // in this picture
  bool mHasAtlas : 1;
  bool mUseProbeTexture : 1;
  bool mBestLodOnly : 1;
  bool mHasShell : 1;
  rstl::single_ptr< NMaterialSilhouette::IShellData > mShellData;
};
CHECK_SIZEOF(CModelSceneNode, 0x2e8);
