#include "Kyoto/Graphics/CModelRenderable.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawHelper.hpp"
#include "Kyoto/Graphics/CRenderableModelDataSourceOwner.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CScopedInverseExposureOverride.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

namespace {
// Calls draw for each mesh that the picture wants.
template < typename TDraw >
inline void ForEachMesh(const CRenderModel& model, const CSceneRenderContext& renderContext, uint lod,
                        EMeshGroup group, TDraw draw) {
  for (const ushort mesh : model.GetMeshes(lod, group)) {
    if (renderContext.mQuery->MeshDrawFilterCheck(model.GetMeshes()[mesh].GetFlags())) {
      draw(mesh);
    }
  }
}

// Whether something can be seen through the whole model.
inline bool IsForcedSorted(const CModelRenderState& state) {
  return (state.mOverrides & CModelRenderState::kOM_ForceSorted) != 0 ||
         ((state.mOverrides & CModelRenderState::kOM_Color) != 0 && state.mColor.GetAlpha() < 1.f);
}

inline bool BindInstances(CGraphicsDeviceContext& context, const CGraphicsVertexBufferToken& vertexBuffer,
                          const SMaterialDrawInfo& info) {
  if (info.mInstances.mBuffer != nullptr) {
    SVertexBufferBindLayout layout;
    layout.mBuffers[0] = SVertexBufferBindDesc(&vertexBuffer);
    layout.mBuffers[1] = info.mInstances;
    return context.BindVertexBuffer(layout, info.mFirstInstance);
  }
  if (info.mInstances.mVertexBuffer != nullptr) {
    return context.BindVertexBuffer(vertexBuffer, *info.mInstances.mVertexBuffer, info.mFirstInstance);
  }
  return true;
}
} // namespace

CModelRenderable::CModelRenderable(const CTransform4f& xf, IObjectStore& store, const CObjectId& model,
                                   const CObjectId& requester)
: CRenderable(xf, TDrawFlags())
, mModel(TCachedToken< CRenderModel >(store.GetObj(NModelFormat::build_model_tag(model, requester))))
, mMaterialOverrides(rstl::vector< SBindingOverrideEntry >()) {}

CModelRenderable::CModelRenderable(const CTransform4f& xf, const TCachedToken< CRenderModel >& model)
: CRenderable(xf, TDrawFlags())
, mModel(model)
, mMaterialOverrides(rstl::vector< SBindingOverrideEntry >()) {}

CModelRenderable::~CModelRenderable() {}

void CModelRenderable::Simulate(float dt) {
  if (GetRenderModel() != nullptr) {
    CRenderableModelDataSourceOwner owner(*this, mDataSources);
    mDataSources.Simulate(owner, dt);
  }
}

bool CModelRenderable::GetInstanceHasStorage(CFourCC type) const {
  return GetRenderModel() != nullptr && mDataSources.HasAnyOf({type});
}

bool CModelRenderable::HasUnsortedMeshes(uint lod) const {
  const CRenderModel* model = GetRenderModel();
  return model != nullptr && model->GetMeshes(lod, kMG_Unsorted).size() != 0;
}

bool CModelRenderable::HasSortedMeshes(uint lod) const {
  const CRenderModel* model = GetRenderModel();
  return model != nullptr && model->GetMeshes(lod, kMG_Sorted).size() != 0;
}

void CModelRenderable::PreRenderForFirstVisible(const CScene& scene) {
  CRenderableModelDataSourceOwner owner(*this, mDataSources);
  mDataSources.PreRenderForFirstVisible(scene, owner);
}

void CModelRenderable::PreRenderForContext(const CScene& scene, const CSceneRenderContext& renderContext,
                                           CSceneRenderBins& bins) {
  CRenderableModelDataSourceOwner owner(*this, mDataSources);
  mDataSources.PreRenderForContext(scene, renderContext, owner);
  if (const CRenderModel* model = GetRenderModel()) {
    CModelRenderUtil::SetupPreRenderForContextFlags(bins, model->GetMaterialCache().GetTraits());
  }
}

void CModelRenderable::RenderZPassMeshes(CGraphicsDeviceContext& context,
                                         const CModelRenderableDrawContext& drawContext, uint lod) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  CModelRenderableDrawHelper helper(context, drawContext);
  ForEachMesh(*model, *drawContext.mRenderContext, lod, kMG_Unsorted, [&](ushort mesh) {
    helper.SetupStateForMesh_Unsorted(*model, mesh, true);
    RenderSingleMesh(context, *model, drawContext, mesh, helper.Instance());
  });
}

