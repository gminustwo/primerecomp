#include "Kyoto/Graphics/CSkinnedModelSceneNode.hpp"

#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeInstanceData.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Graphics/NRenderSceneNodeUtil.hpp"
#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"

namespace {
const CColor4f skNoColor(1.f, 1.f, 1.f, 1.f);
} // namespace

CSkinnedModelSceneNode::CSkinnedModelSceneNode(CScene& scene, TNodeId id, const CModelSceneNodeCreateData& createData,
                                 const rstl::ncrc_ptr< CSkinnedModelSceneNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mBounds(CAABox::skInvertedBox)
, mRenderable(CTransform4f::skIdentity, *createData.mStore, createData.mModel, createData.mArea, data->mState, data->mBoundsSpace == NSkinnedModelSceneNode::kRBS_Unknown0)
, mDepthBias(createData.mDepthBias)
, mAtlasData(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x2b), createData.mAtlas)
, mProbeHandle(CBakedLightingProbeHandle::MakeInvalid())
, mSortBias(createData.x84_)
, mGBufferFlags(NModelSceneNodeUtil::get_gbuffer_render_flags(createData.mFlags))
, mSortType(NModelSceneNodeUtil::get_sort_type_from_flags(createData.mFlags))
, mAllowInstancing(false)
, mHasAtlas(false)
, mUseProbeTexture(createData.mLighting.GetFlags().GetBits() & 1)
, mUnsortedDepthFirst((createData.mFlags.GetBits() >> 6) & 1)
, mSortedDepthFirst((createData.mFlags.GetBits() >> 7) & 1)
, mBestLodOnly((createData.mFlags.GetBits() >> 8) & 1)
, mHasShell((createData.mFlags.GetBits() >> 9) & 1) {
  mOverrideData.reset(NRenderSceneNodeUtil::build_material_instance_data_from_overrides(
      *createData.mStore, createData.mMaterials, createData.mArea));
  UpdateModelReadiness(scene);
}

void CSkinnedModelSceneNode::UpdateModelReadiness(CScene& scene) {
  if (!mRenderable.IsReady()) {
    mRenderable.UpdateModelReadiness(scene, nullptr);
    if (const CRenderModel* model = mRenderable.GetSkinnedModel()) {
      InitializeBakedLightingMaterialData(*model);
    }
  }
  if (mHasShell && mShellData.get() == nullptr) {
    mShellData = NMaterialSilhouette::create_shell_render_data(scene);
  }
}

CSkinnedModelSceneNode::~CSkinnedModelSceneNode() {}

void CSkinnedModelSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  CSkinnedModelSceneNodeData& data = static_cast< CSkinnedModelSceneNodeData& >(*mData);
  mRenderable.SetTransform(data.mTransform);
  mRenderable.SetDrawFlags(data.mDrawFlags);
  mRenderable.UpdateAnimRenderData(context, data.mCharRenderData);
  mRenderable.ConsumeAndClearMaterialVariableData(data.mMaterialVariables.Data());
  mRenderable.SetLocalBounds(data.mBoundsSpace == NSkinnedModelSceneNode::kRBS_Unknown0);
  if (data.mDirty.GetBits() != 0) {
    if (data.mDirty.Has(CModelSceneNodeData::kDF_State)) {
      mState = data.mState;
    }
    if (data.mDirty.Has(CModelSceneNodeData::kDF_DataSources)) {
      NModelDataSourceInstanceCommandUtil::sync_commands_to_clones(data.mCommands, mCommands);
      for (int i = 0; i < data.mCommands.size(); ++i) {
        if (data.mDirtyDataSources.Has(NSkinnedModelSceneNode::EDataSourceDirtyFlag(i))) {
          data.mCommands[i]->CopyToClone(*mCommands[i]);
        }
      }
      mDirtyDataSources = data.mDirtyDataSources;
      data.mDirtyDataSources = CSkinnedModelSceneNodeData::TDataSourceDirtyFlags();
    }
    if (data.mDirty.Has(CModelSceneNodeData::kDF_Commands)) {
      if (mNewCommands.size() == 0) {
        mNewCommands = rstl::move(data.mNewCommands);
      } else {
        mNewCommands.insert_into(mNewCommands.end(), ulong(long(data.mNewCommands.size())),
                                 data.mNewCommands.begin());
        data.mNewCommands.clear();
      }
    }
    data.mDirty = CModelSceneNodeData::TDirtyFlags();
  }
  if (mUnsortedDepthFirst) {
    mState.mOverrides = CModelRenderState::kOM_UnsortedDepthFirst;
  }
  if (mSortedDepthFirst) {
    mState.mOverrides = CModelRenderState::kOM_SortedDepthFirst;
  }
  mAllowInstancing = mState.GetAllowInstancedRender() && mRenderable.AllowInstancedRenderForFrame();
}

