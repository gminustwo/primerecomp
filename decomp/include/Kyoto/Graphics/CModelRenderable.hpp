#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CMaterialInstanceOverrideCache.hpp"
#include "Kyoto/Graphics/CModelDataSourceStorage.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CRenderable.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/TReadyModelToken.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsStorageBufferToken;
class CModelRenderableDrawContext;
class CSceneRenderBins;
class IObjectStore;

namespace NMaterialFormat {
class CMaterialResourceToken;
}

// Adds data to a model's materials when they are put together. What it is asked with is a guess.
class IMeshDataInjector {
public:
  virtual ~IMeshDataInjector();
  virtual void InjectMeshData(CMeshMaterialInstanceDataFramework& materials, const CRenderMesh& mesh) = 0;
};

// Where the graphics card finds how many copies it draws. The names are guesses.
class CModelRenderableIndirectDrawContext {
public:
  const CGraphicsStorageBufferToken* mBuffer;
  uint mOffset;
  uint mCount;
  uint mStride;
};
CHECK_SIZEOF(CModelRenderableIndirectDrawContext, 0x18);

// A model at a place, with its own data sources and changes to its materials. The names of the fields are guesses.
class CModelRenderable : public CRenderable {
public:
  // The passes in which copies can be drawn together.
  typedef rstl::enum_bit_field< CSceneRenderContext::ERenderPass, uint,
                                 CSceneRenderContext::ERenderPass(32) > TRenderPasses;
  typedef rstl::enum_bit_field< EVertexComponent, uint, EVertexComponent(32) > TVertexComponents;

  CModelRenderable(const CTransform4f& xf, IObjectStore& store, const CObjectId& model, const CObjectId& requester);
  CModelRenderable(const CTransform4f& xf, const TCachedToken< CRenderModel >& model);
  ~CModelRenderable() override;
  const CAABox& GetLocalBounds() const override;

  // Whether it can be drawn. Has to be asked again until it can.
  void UpdateModelReadiness(CScene& scene, IMeshDataInjector* injector);

  void Simulate(float dt);
  void PreRenderForFirstVisible(const CScene& scene);
  void PreRenderForContext(const CScene& scene, const CSceneRenderContext& renderContext, CSceneRenderBins& bins);

  bool GetInstanceHasStorage(CFourCC type) const;
  bool HasUnsortedMeshes(uint lod) const;
  bool HasSortedMeshes(uint lod) const;
  uint PickLodLevel(const CSceneRenderContext& renderContext, const CAABox& bounds) const;
  bool VertexBuffersHaveData(TVertexComponents components) const; // whether each has all of them
  bool AllowInstancedRenderForContext(const CSceneRenderContext& renderContext) const;
  bool AllowInstancedRenderForFrame() const;

  const CRenderModel* GetRenderModel() const; // null until it is ready
  inline bool IsReady() const { return mModel.Get() != nullptr; } // the name is a guess
  const CModelDataSourceStorage& GetModelDataStorage() const;
  CModelDataSourceStorage& ModelDataStorage();
  void ProcessModelDataStorageCommand(const IModelDataSourceInstanceCommand& command);
  void ProcessModelDataStorageCommands(
      const rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& commands);
  void ConsumeAndClearMaterialVariableData(rstl::vector< NMaterialInstance::CVariableData >& data);

  void RenderZPassMeshes(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                         uint lod) const;
  void RenderUnsorted(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext, uint lod) const;
  void RenderSorted(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext, uint lod) const;
  // Only the materials are bound, and whether a mesh has two sides.
  void RenderMeshesNoState(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                           EMeshGroup group, uint lod) const;
  void RenderAllNoState(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                        uint lod) const;
  void RenderGroupWithMaterialResourceNoState(CGraphicsDeviceContext& context,
                                              CModelRenderableDrawContext& drawContext,
                                              const NMaterialFormat::CMaterialResourceToken& material,
                                              EMeshGroup group, uint lod) const;
  void RenderMeshInstancedIndirect(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                                   const CModelRenderableIndirectDrawContext& indirect, const CAABox& bounds,
                                   ushort mesh) const;

private:
  void RenderSingleMesh(CGraphicsDeviceContext& context, const CRenderModel& model,
                        const CModelRenderableDrawContext& drawContext, uint mesh, CMaterialInstance& instance) const;
  void RenderSortedMeshesDepthOnly(CGraphicsDeviceContext& context, const CRenderModel& model,
                                   const CModelRenderableDrawContext& drawContext, uint lod) const;
  void RenderUnsortedMeshesDepthOnly(CGraphicsDeviceContext& context, const CRenderModel& model,
                                     const CModelRenderableDrawContext& drawContext, uint lod) const;
  void RenderMeshGroupAsForcedSorted(CGraphicsDeviceContext& context, const CRenderModel& model,
                                     const CModelRenderableDrawContext& drawContext, const CAABox& bounds, uint lod,
                                     EMeshGroup group) const;
  void RenderSingleMeshIndirect(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                                const CModelRenderableIndirectDrawContext& indirect, const CRenderModel& model,
                                uint mesh, CMaterialInstance& instance) const;
  void RenderMeshInstanced(CGraphicsDeviceContext& context, const CRenderModel& model, const CRenderMesh& mesh,
                           const SMaterialDrawInfo& info) const;
  void RenderMesh(CGraphicsDeviceContext& context, const CRenderModel& model, const CRenderMesh& mesh,
                  const SMaterialDrawInfo& info) const;
  TRenderPasses BuildValidInstancingPassMask() const;

  TReadyModelToken< CRenderModel > mModel;
  CModelDataSourceStorage mDataSources;
  CMaterialInstanceOverrideCache mMaterialOverrides;
  TRenderPasses mInstancingPasses;
};
CHECK_SIZEOF(CModelRenderable, 0xf0);