void CModelRenderable::RenderSingleMesh(CGraphicsDeviceContext& context, const CRenderModel& model,
                                        const CModelRenderableDrawContext& drawContext, uint meshIndex,
                                        CMaterialInstance& instance) const {
  const CRenderMesh& mesh = model.GetMeshes()[meshIndex];
  const CMaterialInstance::SMaterialInstanceLinkState links = instance.GetState();
  instance.Append(&mDataSources.GetMeshMaterialData()[meshIndex]);
  instance.Append(mMaterialOverrides.GetMaterialInstanceData(mesh.GetMaterialIndex()));

  SMaterialDrawInfo info(drawContext.mTechnique, drawContext.mRenderContext->mPass, drawContext.mInstances,
                         drawContext.mInstanceCount, drawContext.mFirstInstance);
  info.SetIndexData(mesh.GetFirstIndex(), mesh.GetIndexCount());
  info.SetVertexData(model.GetVertexBuffer(mesh).GetVertexCount());
  const CMaterial* material =
      model.SetupMaterialForRenderMesh(context, mesh, instance, &drawContext.mCustomInstance,
                                       drawContext.mRenderContext->mFallbackTechnique, info);
  if (material != nullptr) {
    if (info.IsInstanced()) {
      RenderMeshInstanced(context, model, mesh, info);
    } else {
      RenderMesh(context, model, mesh, info);
    }
    material->DetachMaterial(context, info);
  }
  instance.RestoreState(links);
}

void CModelRenderable::RenderUnsorted(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                                      uint lod) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  CModelRenderableDrawHelper helper(context, drawContext);
  const EMeshGroup group =
      drawContext.mRenderContext->mRenderPass == CSceneRenderContext::kRP_2 ? kMG_Shadow : kMG_Unsorted;
  ForEachMesh(*model, *drawContext.mRenderContext, lod, group, [&](ushort mesh) {
    helper.SetupStateForMesh_Unsorted(*model, mesh, drawContext.mRenderContext->mPass != 5);
    RenderSingleMesh(context, *model, drawContext, mesh, helper.Instance());
  });
}

void CModelRenderable::RenderSorted(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                                    uint lod) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  const CAABox bounds = GetLocalBounds().GetTransformedAABox(mTransform);
  const CModelRenderState& state = *drawContext.mState;
  if (IsForcedSorted(state)) {
    if ((state.mOverrides & CModelRenderState::kOM_UnsortedDepthFirst) != 0) {
      RenderUnsortedMeshesDepthOnly(context, *model, drawContext, lod);
    }
    {
      CScopedInverseExposureOverride exposure(context, drawContext.mRenderContext->mTonemapParams.GetInverseExposure(
                                                           EExposureUsage(0)));
      RenderMeshGroupAsForcedSorted(context, *model, drawContext, bounds, lod, kMG_Unsorted);
    }
    if ((state.mOverrides & CModelRenderState::kOM_SortedDepthFirst) != 0) {
      RenderSortedMeshesDepthOnly(context, *model, drawContext, lod);
    }
    RenderMeshGroupAsForcedSorted(context, *model, drawContext, bounds, lod, kMG_Sorted);
  } else {
    if ((state.mOverrides & CModelRenderState::kOM_SortedDepthFirst) != 0) {
      RenderSortedMeshesDepthOnly(context, *model, drawContext, lod);
    }
    CModelRenderableDrawHelper helper(context, drawContext);
    for (const ushort mesh : model->GetMeshes(lod, kMG_Sorted)) {
      const NModelFormat::EMeshClass meshClass = model->GetMeshClass(mesh);
      if (helper.IsSortedMeshClass(meshClass) &&
          drawContext.mRenderContext->mQuery->MeshDrawFilterCheck(model->GetMeshes()[mesh].GetFlags())) {
        helper.SetupStateForMesh_Sorted(meshClass, model->IsMeshTwoSided(mesh), bounds);
        RenderSingleMesh(context, *model, drawContext, mesh, helper.Instance());
      }
    }
  }
}

