#include "Kyoto/Graphics/CModelSceneNode.hpp"

#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CModelSceneNodeInstanceData.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Graphics/NRenderDecalCommands.hpp"
#include "Kyoto/Graphics/NRenderSceneNodeUtil.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Math/CMath.hpp"

namespace {
typedef TSceneNodeMsg1< NSceneNode::kM_0, NBakedLighting::SAtlasLookup, 0x424c414c > TUpdateBakedLightingAtlasMsg;

const CColor4f skNoColor(1.f, 1.f, 1.f, 1.f);
} // namespace

namespace NModelSceneNodeUtil {
uchar get_sort_type_from_flags(NModelSceneNode::TFlags flags) {
  return (flags.GetBits() & 1) != 0 ? 5 : (flags.GetBits() >> 1) & 1;
}

uchar get_gbuffer_render_flags(NModelSceneNode::TFlags flags) { return (flags.GetBits() >> 4) & 3; }
} // namespace NModelSceneNodeUtil

CModelSceneNode::CModelSceneNode(CScene& scene, TNodeId id, const CModelSceneNodeCreateData& createData,
                                 const rstl::ncrc_ptr< CModelSceneNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mBounds(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f))
, mRenderable(CTransform4f::skIdentity, *createData.mStore, createData.mModel, createData.mArea)
, mDepthBias(createData.mDepthBias)
, mAtlasData(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x2b), createData.mAtlas)
, mProbeHandle(CBakedLightingProbeHandle::MakeInvalid())
, mBakedLightingType(-1)
, mSortBias(createData.x84_)
, mSortType(NModelSceneNodeUtil::get_sort_type_from_flags(createData.mFlags))
, mGBufferFlags(NModelSceneNodeUtil::get_gbuffer_render_flags(createData.mFlags))
, x2da_0_((createData.mFlags.GetBits() >> 2) & 1)
, x2da_1_((createData.mFlags.GetBits() >> 6) & 1)
, x2da_2_((createData.mFlags.GetBits() >> 7) & 1)
, mAllowInstancing(false)
, mHasAtlas(false)
, mUseProbeTexture(createData.mLighting.GetFlags().GetBits() & 1)
, mBestLodOnly((createData.mFlags.GetBits() >> 8) & 1)
, mHasShell((createData.mFlags.GetBits() >> 9) & 1) {
  mOverrideData.reset(NRenderSceneNodeUtil::build_material_instance_data_from_overrides(
      *createData.mStore, createData.mMaterials, createData.mArea));
  UpdateModelReadiness(scene);
}

void CModelSceneNode::UpdateModelReadiness(CScene& scene) {
  if (!mRenderable.IsReady()) {
    mRenderable.UpdateModelReadiness(scene, nullptr);
    if (const CRenderModel* model = mRenderable.GetRenderModel()) {
      InitializeBakedLightingMaterialData(*model);
    }
  }
  if (mHasShell && mShellData.get() == nullptr) {
    mShellData = NMaterialSilhouette::create_shell_render_data(scene);
  }
}

CModelSceneNode::~CModelSceneNode() {}

CSceneNodeMsg CModelSceneNode::BuildUpdateBakedLightingAtlasLookupMsg(const NBakedLighting::SAtlasLookup& lookup) {
  return TUpdateBakedLightingAtlasMsg::Build(lookup);
}

void CModelSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  CModelSceneNodeData& data = static_cast< CModelSceneNodeData& >(*mData);
  mRenderable.SetTransform(data.mTransform);
  mRenderable.SetDrawFlags(data.mDrawFlags);
  mRenderable.ConsumeAndClearMaterialVariableData(data.mMaterialVariables.Data());
  if (data.mDirty.GetBits() != 0) {
    if (data.mDirty.Has(CModelSceneNodeData::kDF_State)) {
      mState = data.mState;
    }
    if (data.mDirty.Has(CModelSceneNodeData::kDF_DataSources)) {
      NModelDataSourceInstanceCommandUtil::sync_commands_to_clones(data.mCommands, mCommands);
      for (int i = 0; i < data.mCommands.size(); ++i) {
        if (data.mDirtyDataSources.Has(CModelSceneNodeData::EDataSourceDirtyFlag(i))) {
          data.mCommands[i]->CopyToClone(*mCommands[i]);
        }
      }
      mDirtyDataSources = data.mDirtyDataSources;
      data.mDirtyDataSources = CModelSceneNodeData::TDataSourceDirtyFlags();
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
  if (x2da_1_) {
    mState.mOverrides = CModelRenderState::kOM_UnsortedDepthFirst;
  }
  if (x2da_2_) {
    mState.mOverrides = CModelRenderState::kOM_SortedDepthFirst;
  }
  mAllowInstancing = mState.GetAllowInstancedRender() && mOverrideData.get() == nullptr &&
                     mRenderable.AllowInstancedRenderForFrame();
}

void CModelSceneNode::HandleMsg(CScene& scene, const CSceneNodeMsg& msg) {
  if (msg.GetMsg() != NSceneNode::kM_0) {
    return;
  }
  mAtlasData.Data().SetLookup(TUpdateBakedLightingAtlasMsg::Get(msg));
  if (const CRenderModel* model = mRenderable.GetRenderModel()) {
    InitializeBakedLightingMaterialData(*model);
  }
  mInstanceDesc.clear();
}

void CModelSceneNode::InitializeBakedLightingMaterialData(const CRenderModel& model) {
  mHasAtlas = model.GetMaterialCache().AnyHasFlag(kMF_MFLB) && mAtlasData.GetData().GetLookup().IsValid();
  if (model.ModelAllowsBakedLightingProbes() && !mHasAtlas && !mUseProbeTexture) {
    mProbeHandle = CBakedLightingProbeHandle::MakeInitialized();
    if (mProbeData.get() == nullptr) {
      mProbeData.reset(NEW TMaterialInstanceData_TypedSingle< CMaterialIntData >(
          skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x45), 0));
    }
  } else {
    mProbeHandle = CBakedLightingProbeHandle::MakeInvalid();
    mProbeData.reset();
  }
}

void CModelSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, mRenderable.GetDrawFlags(), mBounds)) {
    result.Add(this);
  }
}

void CModelSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  mRenderable.Simulate(dt);
}

void CModelSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  UpdateModelReadiness(scene);
  if (!mRenderable.IsReady()) {
    return;
  }
  mBounds = mRenderable.GetBounds();
  if (mCommands.size() != 0) {
    for (int i = 0; i < mCommands.size(); ++i) {
      if (mDirtyDataSources.Has(CModelSceneNodeData::EDataSourceDirtyFlag(i))) {
        mRenderable.ProcessModelDataStorageCommand(*mCommands[i]);
      }
    }
    mDirtyDataSources = CModelSceneNodeData::TDataSourceDirtyFlags();
  }
  if (mNewCommands.size() != 0) {
    mRenderable.ProcessModelDataStorageCommands(mNewCommands);
    mNewCommands.clear();
  }
}

void CModelSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                    const CSceneRenderContext& renderContext,
                                                    CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, mRenderable.GetDrawFlags(), mBounds);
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

void CModelSceneNode::RenderablePreRenderForContext(const CScene& scene, const CSceneRenderContext& renderContext,
                                                    CSceneRenderBins& bins) {
  if (!mPreRendered) {
    mRenderable.PreRenderForFirstVisible(scene);
    mPreRendered = true;
  }
  mRenderable.PreRenderForContext(scene, renderContext, bins);
  if (mHasShell) {
    bins.Flags().Set(NSceneRenderContext::kF_ReadsColor, true);
  }
}

void CModelSceneNode::RequestLightProbeIfApplicable(const CSceneRenderContext& renderContext,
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
    const CAABox& bounds = mRenderable.GetLocalBounds();
    const CTransform4f& xf = GetTransform();
    const CVector3f position = bounds.Invalid() ? xf.GetTranslation() : xf * bounds.GetCenterPoint();
    bins.AddLightProbeQuery(&mProbeHandle, group, position);
  }
}

