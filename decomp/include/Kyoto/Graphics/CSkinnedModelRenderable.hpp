#pragma once

#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CMaterialInstanceOverrideCache.hpp"
#include "Kyoto/Graphics/CModelDataSourceStorage.hpp"
#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Graphics/CRenderSkinnedModel.hpp"
#include "Kyoto/Graphics/CRenderable.hpp"
#include "Kyoto/Graphics/TReadyModelToken.hpp"
#include "Kyoto/Materials/CSkinningMaterialData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CModelRenderState;

// The same as CModelRenderable for a model with bones. The names of the fields are guesses.
class CSkinnedModelRenderable : public CRenderable {
public:
  typedef CModelRenderable::TRenderPasses TRenderPasses;

  CSkinnedModelRenderable(const CTransform4f& xf, IObjectStore& store, const CObjectId& model,
                          const CObjectId& requester, const CModelRenderState& state, bool localBounds);
  ~CSkinnedModelRenderable() override;
  const CAABox& GetLocalBounds() const override;
  CAABox GetBounds() const override;

  void UpdateModelReadiness(CScene& scene, IMeshDataInjector* injector);
  void UpdateAnimRenderData(CGraphicsDeviceContext& context, const CAnimRenderDataRef& data);

  void Simulate(float dt);
  void PreRenderForFirstVisible(const CScene& scene);
  void PreRenderForContext(const CScene& scene, const CSceneRenderContext& renderContext, CSceneRenderBins& bins);

  bool HasUnsortedMeshes(uint lod) const;
  bool HasSortedMeshes(uint lod) const;
  uint PickLodLevel(const CSceneRenderContext& renderContext, const CAABox& bounds) const;
  bool AllowInstancedRenderForContext(const CSceneRenderContext& renderContext) const;
  bool AllowInstancedRenderForFrame() const;

  const CRenderSkinnedModel* GetSkinnedModel() const; // null until it is ready
  inline bool IsReady() const { return mModel.Get() != nullptr; } // the name is a guess
  inline bool HasSwitchedMeshes() const { return mHasSwitchedMeshes; }                          // the same
  inline uint GetMeshStates() const {                                              // the same
    return mAnimData.Get() != nullptr && mAnimData.Get()->GetStates() != nullptr ? mAnimData.Get()->GetStates()[0]
                                                                                 : 0xffffffff;
  }
  inline void SetLocalBounds(bool local) { mLocalBounds = local; }                 // the same
  const CSkinningMaterialData* GetSkinningData() const;
  const CModelDataSourceStorage& GetModelDataStorage() const;
  CModelDataSourceStorage& ModelDataStorage();
  void ProcessModelDataStorageCommand(const IModelDataSourceInstanceCommand& command);
  void ProcessModelDataStorageCommands(
      const rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& commands);
  void ConsumeAndClearMaterialVariableData(rstl::vector< NMaterialInstance::CVariableData >& data);

  void RenderZPassMeshes(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                         uint lod) const;
  void RenderUnsorted(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext, uint lod) const;
  void RenderSmooth(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext, uint lod,
                    NModelFormat::EMeshClass meshClass) const;
  void RenderSorted(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext, uint lod) const;
  void RenderMeshesNoState(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                           EMeshGroup group, uint lod, const CMaterialInstance* instance) const;

private:
  void RenderSingleMesh(CGraphicsDeviceContext& context, const CRenderSkinnedModel& model,
                        const CModelRenderableDrawContext& drawContext, ushort mesh, CMaterialInstance& instance) const;
  void RenderSortedMeshesDepthOnly(CGraphicsDeviceContext& context, const CRenderSkinnedModel& model,
                                   const CModelRenderableDrawContext& drawContext, uint states, uint lod) const;
  void RenderUnsortedMeshesDepthOnly(CGraphicsDeviceContext& context, const CRenderSkinnedModel& model,
                                     const CModelRenderableDrawContext& drawContext, uint states, uint lod) const;
  void RenderMeshGroupAsForcedSorted(CGraphicsDeviceContext& context, const CRenderSkinnedModel& model,
                                     const CModelRenderableDrawContext& drawContext, const CAABox& bounds, uint states,
                                     uint lod, EMeshGroup group) const;
  void RenderMeshInstanced(CGraphicsDeviceContext& context, const CRenderModel& model, const CRenderMesh& mesh,
                           const SMaterialDrawInfo& info) const;
  void RenderMesh(CGraphicsDeviceContext& context, const CRenderModel& model, const CRenderMesh& mesh,
                  const SMaterialDrawInfo& info) const;
  TRenderPasses BuildValidInstancingPassMask() const;
  bool UpdateOverrideVertexBuffers(CGraphicsDeviceContext& context, const CRenderSkinnedModel& model);
  const SVertexDataComponent* GetVertexComponentWithFormat(const CGraphicsVertexBufferToken& buffer,
                                                           EVertexComponent component,
                                                           EVertexDataFormat format) const;

  TReadyModelToken< CRenderSkinnedModel > mModel;
  CRenderModel::TVertexBuffers mSkinnedBuffers; // when the vertices are bent before they are drawn
  rstl::single_ptr< CMaterialInstanceData > mSkinningInstanceData;
  CSkinningMaterialData* mSkinningData; // in the one before
  CAnimRenderDataRef mAnimData;
  CModelDataSourceStorage mDataSources;
  CMaterialInstanceOverrideCache mMaterialOverrides;
  TRenderPasses mInstancingPasses;
  bool mUseSkinnedBuffers;
  bool mHasSwitchedMeshes;
  bool mLocalBounds; // the character's bounds are relative to the model
};
CHECK_SIZEOF(CSkinnedModelRenderable, 0x118);