void CSkinnedModelSceneNode::InitializeBakedLightingMaterialData(const CRenderModel& model) {
  if (model.GetMaterialCache().AnyHasFlag(kMF_MFLB)) {
    mHasAtlas = mAtlasData.GetData().GetLookup().IsValid();
  }
  if (model.ModelAllowsBakedLightingProbes() && !mHasAtlas && !mUseProbeTexture) {
    mProbeHandle = CBakedLightingProbeHandle::MakeInitialized();
    mProbeData.reset(NEW TMaterialInstanceData_TypedSingle< CMaterialIntData >(
        skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x45), 0));
  }
}

void CSkinnedModelSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, mRenderable)) {
    result.Add(this);
  }
}

void CSkinnedModelSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  mRenderable.Simulate(dt);
}

void CSkinnedModelSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  UpdateModelReadiness(scene);
  if (!mRenderable.IsReady()) {
    return;
  }
  mBounds = mRenderable.GetBounds();
  if (mCommands.size() != 0) {
    for (int i = 0; i < mCommands.size(); ++i) {
      if (mDirtyDataSources.Has(NSkinnedModelSceneNode::EDataSourceDirtyFlag(i))) {
        mRenderable.ProcessModelDataStorageCommand(*mCommands[i]);
      }
    }
    mDirtyDataSources = CSkinnedModelSceneNodeData::TDataSourceDirtyFlags();
  }
  if (mNewCommands.size() != 0) {
    mRenderable.ProcessModelDataStorageCommands(mNewCommands);
    mNewCommands.clear();
  }
}

void CSkinnedModelSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                    const CSceneRenderContext& renderContext,
                                                    CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, mRenderable);
  if (!x31_2_ || !mRenderable.IsReady()) {
    return;
  }
  RenderablePreRenderForContext(scene, renderContext, bins);
  if (!mState.GetShouldRender()) {
    return;
  }
  RequestLightProbeIfApplicable(renderContext, bins);
  const uchar lod = mBestLodOnly ? 0 : mRenderable.PickLodLevel(renderContext, mBounds);
  if (!mState.IsForcedSorted()) {
    const bool sorted = mRenderable.HasSortedMeshes(lod);
    if (mRenderable.HasUnsortedMeshes(lod)) {
      AddToUnsortedBin(renderContext, lod, bins);
    }
    if (!sorted && !mHasShell) {
      return;
    }
  }
  CSceneRenderSort& sort = bins.Sort(kSRS_Sorted);
  const NSceneRenderSort::ESortType previous = sort.GetSortType();
  sort.SetSortType(NSceneRenderSort::ESortType(mSortType));
  AddSortEntryToBin(sort, mSortBias, lod);
  sort.SetSortType(previous);
}

void CSkinnedModelSceneNode::RenderablePreRenderForContext(const CScene& scene, const CSceneRenderContext& renderContext,
                                                    CSceneRenderBins& bins) {
  if (!mPreRendered) {
    mPreRendered = true;
    mRenderable.PreRenderForFirstVisible(scene);
  }
  mRenderable.PreRenderForContext(scene, renderContext, bins);
  if (mHasShell) {
    bins.Flags().Set(NSceneRenderContext::kF_ReadsColor, true);
  }
}

void CSkinnedModelSceneNode::RequestLightProbeIfApplicable(const CSceneRenderContext& renderContext,
                                                    CSceneRenderBins& bins) {
  if (mProbeHandle.IsInvalid()) {
    return;
  }
  mProbeHandle = CBakedLightingProbeHandle::MakeInitialized();
  if (renderContext.mBakedLighting == nullptr) {
    return;
  }
  const uchar group = mGroupId;
  if (renderContext.mBakedLighting->HasProbeData(group)) {
    bins.AddLightProbeQuery(&mProbeHandle, group, GetProbeEvaluationPosition());
  }
}