void CModelRenderable::RenderSortedMeshesDepthOnly(CGraphicsDeviceContext& context, const CRenderModel& model,
                                                   const CModelRenderableDrawContext& drawContext, uint lod) const {
  if (model.GetMeshes(lod, kMG_Sorted).size() == 0) {
    return;
  }
  CModelRenderableDrawHelper helper(context, drawContext);
  helper.SetupDepthWrite(kDWE_Enabled);
  CModelRenderUtil::DisableColorWrite(context);
  ForEachMesh(model, *drawContext.mRenderContext, lod, kMG_Sorted, [&](ushort mesh) {
    helper.SetupStateForMesh_Unsorted(NModelFormat::kMC_Opaque, model.IsMeshTwoSided(mesh),
                                      model.GetMeshes()[mesh].GetFlags().Has(kMF_VertexBlend));
    RenderSingleMesh(context, model, drawContext, mesh, helper.Instance());
  });
  CModelRenderUtil::EnableColorWrite(context);
}

void CModelRenderable::RenderUnsortedMeshesDepthOnly(CGraphicsDeviceContext& context, const CRenderModel& model,
                                                     const CModelRenderableDrawContext& drawContext, uint lod) const {
  if (model.GetMeshes(lod, kMG_Unsorted).size() == 0) {
    return;
  }
  const CSceneRenderContext* renderContext = drawContext.mRenderContext;
  CModelRenderableDrawContext depthContext(renderContext, renderContext->mMaterialInstance,
                                           renderContext->mFallbackMaterialInstance, drawContext.mState, nullptr,
                                           nullptr, 1, 0);
  depthContext.mTechnique = EMaterialTechnique(1);
  CModelRenderableDrawHelper helper(context, depthContext);
  helper.SetupDepthWrite(kDWE_Enabled);
  CModelRenderUtil::DisableColorWrite(context);
  ForEachMesh(model, *depthContext.mRenderContext, lod, kMG_Unsorted, [&](ushort mesh) {
    helper.SetupStateForMesh_Unsorted(NModelFormat::kMC_Opaque, model.IsMeshTwoSided(mesh),
                                      model.GetMeshes()[mesh].GetFlags().Has(kMF_VertexBlend));
    RenderSingleMesh(context, model, depthContext, mesh, helper.Instance());
  });
  CModelRenderUtil::EnableColorWrite(context);
}

void CModelRenderable::RenderMeshGroupAsForcedSorted(CGraphicsDeviceContext& context, const CRenderModel& model,
                                                     const CModelRenderableDrawContext& drawContext,
                                                     const CAABox& bounds, uint lod, EMeshGroup group) const {
  if (model.GetMeshes(lod, group).size() == 0) {
    return;
  }
  CModelRenderableDrawHelper helper(context, drawContext);
  ForEachMesh(model, *drawContext.mRenderContext, lod, group, [&](ushort mesh) {
    helper.SetupStateForMesh_ForcedSorted(model.GetMeshClass(mesh), model.IsMeshTwoSided(mesh), bounds);
    RenderSingleMesh(context, model, drawContext, mesh, helper.Instance());
  });
}

void CModelRenderable::RenderMeshesNoState(CGraphicsDeviceContext& context,
                                           const CModelRenderableDrawContext& drawContext, EMeshGroup group,
                                           uint lod) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  CModelRenderableDrawHelper helper(context, drawContext);
  ForEachMesh(*model, *drawContext.mRenderContext, lod, group, [&](ushort mesh) {
    helper.SetupTwoSidedState(model->IsMeshTwoSided(mesh));
    RenderSingleMesh(context, *model, drawContext, mesh, helper.Instance());
  });
}

void CModelRenderable::RenderAllNoState(CGraphicsDeviceContext& context,
                                        const CModelRenderableDrawContext& drawContext, uint lod) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  CModelRenderableDrawHelper helper(context, drawContext);
  ForEachMesh(*model, *drawContext.mRenderContext, lod, kMG_All, [&](ushort mesh) {
    helper.SetupTwoSidedState(model->IsMeshTwoSided(mesh));
    RenderSingleMesh(context, *model, drawContext, mesh, helper.Instance());
  });
}

void CModelRenderable::RenderGroupWithMaterialResourceNoState(CGraphicsDeviceContext& context,
                                                              CModelRenderableDrawContext& drawContext,
                                                              const NMaterialFormat::CMaterialResourceToken& material,
                                                              EMeshGroup group, uint lod) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  ForEachMesh(*model, *drawContext.mRenderContext, lod, group, [&](ushort meshIndex) {
    const CRenderMesh& mesh = model->GetMeshes()[meshIndex];
    CMaterialExec::DrawIndexedInstancedMeshWithResource(
        context, model->GetVertexBuffer(mesh), model->GetIndexBuffer(mesh), *drawContext.mInstances,
        drawContext.mInstance, material, kPrim_Triangles, mesh.GetFirstIndex(), mesh.GetIndexCount(),
        drawContext.mFirstInstance, drawContext.mInstanceCount, drawContext.mTechnique,
        drawContext.mFallbackTechnique);
  });
}