void CModelSceneNode::AddToUnsortedBin(const CSceneRenderContext& renderContext, uchar lod, CSceneRenderBins& bins) {
  if (renderContext.AllowInstancedRender() && mAllowInstancing &&
      mRenderable.AllowInstancedRenderForContext(renderContext)) {
    if (const CRenderModel* model = mRenderable.GetRenderModel()) {
      SetupInstanceDataDescription();
      AddInstanceToBin< CSceneRenderInstanceData >(renderContext, bins.Instanced(), *model, lod);
      return;
    }
  }
  AddSortEntryToBin(bins.Sort(kSRS_UnsortedConcurrent), 0.f, lod);
}

void CModelSceneNode::AddSortEntryToBin(CSceneRenderSort& sort, float bias, uchar lod) const {
  sort.AddSortEntry(SSceneRenderSortEntry(this, lod, bias, mBounds));
}

void CModelSceneNode::RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                    const CSceneRenderContext& renderContext,
                                                    const SSceneRenderSortEntry& entry) const {
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  if (mState.IsForcedSorted()) {
    return;
  }
  const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(mRenderable.GetTransform())));
  const CScopedCullMode cullMode(context, kCM_Back);
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &mState, nullptr, nullptr, 1, 0);
  if (renderContext.mTechnique == EMaterialTechnique(2)) {
    drawContext.AddGBufferFlags(NGBuffer::TRenderFlags(mGBufferFlags));
  }
  const uint lod = entry.mData;
  BindUnsortedMaterialData(drawContext, renderContext);
  RenderUnsortedMeshes(context, drawContext, lod);
}

void CModelSceneNode::ConstructDepthBias(CGraphicsDeviceContext& context,
                                         rstl::optional_object< CScopedGraphicsDepthBias >& bias) const {
  if (mDepthBias.x0_.valid() && *mDepthBias.x0_ != 0.f) {
    bias.emplace(context, mBounds, *mDepthBias.x0_);
  }
}

void CModelSceneNode::BindUnsortedMaterialData(CModelRenderableDrawContext& drawContext,
                                               const CSceneRenderContext& renderContext) const {
  drawContext.mInstance.Append(GetOverrideData());
  BindBakedLightingMaterialData(drawContext, renderContext);
}

void CModelSceneNode::RenderUnsortedMeshes(CGraphicsDeviceContext& context,
                                           const CModelRenderableDrawContext& drawContext, uint lod) const {
  mRenderable.RenderUnsorted(context, drawContext, lod);
}

void CModelSceneNode::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                     const CSceneRenderContext& renderContext,
                                                     const IRenderSceneNodeCustomData* data) const {
  CRenderSceneNode::RenderUnsortedCustomConcurrent(scene, context, renderContext, data);
  if (data == nullptr) {
    return;
  }
  switch (data->GetId()) {
  case NRenderDecal::CDecalForwardRenderCommand::kId:
    RenderDecalCustom(context, renderContext, static_cast< const NRenderDecal::CDecalForwardRenderCommand& >(*data));
    break;
  case NRenderDecal::CDecalDynamicForwardRenderCommand::kId:
    RenderDecalDynamicCustom(context, renderContext,
                             static_cast< const NRenderDecal::CDecalDynamicForwardRenderCommand& >(*data));
    break;
  default:
    break;
  }
}