void CSkinnedModelSceneNode::AddToUnsortedBin(const CSceneRenderContext& renderContext, uchar lod, CSceneRenderBins& bins) {
  if (renderContext.AllowInstancedRender() && mAllowInstancing &&
      mRenderable.AllowInstancedRenderForContext(renderContext)) {
    if (const CRenderModel* model = mRenderable.GetSkinnedModel()) {
      SetupInstanceDataDescription();
      AddInstanceToBin(renderContext, bins.Instanced(), *model, lod);
      return;
    }
  }
  AddSortEntryToBin(bins.Sort(kSRS_UnsortedConcurrent), 0.f, lod);
}

void CSkinnedModelSceneNode::AddSortEntryToBin(CSceneRenderSort& sort, float bias, uchar lod) {
  sort.AddSortEntry(SSceneRenderSortEntry(this, lod, bias, mBounds));
}

void CSkinnedModelSceneNode::RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                    const CSceneRenderContext& renderContext,
                                                    const SSceneRenderSortEntry& entry) const {
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &mState, nullptr, nullptr, 1, 0);
  if (renderContext.mTechnique == EMaterialTechnique(2)) {
    drawContext.AddGBufferFlags(NGBuffer::TRenderFlags(mGBufferFlags));
  }
  const uint lod = entry.mData;
  BindUnsortedMaterialData(drawContext, renderContext);
  RenderUnsortedMeshes(context, drawContext, lod);
}

void CSkinnedModelSceneNode::ConstructDepthBias(CGraphicsDeviceContext& context,
                                         rstl::optional_object< CScopedGraphicsDepthBias >& bias) const {
  if (mDepthBias.x0_.valid() && *mDepthBias.x0_ != 0.f) {
    bias.emplace(context, mBounds, *mDepthBias.x0_);
  }
}

void CSkinnedModelSceneNode::BindUnsortedMaterialData(CModelRenderableDrawContext& drawContext,
                                               const CSceneRenderContext& renderContext) const {
  drawContext.mInstance.Append(GetOverrideData());
  BindBakedLightingMaterialData(drawContext, renderContext);
}

void CSkinnedModelSceneNode::RenderUnsortedMeshes(CGraphicsDeviceContext& context,
                                           const CModelRenderableDrawContext& drawContext, uint lod) const {
  mRenderable.RenderUnsorted(context, drawContext, lod);
}

void CSkinnedModelSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                             CSceneRenderContext& renderContext,
                                             const SSceneRenderSortEntry& entry) const {
  const uint lod = entry.mData;
  if (mHasShell && mShellData.get() != nullptr) {
    NMaterialSilhouette::render_skinned_silhouette(mRenderable, scene, context, renderContext, mBounds, *mShellData);
    if (!mState.IsForcedSorted() && !mRenderable.HasSortedMeshes(lod)) {
      return;
    }
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &mState, nullptr, nullptr, 1, 0);
  BindSortedMaterialData(drawContext, renderContext);
  RenderSortedMeshes(context, drawContext, lod);
}

void CSkinnedModelSceneNode::BindSortedMaterialData(CModelRenderableDrawContext& drawContext,
                                             const CSceneRenderContext& renderContext) const {
  drawContext.mInstance.Append(GetOverrideData());
  BindBakedLightingMaterialData(drawContext, renderContext);
}

void CSkinnedModelSceneNode::RenderSortedMeshes(CGraphicsDeviceContext& context,
                                         const CModelRenderableDrawContext& drawContext, uint lod) const {
  mRenderable.RenderSorted(context, drawContext, lod);
}

void CSkinnedModelSceneNode::RenderZPass(const CScene& scene, CGraphicsDeviceContext& context,
                                  const CSceneRenderContext& renderContext,
                                  const SSceneRenderSortEntry& entry) const {
  if (!mState.GetShouldRender() || mDepthBias.x0_.valid() || mState.IsForcedSorted()) {
    return;
  }
  const uint lod = entry.mData;
  const CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                                renderContext.mFallbackMaterialInstance, &mState, nullptr, nullptr, 1,
                                                0);
  mRenderable.RenderZPassMeshes(context, drawContext, lod);
}

const CAABox& CSkinnedModelSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CSkinnedModelSceneNode::GetTransform() const { return mRenderable.GetTransform(); }

float CSkinnedModelSceneNode::GetDepthBias() const { return mDepthBias.x0_.valid() ? *mDepthBias.x0_ : 0.f; }