void CModelRenderable::RenderMeshInstancedIndirect(CGraphicsDeviceContext& context,
                                                   const CModelRenderableDrawContext& drawContext,
                                                   const CModelRenderableIndirectDrawContext& indirect,
                                                   const CAABox& bounds, ushort mesh) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  CModelRenderableDrawHelper helper(context, drawContext);
  NModelFormat::EMeshClass meshClass = model->GetMeshClass(mesh);
  if (IsForcedSorted(*drawContext.mState)) {
    meshClass = helper.GetForcedAlphaMeshClassEquivalent(meshClass);
  }
  switch (meshClass) {
  case NModelFormat::kMC_Opaque:
  case NModelFormat::kMC_Masked:
    helper.SetupStateForMesh_Unsorted(meshClass, model->IsMeshTwoSided(mesh),
                                      model->GetMeshes()[mesh].GetFlags().Has(kMF_VertexBlend));
    break;
  case NModelFormat::kMC_Transparent:
  case NModelFormat::kMC_Additive:
    if (!helper.IsSortedMeshClass(meshClass)) {
      return;
    }
    helper.SetupStateForMesh_Sorted(meshClass, model->IsMeshTwoSided(mesh), bounds);
    break;
  default:
    break;
  }
  if (drawContext.mRenderContext->mQuery->MeshDrawFilterCheck(model->GetMeshes()[mesh].GetFlags())) {
    RenderSingleMeshIndirect(context, drawContext, indirect, *model, mesh, helper.Instance());
  }
}

void CModelRenderable::RenderSingleMeshIndirect(CGraphicsDeviceContext& context,
                                                const CModelRenderableDrawContext& drawContext,
                                                const CModelRenderableIndirectDrawContext& indirect,
                                                const CRenderModel& model, uint meshIndex,
                                                CMaterialInstance& instance) const {
  const CRenderMesh& mesh = model.GetMeshes()[meshIndex];
  const CMaterialInstance::SMaterialInstanceLinkState links = instance.GetState();
  instance.Append(&mDataSources.GetMeshMaterialData()[meshIndex]);
  instance.Append(mMaterialOverrides.GetMaterialInstanceData(mesh.GetMaterialIndex()));

  SMaterialDrawInfo info(drawContext.mTechnique, drawContext.mRenderContext->mPass, drawContext.mInstances,
                         drawContext.mInstanceCount, drawContext.mFirstInstance);
  info.SetIndexData(mesh.GetFirstIndex(), mesh.GetIndexCount());
  info.SetVertexData(model.GetVertexBuffer(mesh).GetVertexCount());
  const CMaterial* material =
      model.SetupMaterialForRenderMesh(context, mesh, instance, &drawContext.mCustomInstance,
                                       drawContext.mRenderContext->mFallbackTechnique, info);
  if (material != nullptr && BindInstances(context, model.GetVertexBuffer(mesh), info) &&
      context.BindIndexBuffer(model.GetIndexBuffer(mesh))) {
    context.DrawInstancedIndexedPrimitivesIndirect(kPrim_Triangles, *indirect.mBuffer, indirect.mOffset,
                                                   indirect.mCount, indirect.mStride);
    material->DetachMaterial(context, info);
  }
  instance.RestoreState(links);
}

uint CModelRenderable::PickLodLevel(const CSceneRenderContext& renderContext, const CAABox& bounds) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return 0;
  }
  float scale = NRenderUtil::GetMaxAxisScale(mTransform);
  scale *= scale;
  if (scale <= 1.1920929e-07f) {
    scale = 1.1920929e-07f;
  }
  const float inverseScale = FastReciprocalF(scale);
  return model->PickLodLevel(renderContext.mLodParams, bounds.GetCenterPoint(), bounds.GetBoundingRadiusSquared(),
                             inverseScale);
}

const CRenderModel* CModelRenderable::GetRenderModel() const { return mModel.Get(); }

const CModelDataSourceStorage& CModelRenderable::GetModelDataStorage() const { return mDataSources; }