void CModelSceneNode::RenderDecalCustom(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                        const NRenderDecal::CDecalForwardRenderCommand& command) const {
  const CRenderModel* model = mRenderable.GetRenderModel();
  if (model == nullptr) {
    return;
  }
  const CTransform4f& xf = GetTransform();
  if (!command.mBounds.DoBoundsOverlap(GetBounds())) {
    return;
  }
  context.TransformCache().BindModelToWorld(xf);
  rstl::optional_object< CScopedFrontFace > frontFace;
  if (command.mSetFrontFace) {
    frontFace.emplace(context, EFrontFace(CMath::IsTransformMirrored(xf)));
  }
  for (const ushort meshIndex : model->GetMeshes(0, kMG_All)) {
    const CRenderMesh& mesh = model->GetMeshes()[meshIndex];
    CMaterialExec::DrawIndexedMesh(context, model->GetVertexBuffer(mesh), model->GetIndexBuffer(mesh),
                                   *command.mMaterial, kPrim_Triangles, mesh.GetFirstIndex(), mesh.GetIndexCount(),
                                   renderContext.mTechnique);
  }
}

void CModelSceneNode::RenderDecalDynamicCustom(CGraphicsDeviceContext& context,
                                               const CSceneRenderContext& renderContext,
                                               const NRenderDecal::CDecalDynamicForwardRenderCommand& command) const {
  if (command.mMaterial == nullptr) {
    return;
  }
  const CRenderModel* model = mRenderable.GetRenderModel();
  if (model == nullptr) {
    return;
  }
  const CTransform4f& xf = GetTransform();
  if (!command.mBounds.DoBoundsOverlap(GetBounds())) {
    return;
  }
  context.TransformCache().BindModelToWorld(xf);
  for (const ushort meshIndex : model->GetMeshes(0, kMG_All)) {
    const CRenderMesh& mesh = model->GetMeshes()[meshIndex];
    CMaterialExec::DrawIndexedMesh(context, model->GetVertexBuffer(mesh), model->GetIndexBuffer(mesh),
                                   *command.mMaterial, kPrim_Triangles, mesh.GetFirstIndex(), mesh.GetIndexCount(),
                                   renderContext.mTechnique);
  }
}

void CModelSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                             CSceneRenderContext& renderContext,
                                             const SSceneRenderSortEntry& entry) const {
  const uint lod = entry.mData;
  if (mHasShell && mShellData.get() != nullptr) {
    NMaterialSilhouette::render_model_silhouette(mRenderable, scene, context, renderContext, mBounds, *mShellData);
    if (!mState.IsForcedSorted() && !mRenderable.HasSortedMeshes(lod)) {
      return;
    }
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(GetTransform())));
  const CScopedCullMode cullMode(context, kCM_Back);
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &mState, nullptr, nullptr, 1, 0);
  BindSortedMaterialData(drawContext, renderContext);
  RenderSortedMeshes(context, drawContext, lod);
}

void CModelSceneNode::BindSortedMaterialData(CModelRenderableDrawContext& drawContext,
                                             const CSceneRenderContext& renderContext) const {
  drawContext.mNoDepthFx = x2da_0_;
  drawContext.mInstance.Append(GetOverrideData());
  BindBakedLightingMaterialData(drawContext, renderContext);
}

void CModelSceneNode::RenderSortedMeshes(CGraphicsDeviceContext& context,
                                         const CModelRenderableDrawContext& drawContext, uint lod) const {
  mRenderable.RenderSorted(context, drawContext, lod);
}

void CModelSceneNode::RenderZPass(const CScene& scene, CGraphicsDeviceContext& context,
                                  const CSceneRenderContext& renderContext,
                                  const SSceneRenderSortEntry& entry) const {
  if (!mState.GetShouldRender() || mDepthBias.x0_.valid() || mState.IsForcedSorted()) {
    return;
  }
  const uint lod = entry.mData;
  const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(mRenderable.GetTransform())));
  const CScopedCullMode cullMode(context, kCM_Back);
  const CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                                renderContext.mFallbackMaterialInstance, &mState, nullptr, nullptr, 1,
                                                0);
  mRenderable.RenderZPassMeshes(context, drawContext, lod);
}

const CAABox& CModelSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CModelSceneNode::GetTransform() const { return mRenderable.GetTransform(); }

float CModelSceneNode::GetDepthBias() const { return mDepthBias.x0_.valid() ? *mDepthBias.x0_ : 0.f; }

const CRenderModel* CModelSceneNode::GetRenderModel() const { return mRenderable.GetRenderModel(); }