const CRenderModel* CSkinnedModelSceneNode::GetRenderModel() const { return mRenderable.GetSkinnedModel(); }

const CColor4f& CSkinnedModelSceneNode::GetInstanceColor() const {
  return (mState.mOverrides & CModelRenderState::kOM_Color) != 0 ? mState.mColor : skNoColor;
}

const CBakedLightingProbeHandle& CSkinnedModelSceneNode::GetBakedLightingProbeHandle() const { return mProbeHandle; }

const CMaterialInstanceData* CSkinnedModelSceneNode::GetOverrideData() const {
  return mOverrideData.get() != nullptr && mOverrideData->IsReady() ? mOverrideData.get() : nullptr;
}

void CSkinnedModelSceneNode::BindBakedLightingMaterialData(CModelRenderableDrawContext& drawContext,
                                                    const CSceneRenderContext& renderContext) const {
  const CBakedLightingManager* lighting = renderContext.mBakedLighting;
  if (lighting == nullptr) {
    return;
  }
  if (mHasAtlas && lighting->HasTextureData(mGroupId)) {
    drawContext.mInstance.Append(lighting->GetTextureData(mGroupId));
    drawContext.mInstance.Append(&mAtlasData);
  } else if (mProbeHandle.IsComplete()) {
    mProbeData->BindIntData(EMaterialDataId(0x45), mProbeHandle.GetProbeIndex());
    drawContext.mInstance.Append(lighting->GetProbeMaterialData());
    drawContext.mInstance.Append(mProbeData.get());
  } else if (mUseProbeTexture && lighting->GetBakedLightingProbeTextureMtrl() != nullptr) {
    drawContext.mInstance.Append(lighting->GetBakedLightingProbeTextureMtrl());
  } else {
    return;
  }
  drawContext.mInstance.Append(lighting->GetModulationColor());
}

void CSkinnedModelSceneNode::RenderMeshesNoState(CGraphicsDeviceContext& context,
                                                 const CModelRenderableDrawContext& drawContext, EMeshGroup group,
                                                 uint lod, const CMaterialInstance* instance) const {
  mRenderable.RenderMeshesNoState(context, drawContext, group, lod, instance);
}

void CSkinnedModelSceneNode::RenderSmoothMeshes(CGraphicsDeviceContext& context,
                                                const CModelRenderableDrawContext& drawContext, uint lod,
                                                NModelFormat::EMeshClass meshClass) const {
  mRenderable.RenderSmooth(context, drawContext, lod, meshClass);
}

uchar CSkinnedModelSceneNode::GetLodLevelFromSortEntry(const SSceneRenderSortEntry& entry) const {
  return entry.mData;
}

const CRenderSkinnedModel* CSkinnedModelSceneNode::GetSkinnedModel() const { return mRenderable.GetSkinnedModel(); }

CVector3f CSkinnedModelSceneNode::GetProbeEvaluationPosition() const {
  const CAABox& bounds = mRenderable.GetLocalBounds();
  if (bounds.Invalid()) {
    return GetTransform().GetTranslation();
  }
  return GetTransform() * bounds.GetCenterPoint();
}

CBakedLightingProbeHandle& CSkinnedModelSceneNode::BakedLightingProbeHandle() { return mProbeHandle; }

void CSkinnedModelSceneNode::SetAdditionalInstancedParams(CSceneRenderInstancedParams& params,
                                                          const CSceneRenderContext& renderContext) const {}

void CSkinnedModelSceneNode::AddInstanceToBin(const CSceneRenderContext& renderContext,
                                              CSceneRenderInstanced& instanced, const CRenderModel& model,
                                              uchar lod) const {
  CSceneRenderInstancedParams::TBinFlags flags;
  uint states = 0;
  if (mRenderable.HasSwitchedMeshes()) {
    states = mRenderable.GetMeshStates();
    flags.Set(CSceneRenderInstancedParams::kBF_AskForEachMesh, true);
  }
  const uchar group = mGroupId;
  if (const CBakedLightingManager* lighting = renderContext.mBakedLighting) {
    flags.Set(CSceneRenderInstancedParams::kBF_BakedLightingTexture, mHasAtlas);
    if (!mProbeHandle.IsInvalid()) {
      flags.Set(CSceneRenderInstancedParams::kBF_BakedLightingProbes, lighting->HasProbeData(group));
    }
    if (mUseProbeTexture) {
      flags.Set(CSceneRenderInstancedParams::kBF_BakedLightingProbeTexture,
                lighting->GetBakedLightingProbeTextureMtrl() != nullptr);
    }
  }
  const CSceneRenderInstancedParams params(&model, &mRenderable.GetModelDataStorage(), &*mInstanceDesc,
                                           &alloc_scene_render_instance_data< CSceneRenderInstanceData >, group, lod,
                                           flags, states);
  CSceneRenderInstanceData& data = static_cast< CSceneRenderInstanceData& >(instanced.ResolveInstanceData(params));
  data.AddInstance(this);
  if (mRenderable.HasSwitchedMeshes()) {
    data.SetVisibilityState(mRenderable.GetSkinnedModel(), states);
  }
}

