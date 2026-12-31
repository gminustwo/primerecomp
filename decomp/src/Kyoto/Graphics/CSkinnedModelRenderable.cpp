#include "Kyoto/Graphics/CSkinnedModelRenderable.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawHelper.hpp"
#include "Kyoto/Graphics/CRenderableModelDataSourceOwner.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CScopedInverseExposureOverride.hpp"
#include "Kyoto/Graphics/CSkinnedModelAnimUvDataSource.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/reserved_vector.hpp"

namespace {
// More bones than the shaders have room for.
const uint kMaxShaderBones = 240;

inline bool IsMeshDrawn(const CRenderSkinnedModel& model, const CSceneRenderContext& renderContext, uint mesh,
                        uint states) {
  return renderContext.mQuery->MeshDrawFilterCheck(model.GetMeshes()[mesh].GetFlags()) &&
         model.IsMeshVisible(mesh, states);
}

// Whether something can be seen through the whole model.
inline bool IsForcedSorted(const CModelRenderState& state) {
  return (state.mOverrides & CModelRenderState::kOM_ForceSorted) != 0 ||
         ((state.mOverrides & CModelRenderState::kOM_Color) != 0 && state.mColor.GetAlpha() < 1.f);
}

inline TMaterialDataMask GetDataMask(EMaterialDataId id) {
  TMaterialDataMask mask;
  mask.Set(id);
  return mask;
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

template < typename T >
inline T* GetElement(void* const* buffers, const SVertexDataComponent* component, uint vertex) {
  return component != nullptr
             ? reinterpret_cast< T* >(static_cast< uchar* >(buffers[component->mBuffer]) + component->mOffset +
                                      component->mStride * vertex)
             : nullptr;
}

inline void AddWeighted(float* out, float weight, const CVector3f& value) {
  out[0] += weight * value.GetX();
  out[1] += weight * value.GetY();
  out[2] += weight * value.GetZ();
}
} // namespace

CSkinnedModelRenderable::CSkinnedModelRenderable(const CTransform4f& xf, IObjectStore& store, const CObjectId& model,
                                                 const CObjectId& requester, const CModelRenderState& state,
                                                 bool localBounds)
: CRenderable(xf, TDrawFlags())
, mModel(TCachedToken< CRenderSkinnedModel >(store.GetObj(NModelFormat::build_skinned_model_tag(model, requester))))
, mSkinningData(nullptr)
, mMaterialOverrides(rstl::vector< SBindingOverrideEntry >())
, mUseSkinnedBuffers((state.mOverrides & CModelRenderState::kOM_SkinOnCpu) != 0)
, mHasSwitchedMeshes(false)
, mLocalBounds(localBounds) {}

CSkinnedModelRenderable::~CSkinnedModelRenderable() {}

bool CSkinnedModelRenderable::HasUnsortedMeshes(uint lod) const {
  const CRenderSkinnedModel* model = GetSkinnedModel();
  return model != nullptr && model->GetMeshes(lod, kMG_Unsorted).size() != 0;
}

bool CSkinnedModelRenderable::HasSortedMeshes(uint lod) const {
  const CRenderSkinnedModel* model = GetSkinnedModel();
  return model != nullptr && model->GetMeshes(lod, kMG_Sorted).size() != 0;
}

void CSkinnedModelRenderable::PreRenderForFirstVisible(const CScene& scene) {
  CRenderableModelDataSourceOwner owner(*this, mDataSources);
  mDataSources.PreRenderForFirstVisible(scene, owner);
}

void CSkinnedModelRenderable::PreRenderForContext(const CScene& scene, const CSceneRenderContext& renderContext,
                                                  CSceneRenderBins& bins) {
  CRenderableModelDataSourceOwner owner(*this, mDataSources);
  mDataSources.PreRenderForContext(scene, renderContext, owner);
  if (const CRenderSkinnedModel* model = GetSkinnedModel()) {
    CModelRenderUtil::SetupPreRenderForContextFlags(bins, model->GetMaterialCache().GetTraits());
  }
}

void CSkinnedModelRenderable::RenderZPassMeshes(CGraphicsDeviceContext& context,
                                                const CModelRenderableDrawContext& drawContext, uint lod) const {
  const CRenderSkinnedModel* model = GetSkinnedModel();
  if (model == nullptr) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  const CMaterialInstance skinning({mSkinningInstanceData.get()});
  CScopedMaterialDataCache cache(context, skinning, GetDataMask(mSkinningData->GetId()));
  CModelRenderableDrawHelper helper(context, drawContext);
  helper.Instance().Append(mSkinningInstanceData.get());
  helper.KeepLinks();
  for (const ushort mesh : model->GetMeshes(lod, kMG_Unsorted)) {
    if (IsMeshDrawn(*model, *drawContext.mRenderContext, mesh, GetMeshStates())) {
      helper.SetupStateForMesh_Unsorted(*model, mesh, true);
      RenderSingleMesh(context, *model, drawContext, mesh, helper.Instance());
    }
  }
}

void CSkinnedModelRenderable::RenderSingleMesh(CGraphicsDeviceContext& context, const CRenderSkinnedModel& model,
                                               const CModelRenderableDrawContext& drawContext, ushort meshIndex,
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

void CSkinnedModelRenderable::RenderUnsorted(CGraphicsDeviceContext& context,
                                             const CModelRenderableDrawContext& drawContext, uint lod) const {
  const CRenderSkinnedModel* model = GetSkinnedModel();
  if (model == nullptr) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  const CMaterialInstance skinning({mSkinningInstanceData.get()});
  CScopedMaterialDataCache cache(context, skinning, GetDataMask(mSkinningData->GetId()));
  CModelRenderableDrawHelper helper(context, drawContext);
  helper.Instance().Append(mSkinningInstanceData.get());
  helper.KeepLinks();
  const EMeshGroup group =
      drawContext.mRenderContext->mRenderPass == CSceneRenderContext::kRP_2 ? kMG_Shadow : kMG_Unsorted;
  for (const ushort mesh : model->GetMeshes(lod, group)) {
    if (IsMeshDrawn(*model, *drawContext.mRenderContext, mesh, GetMeshStates())) {
      helper.SetupStateForMesh_Unsorted(*model, mesh, true);
      RenderSingleMesh(context, *model, drawContext, mesh, helper.Instance());
    }
  }
}

void CSkinnedModelRenderable::RenderSmooth(CGraphicsDeviceContext& context,
                                           const CModelRenderableDrawContext& drawContext, uint lod,
                                           NModelFormat::EMeshClass meshClass) const {
  const CRenderSkinnedModel* model = GetSkinnedModel();
  if (model == nullptr) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  const CMaterialInstance skinning({mSkinningInstanceData.get()});
  CScopedMaterialDataCache cache(context, skinning, GetDataMask(mSkinningData->GetId()));
  CModelRenderableDrawHelper helper(context, drawContext);
  helper.Instance().Append(mSkinningInstanceData.get());
  helper.KeepLinks();
  const CAABox bounds = GetLocalBounds().GetTransformedAABox(mTransform);
  for (const ushort mesh : model->GetMeshes(lod, kMG_4)) {
    if (IsMeshDrawn(*model, *drawContext.mRenderContext, mesh, GetMeshStates())) {
      const NModelFormat::EMeshClass own = model->GetMeshClass(mesh);
      if (own == NModelFormat::kMC_Opaque) {
        helper.SetupStateForMesh_Unsorted(*model, mesh, true);
      } else {
        helper.SetupStateForMesh_Sorted(meshClass == NModelFormat::kMC_Invalid ? own : meshClass,
                                        model->IsMeshTwoSided(mesh), bounds);
      }
      RenderSingleMesh(context, *model, drawContext, mesh, helper.Instance());
    }
  }
}

void CSkinnedModelRenderable::RenderSorted(CGraphicsDeviceContext& context,
                                           const CModelRenderableDrawContext& drawContext, uint lod) const {
  const CRenderSkinnedModel* model = GetSkinnedModel();
  if (model == nullptr) {
    return;
  }
  const CAABox bounds = GetLocalBounds().GetTransformedAABox(mTransform);
  context.TransformCache().BindModelToWorld(mTransform);
  const CMaterialInstance skinning({mSkinningInstanceData.get()});
  CScopedMaterialDataCache cache(context, skinning, GetDataMask(mSkinningData->GetId()));
  if (IsForcedSorted(*drawContext.mState)) {
    if ((drawContext.mState->mOverrides & CModelRenderState::kOM_UnsortedDepthFirst) != 0) {
      RenderUnsortedMeshesDepthOnly(context, *model, drawContext, GetMeshStates(), lod);
    }
    {
      CScopedInverseExposureOverride exposure(context, drawContext.mRenderContext->mTonemapParams.GetInverseExposure(
                                                           EExposureUsage(0)));
      RenderMeshGroupAsForcedSorted(context, *model, drawContext, bounds, GetMeshStates(), lod,
                                    kMG_Unsorted);
    }
    if ((drawContext.mState->mOverrides & CModelRenderState::kOM_SortedDepthFirst) != 0) {
      RenderSortedMeshesDepthOnly(context, *model, drawContext, GetMeshStates(), lod);
    }
    RenderMeshGroupAsForcedSorted(context, *model, drawContext, bounds, GetMeshStates(), lod, kMG_Sorted);
  } else {
    if ((drawContext.mState->mOverrides & CModelRenderState::kOM_SortedDepthFirst) != 0) {
      RenderSortedMeshesDepthOnly(context, *model, drawContext, GetMeshStates(), lod);
    }
    CModelRenderableDrawHelper helper(context, drawContext);
    helper.Instance().Append(mSkinningInstanceData.get());
    helper.KeepLinks();
    for (const ushort mesh : model->GetMeshes(lod, kMG_Sorted)) {
      const NModelFormat::EMeshClass meshClass = model->GetMeshClass(mesh);
      if (helper.IsSortedMeshClass(meshClass) &&
          IsMeshDrawn(*model, *drawContext.mRenderContext, mesh, GetMeshStates())) {
        helper.SetupStateForMesh_Sorted(meshClass, model->IsMeshTwoSided(mesh), bounds);
        RenderSingleMesh(context, *model, drawContext, mesh, helper.Instance());
      }
    }
  }
}

void CSkinnedModelRenderable::RenderSortedMeshesDepthOnly(CGraphicsDeviceContext& context,
                                                          const CRenderSkinnedModel& model,
                                                          const CModelRenderableDrawContext& drawContext, uint states,
                                                          uint lod) const {
  if (model.GetMeshes(lod, kMG_Sorted).size() == 0) {
    return;
  }
  CModelRenderableDrawHelper helper(context, drawContext);
  helper.Instance().Append(mSkinningInstanceData.get());
  helper.KeepLinks();
  helper.SetupDepthWrite(kDWE_Enabled);
  CModelRenderUtil::DisableColorWrite(context);
  for (const ushort mesh : model.GetMeshes(lod, kMG_Sorted)) {
    if (IsMeshDrawn(model, *drawContext.mRenderContext, mesh, states)) {
      helper.SetupStateForMesh_Unsorted(NModelFormat::kMC_Opaque, model.IsMeshTwoSided(mesh),
                                        model.GetMeshes()[mesh].GetFlags().Has(kMF_VertexBlend));
      RenderSingleMesh(context, model, drawContext, mesh, helper.Instance());
    }
  }
  CModelRenderUtil::EnableColorWrite(context);
}

void CSkinnedModelRenderable::RenderUnsortedMeshesDepthOnly(CGraphicsDeviceContext& context,
                                                            const CRenderSkinnedModel& model,
                                                            const CModelRenderableDrawContext& drawContext,
                                                            uint states, uint lod) const {
  if (model.GetMeshes(lod, kMG_Unsorted).size() == 0) {
    return;
  }
  const CSceneRenderContext* renderContext = drawContext.mRenderContext;
  CModelRenderableDrawContext depthContext(renderContext, renderContext->mMaterialInstance,
                                           renderContext->mFallbackMaterialInstance, drawContext.mState, nullptr,
                                           nullptr, 1, 0);
  depthContext.mTechnique = EMaterialTechnique(1);
  CModelRenderableDrawHelper helper(context, depthContext);
  helper.Instance().Append(mSkinningInstanceData.get());
  helper.KeepLinks();
  helper.SetupDepthWrite(kDWE_Enabled);
  CModelRenderUtil::DisableColorWrite(context);
  for (const ushort mesh : model.GetMeshes(lod, kMG_Unsorted)) {
    if (IsMeshDrawn(model, *depthContext.mRenderContext, mesh, states)) {
      helper.SetupStateForMesh_Unsorted(NModelFormat::kMC_Opaque, model.IsMeshTwoSided(mesh),
                                        model.GetMeshes()[mesh].GetFlags().Has(kMF_VertexBlend));
      RenderSingleMesh(context, model, depthContext, mesh, helper.Instance());
    }
  }
  CModelRenderUtil::EnableColorWrite(context);
}

void CSkinnedModelRenderable::RenderMeshGroupAsForcedSorted(CGraphicsDeviceContext& context,
                                                            const CRenderSkinnedModel& model,
                                                            const CModelRenderableDrawContext& drawContext,
                                                            const CAABox& bounds, uint states, uint lod,
                                                            EMeshGroup group) const {
  if (model.GetMeshes(lod, group).size() == 0) {
    return;
  }
  CModelRenderableDrawHelper helper(context, drawContext);
  helper.Instance().Append(mSkinningInstanceData.get());
  helper.KeepLinks();
  for (const ushort mesh : model.GetMeshes(lod, group)) {
    if (IsMeshDrawn(model, *drawContext.mRenderContext, mesh, states)) {
      helper.SetupStateForMesh_ForcedSorted(model.GetMeshClass(mesh), model.IsMeshTwoSided(mesh), bounds);
      RenderSingleMesh(context, model, drawContext, mesh, helper.Instance());
    }
  }
}

void CSkinnedModelRenderable::RenderMeshesNoState(CGraphicsDeviceContext& context,
                                                  const CModelRenderableDrawContext& drawContext, EMeshGroup group,
                                                  uint lod, const CMaterialInstance* instance) const {
  const CRenderSkinnedModel* model = GetSkinnedModel();
  if (model == nullptr) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  const CMaterialInstance skinning({mSkinningInstanceData.get()});
  CScopedMaterialDataCache cache(context, skinning, GetDataMask(mSkinningData->GetId()));
  CModelRenderableDrawHelper helper(context, drawContext);
  helper.Instance().Append(mSkinningInstanceData.get());
  helper.Instance().Append(instance);
  helper.KeepLinks();
  for (const ushort mesh : model->GetMeshes(lod, group)) {
    if (IsMeshDrawn(*model, *drawContext.mRenderContext, mesh, GetMeshStates())) {
      helper.SetupTwoSidedState(model->IsMeshTwoSided(mesh));
      RenderSingleMesh(context, *model, drawContext, mesh, helper.Instance());
    }
  }
}

void CSkinnedModelRenderable::RenderMeshInstanced(CGraphicsDeviceContext& context, const CRenderModel& model,
                                                  const CRenderMesh& mesh, const SMaterialDrawInfo& info) const {
  const CRenderModel::TVertexBuffers& buffers = mUseSkinnedBuffers ? mSkinnedBuffers : model.GetVertexBuffers();
  const rstl::ncrc_ptr< CGraphicsVertexBufferToken > vertexBuffer = buffers[mesh.GetVertexBufferIndex()];
  const bool bound = info.HasInstanceBuffer() ? BindInstances(context, *vertexBuffer, info)
                                              : context.BindVertexBuffer(*vertexBuffer);
  if (bound && context.BindIndexBuffer(model.GetIndexBuffer(mesh))) {
    context.DrawInstancedIndexedPrimitives(kPrim_Triangles, info.mFirstIndex, info.mIndexCount, info.mInstanceCount);
  }
}

void CSkinnedModelRenderable::RenderMesh(CGraphicsDeviceContext& context, const CRenderModel& model,
                                         const CRenderMesh& mesh, const SMaterialDrawInfo& info) const {
  const CRenderModel::TVertexBuffers& buffers = mUseSkinnedBuffers ? mSkinnedBuffers : model.GetVertexBuffers();
  const rstl::ncrc_ptr< CGraphicsVertexBufferToken > vertexBuffer = buffers[mesh.GetVertexBufferIndex()];
  if (context.BindVertexBuffer(*vertexBuffer) && context.BindIndexBuffer(model.GetIndexBuffer(mesh))) {
    context.DrawIndexedPrimitives(kPrim_Triangles, info.mFirstIndex, info.mIndexCount);
  }
}

const CAABox& CSkinnedModelRenderable::GetLocalBounds() const {
  const CRenderSkinnedModel* model = GetSkinnedModel();
  return model != nullptr ? model->GetBounds() : CAABox::skInvertedBox;
}

CAABox CSkinnedModelRenderable::GetBounds() const {
  if (mAnimData.Get() != nullptr && mAnimData.Get()->GetBounds() != nullptr) {
    const CAABox& bounds = *mAnimData.Get()->GetBounds();
    return mLocalBounds ? bounds.GetTransformedAABox(mTransform) : bounds;
  }
  return CRenderable::GetBounds();
}

void CSkinnedModelRenderable::UpdateModelReadiness(CScene& scene, IMeshDataInjector* injector) {
  if (mModel.Get() != nullptr || !mModel.mModel.TryToCache()) {
    return;
  }
  const CRenderSkinnedModel& model = *mModel.mModel.GetLast();
  if (!model.GetMaterialCache().IsReady()) {
    return;
  }
  if (model.GetBoneCount() > kMaxShaderBones) {
    mUseSkinnedBuffers = true;
  }
  if (!model.GetMaterialCache().AnyHasFlag(EMaterialFlag(3))) {
    mUseSkinnedBuffers = true;
  }
  {
    CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
    mSkinningInstanceData =
        rstl::single_ptr< CMaterialInstanceData >(NEW TMaterialInstanceData_TypedSingle< CSkinningMaterialData >(
            skUnknownMaterialId, TMaterialFlags(8), kMDI_SKIN, int(model.GetBoneCount())));
    mSkinningData = static_cast< CSkinningMaterialData* >(mSkinningInstanceData->ComplexData(kMDI_SKIN));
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
  mHasSwitchedMeshes = model.AnyMeshesHaveAllFlags(TMeshFlags(2));
  mInstancingPasses = BuildValidInstancingPassMask();
  mModel.mReady = true;
}

CSkinnedModelRenderable::TRenderPasses CSkinnedModelRenderable::BuildValidInstancingPassMask() const {
  if (mUseSkinnedBuffers) {
    return TRenderPasses();
  }
  // Copies share their materials' data, which some data sources don't allow.
  if (mDataSources.GetUsedTraits().Has(CModelDataSourceInstance::ETrait(0))) {
    return TRenderPasses();
  }
  return TRenderPasses(7);
}

uint CSkinnedModelRenderable::PickLodLevel(const CSceneRenderContext& renderContext, const CAABox& bounds) const {
  const CRenderSkinnedModel* model = GetSkinnedModel();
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

const CRenderSkinnedModel* CSkinnedModelRenderable::GetSkinnedModel() const { return mModel.Get(); }

void CSkinnedModelRenderable::UpdateAnimRenderData(CGraphicsDeviceContext& context, const CAnimRenderDataRef& data) {
  const CRenderSkinnedModel* model = GetSkinnedModel();
  if (model == nullptr) {
    return;
  }
  mAnimData = data;
  if (CModelDataSourceInstance* instance =
          mDataSources.ModelDataSourceInstanceForType(CSkinnedModelAnimUvDataSource::skType)) {
    static_cast< CSkinnedModelAnimUvDataSourceInstance* >(instance)->SetAnimRenderData(mAnimData);
  }
  if (mUseSkinnedBuffers) {
    UpdateOverrideVertexBuffers(context, *model);
  } else {
    mSkinningData->SetCharRenderData(mAnimData);
  }
}

bool CSkinnedModelRenderable::UpdateOverrideVertexBuffers(CGraphicsDeviceContext& context,
                                                          const CRenderSkinnedModel& model) {
  if (mAnimData.Get() != nullptr && model.GetBoneCount() > uint(mAnimData.Get()->GetBoneCount())) {
    return true;
  }
  if (mSkinnedBuffers.size() == 0) {
    mSkinnedBuffers.reserve(model.GetVertexBuffers().size());
    for (const rstl::ncrc_ptr< CGraphicsVertexBufferToken >& buffer : model.GetVertexBuffers()) {
      SBuildVertexBufferParams params;
      params.x24_ = 2;
      params.mVertexCount = buffer->GetVertexCount();
      params.mComponents = buffer->GetComponents();
      params.mBuffers.reserve(buffer->GetBufferCount());
      for (uint i = 0; i < buffer->GetBufferCount(); ++i) {
        params.mBuffers.push_back(
            SVertexDataBuffer(i, kBT_1, rstl::auto_ptr< uchar >(nullptr), buffer->GetBufferSize(i)));
      }
      rstl::ncrc_ptr< CGraphicsVertexBufferToken > token = CGraphicsTokenFactory::BuildVertexBufferToken();
      if (!CGraphicsServerDevice::BuildVertexBufferResource(*token, params)) {
        return false;
      }
      mSkinnedBuffers.push_back(token);
    }
  }

  rstl::reserved_vector< void*, 4 > sources;
  rstl::reserved_vector< void*, 4 > targets;
  for (int i = 0; i < model.GetVertexBuffers().size(); ++i) {
    CGraphicsVertexBufferToken& source = *model.GetVertexBuffers()[i];
    CGraphicsVertexBufferToken& target = *mSkinnedBuffers[i];
    const SVertexDataComponent* position = GetVertexComponentWithFormat(source, kVC_Position, kVDF_Float3);
    const SVertexDataComponent* normal = GetVertexComponentWithFormat(source, kVC_Normal, kVDF_Float3);
    const SVertexDataComponent* tangent = GetVertexComponentWithFormat(source, kVC_Tangent, kVDF_Float4);
    const SVertexDataComponent* tangent2 = GetVertexComponentWithFormat(source, kVC_3, kVDF_Float4);
    const SVertexDataComponent* bones = GetVertexComponentWithFormat(source, kVC_10, kVDF_22);
    const SVertexDataComponent* weights = GetVertexComponentWithFormat(source, kVC_11, kVDF_Float3);
    if (weights == nullptr || position == nullptr || bones == nullptr) {
      return false;
    }
    const uint bufferCount = source.GetBufferCount();
    if (bufferCount == 0) {
      return false;
    }
    sources.resize(bufferCount, nullptr);
    targets.resize(bufferCount, nullptr);
    for (uint j = 0; j < bufferCount; ++j) {
      sources[j] = source.LockBuffer(context, j, CGraphicsVertexBufferToken::kLT_Read, nullptr);
      if (sources[j] == nullptr) {
        return false;
      }
      targets[j] = target.LockBuffer(context, j, CGraphicsVertexBufferToken::kLT_WriteDiscard, nullptr);
      if (targets[j] == nullptr) {
        return false;
      }
      CBasics::FastMemCopy(targets[j], sources[j], source.GetBufferSize(j));
    }
    for (uint vertex = 0; vertex < source.GetVertexCount(); ++vertex) {
      const CVector3f* positionIn = GetElement< CVector3f >(sources.data(), position, vertex);
      const uchar* bone = GetElement< uchar >(sources.data(), bones, vertex);
      const float* weight = GetElement< float >(sources.data(), weights, vertex);
      const CVector3f* normalIn = GetElement< CVector3f >(sources.data(), normal, vertex);
      const float* tangentIn = GetElement< float >(sources.data(), tangent, vertex);
      const float* tangent2In = GetElement< float >(sources.data(), tangent2, vertex);
      float* positionOut = GetElement< float >(targets.data(), position, vertex);
      float* normalOut = GetElement< float >(targets.data(), normal, vertex);
      float* tangentOut = GetElement< float >(targets.data(), tangent, vertex);
      float* tangent2Out = GetElement< float >(targets.data(), tangent2, vertex);
      positionOut[0] = positionOut[1] = positionOut[2] = 0.f;
      if (normalOut != nullptr) {
        normalOut[0] = normalOut[1] = normalOut[2] = 0.f;
      }
      if (tangentOut != nullptr) {
        tangentOut[0] = tangentOut[1] = tangentOut[2] = tangentOut[3] = 0.f;
      }
      if (tangent2Out != nullptr) {
        tangent2Out[0] = tangent2Out[1] = tangent2Out[2] = tangent2Out[3] = 0.f;
      }
      for (int j = 0; j < 4; ++j) {
        const int boneIndex = bone[j];
        // The last weight is what the others leave.
        const float boneWeight = j == 3 ? 1.f - (weight[0] + weight[1] + weight[2]) : weight[j];
        if (boneWeight > 0.f) {
          const CTransform4f& xf =
              mAnimData.Get() != nullptr ? mAnimData.Get()->GetBones()[boneIndex] : CTransform4f::skIdentity;
          const CMatrix3f rotation = xf.BuildMatrix3f();
          AddWeighted(positionOut, boneWeight, xf * *positionIn);
          if (normalIn != nullptr && normalOut != nullptr) {
            AddWeighted(normalOut, boneWeight, rotation * *normalIn);
          }
          if (tangentIn != nullptr && tangentOut != nullptr) {
            AddWeighted(tangentOut, boneWeight, rotation * CVector3f(tangentIn[0], tangentIn[1], tangentIn[2]));
          }
          if (tangent2In != nullptr && tangent2Out != nullptr) {
            AddWeighted(tangent2Out, boneWeight, rotation * CVector3f(tangent2In[0], tangent2In[1], tangent2In[2]));
          }
        }
      }
      if (tangentIn != nullptr && tangentOut != nullptr) {
        tangentOut[3] = tangentIn[3];
      }
      if (tangent2In != nullptr && tangent2Out != nullptr) {
        tangent2Out[3] = tangent2In[3];
      }
    }
    for (uint j = 0; j < bufferCount; ++j) {
      source.UnlockBuffer(context, j, nullptr);
      target.UnlockBuffer(context, j, nullptr);
    }
  }
  return true;
}

const CSkinningMaterialData* CSkinnedModelRenderable::GetSkinningData() const { return mSkinningData; }

const CModelDataSourceStorage& CSkinnedModelRenderable::GetModelDataStorage() const { return mDataSources; }

CModelDataSourceStorage& CSkinnedModelRenderable::ModelDataStorage() { return mDataSources; }

void CSkinnedModelRenderable::ProcessModelDataStorageCommand(const IModelDataSourceInstanceCommand& command) {
  if (GetSkinnedModel() != nullptr) {
    mDataSources.ProcessCommand(command);
  }
}

void CSkinnedModelRenderable::ProcessModelDataStorageCommands(
    const rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& commands) {
  if (GetSkinnedModel() != nullptr) {
    for (const rstl::ncrc_ptr< IModelDataSourceInstanceCommand >& command : commands) {
      mDataSources.ProcessCommand(*command);
    }
  }
}

void CSkinnedModelRenderable::ConsumeAndClearMaterialVariableData(
    rstl::vector< NMaterialInstance::CVariableData >& data) {
  mMaterialOverrides.Bind(data);
  data.clear();
}

void CSkinnedModelRenderable::Simulate(float dt) {
  if (GetSkinnedModel() != nullptr) {
    CRenderableModelDataSourceOwner owner(*this, mDataSources);
    mDataSources.Simulate(owner, dt);
  }
}

bool CSkinnedModelRenderable::AllowInstancedRenderForContext(const CSceneRenderContext& renderContext) const {
  return mInstancingPasses.Has(renderContext.mRenderPass);
}

bool CSkinnedModelRenderable::AllowInstancedRenderForFrame() const {
  return !mMaterialOverrides.HasOverrideData();
}

const SVertexDataComponent* CSkinnedModelRenderable::GetVertexComponentWithFormat(
    const CGraphicsVertexBufferToken& buffer, EVertexComponent component, EVertexDataFormat format) const {
  const SVertexDataComponent* found = buffer.GetComponent(component);
  return found != nullptr && found->mFormat == format ? found : nullptr;
}