const CColor4f& CModelSceneNode::GetInstanceColor() const {
  return (mState.mOverrides & CModelRenderState::kOM_Color) != 0 ? mState.mColor : skNoColor;
}

const CBakedLightingProbeHandle& CModelSceneNode::GetBakedLightingProbeHandle() const { return mProbeHandle; }

const CMaterialInstanceData* CModelSceneNode::GetOverrideData() const {
  return mOverrideData.get() != nullptr && mOverrideData->IsReady() ? mOverrideData.get() : nullptr;
}

void CModelSceneNode::BindBakedLightingMaterialData(CModelRenderableDrawContext& drawContext,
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

void CModelSceneNode::RenderMeshesNoState(CGraphicsDeviceContext& context,
                                          const CModelRenderableDrawContext& drawContext, EMeshGroup group,
                                          uint lod) const {
  mRenderable.RenderMeshesNoState(context, drawContext, group, lod);
}

void CModelSceneNode::WriteBaseInstancingComponents(NRenderInstanced::CSerializationInfo& info) const {
  uchar* data = info.BufferDataBytes(mTransformSlot);
  data[1] = mGBufferFlags;
  __builtin_memcpy(data + 0x4, &GetInstanceColor(), sizeof(CColor4f));
  const uchar* xf = reinterpret_cast< const uchar* >(&GetTransform());
  __builtin_memcpy(data + 0x14, xf, 0x10);
  __builtin_memcpy(data + 0x24, xf + 0x10, 0x20);
}

void CModelSceneNode::SetupInstanceDataDescription() {
  if (mInstanceDesc.valid()) {
    return;
  }
  mInstanceDesc.emplace();
  NRenderInstanced::CInstancingRegistration registration;
  NRenderInstanced::add_basic_instancing_components(registration, &mTransformSlot);
  registration.AddSerializationFunction(
      [](NRenderInstanced::CSerializationInfo& info, const void* context) {
        static_cast< const CModelSceneNode* >(context)->WriteBaseInstancingComponents(info);
      },
      this);
  mRenderable.ModelDataStorage().RegisterInstancingData(registration);
  mBakedLightingType = 0;
  if (mHasAtlas) {
    NBakedLighting::register_baked_lighting_texture_instancing_components(
        registration, mAtlasSlot,
        [](NRenderInstanced::CSerializationInfo& info, const void* context) {
          const CModelSceneNode* node = static_cast< const CModelSceneNode* >(context);
          const NBakedLighting::SAtlasLookup& lookup = node->mAtlasData.GetData().GetLookup();
          *reinterpret_cast< NBakedLighting::SAtlasLookup* >(info.BufferDataBytes(node->mAtlasSlot)) = lookup;
        },
        this);
    mBakedLightingType = 1;
  }
  if (!mProbeHandle.IsInvalid()) {
    NBakedLighting::register_baked_lighting_probes_instancing_components(
        registration, mProbeSlot,
        [](NRenderInstanced::CSerializationInfo& info, const void* context) {
          const CModelSceneNode* node = static_cast< const CModelSceneNode* >(context);
          const float probe = node->mProbeHandle.GetProbeIndex();
          *reinterpret_cast< float* >(info.BufferDataBytes(node->mProbeSlot)) = probe;
        },
        this);
    mBakedLightingType = 2;
  }
  registration.FinalizeComponents(*mInstanceDesc);
}

bool CModelSceneNode::AddUnsortedToInstancingBin(const CSceneRenderContext& renderContext, uchar lod,
                                                 CSceneRenderBins& bins) {
  if (renderContext.AllowInstancedRender() && mAllowInstancing &&
      mRenderable.AllowInstancedRenderForContext(renderContext)) {
    if (const CRenderModel* model = mRenderable.GetRenderModel()) {
      SetupInstanceDataDescription();
      AddInstanceToBin< CSceneRenderInstanceData >(renderContext, bins.Instanced(), *model, lod);
      return true;
    }
  }
  return false;
}