// bones is how many the copies before it have in the same draw.
void CSkinnedModelSceneNode::SerializeBaseInstancingData(NRenderInstanced::SInstanceData& data,
                                                         const CSkinningMaterialData& skinning, uint& bones) const {
  const uint count = uint(skinning.GetBoneCount());
  if (bones + count >= 240) { // the shaders' room
    data.mFirstBone = 0;
    bones = count;
  } else {
    data.mFirstBone = uchar(bones);
    bones += count;
  }
  data.mGBufferFlags = mGBufferFlags;
  data.mColor = GetInstanceColor();
  data.mTransform = GetTransform();
}

void CSkinnedModelSceneNode::SetupInstanceDataDescription() {
  if (mInstanceDesc.valid()) {
    return;
  }
  mInstanceDesc.emplace();
  NRenderInstanced::CInstancingRegistration registration;
  registration.AddComponentRegistration(NRenderInstanced::kIBT_Model,
                                        {{EVertexComponent(0xe), NRenderInstanced::TComponentMask(0x3), NRenderInstanced::kCF_8Bit},
                                         {EVertexComponent(0xf), NRenderInstanced::TComponentMask(0xf), NRenderInstanced::kCF_Float},
                                         {EVertexComponent(0x10), NRenderInstanced::TComponentMask(0xf), NRenderInstanced::kCF_Float},
                                         {EVertexComponent(0x11), NRenderInstanced::TComponentMask(0xf), NRenderInstanced::kCF_Float},
                                         {EVertexComponent(0x12), NRenderInstanced::TComponentMask(0xf), NRenderInstanced::kCF_Float}},
                                        &mTransformSlot);
  mRenderable.ModelDataStorage().RegisterInstancingData(registration);
  if (mHasAtlas) {
    NBakedLighting::register_baked_lighting_texture_instancing_components(
        registration, mAtlasSlot,
        [](NRenderInstanced::CSerializationInfo& info, const void* context) {
          const CSkinnedModelSceneNode* node = static_cast< const CSkinnedModelSceneNode* >(context);
          const NBakedLighting::SAtlasLookup& lookup = node->mAtlasData.GetData().GetLookup();
          *reinterpret_cast< NBakedLighting::SAtlasLookup* >(info.BufferDataBytes(node->mAtlasSlot)) = lookup;
        },
        this);
  }
  if (!mProbeHandle.IsInvalid()) {
    NBakedLighting::register_baked_lighting_probes_instancing_components(
        registration, mProbeSlot,
        [](NRenderInstanced::CSerializationInfo& info, const void* context) {
          const CSkinnedModelSceneNode* node = static_cast< const CSkinnedModelSceneNode* >(context);
          const float probe = node->mProbeHandle.GetProbeIndex();
          *reinterpret_cast< float* >(info.BufferDataBytes(node->mProbeSlot)) = probe;
        },
        this);
  }
  registration.FinalizeComponents(*mInstanceDesc);
}

bool CSkinnedModelSceneNode::AddUnsortedToInstancingBin(const CSceneRenderContext& renderContext, uchar lod,
                                                 CSceneRenderBins& bins) {
  if (renderContext.AllowInstancedRender() && mAllowInstancing &&
      mRenderable.AllowInstancedRenderForContext(renderContext)) {
    if (const CRenderModel* model = mRenderable.GetSkinnedModel()) {
      SetupInstanceDataDescription();
      AddInstanceToBin(renderContext, bins.Instanced(), *model, lod);
      return true;
    }
  }
  return false;
}