CModelDataSourceStorage& CModelRenderable::ModelDataStorage() { return mDataSources; }

void CModelRenderable::ProcessModelDataStorageCommand(const IModelDataSourceInstanceCommand& command) {
  if (GetRenderModel() != nullptr) {
    mDataSources.ProcessCommand(command);
  }
}

void CModelRenderable::ProcessModelDataStorageCommands(
    const rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& commands) {
  if (GetRenderModel() != nullptr) {
    for (const rstl::ncrc_ptr< IModelDataSourceInstanceCommand >& command : commands) {
      mDataSources.ProcessCommand(*command);
    }
  }
}

void CModelRenderable::ConsumeAndClearMaterialVariableData(rstl::vector< NMaterialInstance::CVariableData >& data) {
  mMaterialOverrides.Bind(data);
  data.clear();
}

bool CModelRenderable::VertexBuffersHaveData(TVertexComponents components) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return false;
  }
  for (const rstl::ncrc_ptr< CGraphicsVertexBufferToken >& buffer : model->GetVertexBuffers()) {
    uint has = 0;
    for (const SVertexDataComponent& component : buffer->GetComponents()) {
      has |= 1u << component.mComponent;
    }
    if ((components.GetBits() & ~has) != 0) {
      return false;
    }
  }
  return true;
}

bool CModelRenderable::AllowInstancedRenderForContext(const CSceneRenderContext& renderContext) const {
  return mInstancingPasses.Has(renderContext.mRenderPass);
}

bool CModelRenderable::AllowInstancedRenderForFrame() const { return !mMaterialOverrides.HasOverrideData(); }

const CAABox& CModelRenderable::GetLocalBounds() const {
  const CRenderModel* model = GetRenderModel();
  return model != nullptr ? model->GetBounds() : CAABox::skInvertedBox;
}

void CModelRenderable::RenderMeshInstanced(CGraphicsDeviceContext& context, const CRenderModel& model,
                                           const CRenderMesh& mesh, const SMaterialDrawInfo& info) const {
  const CGraphicsVertexBufferToken& vertexBuffer = model.GetVertexBuffer(mesh);
  const bool bound = info.HasInstanceBuffer() ? BindInstances(context, vertexBuffer, info)
                                              : context.BindVertexBuffer(vertexBuffer);
  if (bound && context.BindIndexBuffer(model.GetIndexBuffer(mesh))) {
    context.DrawInstancedIndexedPrimitives(kPrim_Triangles, info.mFirstIndex, info.mIndexCount, info.mInstanceCount);
  }
}

void CModelRenderable::RenderMesh(CGraphicsDeviceContext& context, const CRenderModel& model, const CRenderMesh& mesh,
                                  const SMaterialDrawInfo& info) const {
  if (context.BindVertexBuffer(model.GetVertexBuffer(mesh)) && context.BindIndexBuffer(model.GetIndexBuffer(mesh))) {
    context.DrawIndexedPrimitives(kPrim_Triangles, info.mFirstIndex, info.mIndexCount);
  }
}

void CModelRenderable::UpdateModelReadiness(CScene& scene, IMeshDataInjector* injector) {
  if (mModel.Get() != nullptr || !mModel.mModel.TryToCache()) {
    return;
  }
  const CRenderModel& model = *mModel.mModel.GetLast();
  if (!model.GetMaterialCache().IsReady()) {
    return;
  }
  CModelDataSourceInstance::TMaterials materials(ulong(model.GetMeshes().size()),
                                                 CMeshMaterialInstanceDataFramework());
  if (injector != nullptr) {
    for (int i = 0; i < model.GetMeshes().size(); ++i) {
      injector->InjectMeshData(materials[i], model.GetMeshes()[i]);
    }
  }
  mDataSources.Rebuild(scene.ModelDataSourceManager(), model, materials);
  mMaterialOverrides = CMaterialInstanceOverrideCache::BuildFromMaterialCache(model.GetMaterialCache());
  mInstancingPasses = BuildValidInstancingPassMask();
  mModel.mReady = true;
}

CModelRenderable::TRenderPasses CModelRenderable::BuildValidInstancingPassMask() const {
  // Copies share their materials' data, which some data sources don't allow.
  if (mDataSources.GetUsedTraits().Has(CModelDataSourceInstance::ETrait(0))) {
    return TRenderPasses();
  }
  return TRenderPasses(7);
}
