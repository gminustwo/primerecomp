#include "Kyoto/Graphics/CModConSceneNode.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CModConSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModConSceneNodeData.hpp"
#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawHelper.hpp"
#include "Kyoto/Graphics/CModelSceneNode.hpp"
#include "Kyoto/Graphics/CModelSceneNodeInstanceData.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderInstanced.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Graphics/NRenderDecalCommands.hpp"
#include "Kyoto/Graphics/SModConVisualEditBatch.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "rstl/reserve_more.hpp"
#include "rstl/reserved_vector.hpp"

using NModConFormat::CModConData;
using NModConFormat::CModConRenderData;

typedef TSceneNodeMsg1< NSceneNode::kM_2, SModConVisualEditBatch, 'EDIT' > TEditVisualsMsg;

namespace {
// How many jobs put models into bins.
enum { kBinJobCount = 2 };

// One of the models, for its data sources.
class CModConModelDataSourceOwner final : public IModelDataSourceOwner {
public:
  inline CModConModelDataSourceOwner(const CAABox& bounds, CModelDataSourceStorage& storage)
  : mBounds(bounds), mStorage(storage) {}
  ~CModConModelDataSourceOwner() override {}
  void AddDataExclusion(TMaterialDataMask excluded) override { mStorage.AddDataExclusion(excluded); }
  void RemoveDataExclusion(TMaterialDataMask excluded) override { mStorage.RemoveDataExclusion(excluded); }
  CAABox GetBounds() const override { return mBounds; }
  void SetBoundPadding(const CVector3f&) override {}

private:
  const CAABox& mBounds;
  CModelDataSourceStorage& mStorage;
};

// Writes a pass's copies, all with the same configuration, one after the other.
struct SCopyWriter {
  inline SCopyWriter(const void* owner, const NRenderInstanced::TSerializationFunctions& functions)
  : mInfo(owner), mFunctions(functions) {}

  NRenderInstanced::CSerializationInfo mInfo;
  const NRenderInstanced::TSerializationFunctions& mFunctions;
};
} // namespace

static inline bool GetBit(const uchar* bits, uint index) { return (bits[index >> 3] >> (index & 7)) & 1; }

static inline void AndBits(uchar* bits, const uchar* other, uint first, uint last) {
  for (uint i = first >> 3; i < (last + 7) >> 3; ++i) {
    bits[i] &= other[i];
  }
}

static inline bool AreModelsReady(const NModConFormat::TVector< CToken >& models) {
  for (const CToken& token : models) {
    TCachedToken< CRenderModel > model(token);
    if (!model.TryToCache() || !model.GetLast()->GetMaterialCache().IsReady()) {
      return false;
    }
  }
  return true;
}

template < typename T >
static inline rstl::memory_array< const T > AsArray(const NModConFormat::TVector< T >& items) {
  return rstl::memory_array< const T >(&*items.begin(), items.size());
}

CModConSceneNode::CModConSceneNode(CScene& scene, TNodeId id, const CModConSceneNodeCreateData& createData,
                                   const rstl::ncrc_ptr< CModConSceneNodeData >& data)
: CRenderSceneNode(id, createData, data)
, mReady(false)
, x32_1_(false)
, mSharesRenderData(false)
, mTransform(CTransform4f::skIdentity)
, x1a8_(createData.x30_) {
  if (createData.mModCon != CObjectId::Invalid()) {
    mModCon = TCachedToken< CModConData >(createData.mStore->GetObj(
        CObjectTag(__builtin_bswap32(NModConFormat::k4CC_ModConAsset.GetValue()), createData.mModCon,
                   createData.mRequester, nullptr)));
    mModCon->Lock();
  }
  UpdateTokenReadiness(scene);
}

void CModConSceneNode::UpdateTokenReadiness(CScene&) {
  if (mReady) {
    return;
  }
  if (mModCon.valid()) {
    CModConData* const data = mModCon->TryCache();
    if (data == nullptr || !AreModelsReady(data->mModels) || !AreModelsReady(data->mWorldModels)) {
      return;
    }
    ReleaseRenderDataShare();
    mRenderData.reset(data->RequestShareRenderData(this));
    if (mRenderData.get() != nullptr) {
      mSharesRenderData = true;
      mRenderData->Reset(mTransform);
    } else {
      mRenderData.reset(NEW CModConRenderData);
      mRenderData->Allocate(AsArray(data->mModels), AsArray(data->mColors), AsArray(data->x50_),
                            AsArray(data->mModelIndices), AsArray(data->x70_), AsArray(data->x80_),
                            AsArray(data->x90_), AsArray(data->mVisuals), AsArray(data->mAtlasLookups), data->x128_,
                            data->mOctree.get(), NModConFormat::kRAB_No, mTransform);
    }
    mJobContext.mPassData.Alloc(mRenderData->mMeshCount, mRenderData->mModelRefCount);
  }
  mReady = true;
}

CModConSceneNode::~CModConSceneNode() { ReleaseRenderDataShare(); }

void CModConSceneNode::ReleaseRenderDataShare() {
  if (mRenderData.get() != nullptr && mModCon.valid() && mSharesRenderData) {
    if (CModConData* const data = mModCon->TryCache()) {
      data->ReleaseShareRenderData(this, mRenderData.release());
      mSharesRenderData = false;
    }
  }
}

CSceneNodeMsg CModConSceneNode::BuildEditVisualsMsg(const SModConVisualEditBatch& batch) {
  return TEditVisualsMsg::Build(batch);
}

void CModConSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  ProcessSceneNodeMessages(scene);
  const CTransform4f& xf = mData->mTransform;
  if (!(xf == mTransform) && mRenderData.get() != nullptr) {
    mRenderData->UpdateTransform(mTransform, xf);
    mTransform = xf;
  }
}

void CModConSceneNode::ProcessSceneNodeMessages(CScene&) {
  while (!mMessages.empty()) {
    const CSceneNodeMsg& msg = mMessages.front();
    if (msg.GetMsg() == NSceneNode::kM_2) {
      const SModConVisualEditBatch& batch = TEditVisualsMsg::Get(msg);
      for (int i = 0; i < batch.mMoved.size(); ++i) {
        mRenderData->AdjustModelRefTransform(batch.mMoved[i], mTransform * batch.mTransforms[i],
                                             NModConFormat::kRB_No);
      }
      for (int i = 0; i < batch.mSwitched.size(); ++i) {
        const uint index = batch.mSwitched[i];
        uchar& byte = mRenderData->mActive.get()[index >> 3];
        const uchar bit = uchar(1 << (index & 7));
        byte = batch.mActive[i] ? byte | bit : byte & ~bit;
      }
      mRenderData->RebuildTotalBounds(mRenderData->mBounds.get(), mRenderData->mModelRefCount);
    }
    mMessages.pop_front();
  }
}

void CModConSceneNode::HandleMsg(CScene& scene, const CSceneNodeMsg& msg) {
  rstl::reserve_more(mMessages, 1);
  mMessages.push_back(msg);
  ProcessSceneNodeMessages(scene);
}

void CModConSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, CModConSceneNode::GetBounds())) {
    result.Add(this);
  }
}

void CModConSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  if (!mReady) {
    return;
  }
  mRenderData->mSourceManager.Simulate(dt);
  for (int i = 0; i < mRenderData->mSimulated.size(); ++i) {
    const CModConRenderData::SSimulatedStorage& simulated = mRenderData->mSimulated[i];
    CModConModelDataSourceOwner owner(mRenderData->mBounds.get()[simulated.mModelRef], *simulated.mStorage);
    simulated.mStorage->Simulate(owner, dt);
  }
}

void CModConSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  UpdateTokenReadiness(scene);
  if (mReady) {
    CBasics::FastZeroMemory(mRenderData->mSeenRefs.get(), mRenderData->BitBytes());
  }
}

void CModConSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                     const CSceneRenderContext& renderContext,
                                                     CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  if (!mReady || !CheckNodePassesQuery(*renderContext.mQuery, GetBounds())) {
    return;
  }
  bins.AddModConNode(this);
  const NMaterialInstance::TTraits traits = mRenderData->mTraits;
  if (traits.Has(NMaterialInstance::kT_1)) {
    bins.Flags().Set(NSceneRenderContext::kF_ReadsColor, true);
  }
  if (traits.Has(NMaterialInstance::kT_2)) {
    bins.Flags().Set(NSceneRenderContext::kF_ReadsDepth, true);
  }
}

void CModConSceneNode::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                      const CSceneRenderContext& renderContext,
                                                      const IRenderSceneNodeCustomData* data) const {
  CRenderSceneNode::RenderUnsortedCustomConcurrent(scene, context, renderContext, data);
  if (data != nullptr && data->GetId() == NRenderDecal::CDecalForwardRenderCommand::kId) {
    RenderDecalCustom(context, renderContext, static_cast< const NRenderDecal::CDecalForwardRenderCommand& >(*data));
  }
}

void CModConSceneNode::RenderDecalCustom(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                         const NRenderDecal::CDecalForwardRenderCommand& command) const {
  const uint count = mRenderData->mModelRefCount;
  for (uint i = 0; i < count; ++i) {
    if (!command.mBounds.DoBoundsOverlap(mRenderData->mBounds.get()[i])) {
      continue;
    }
    const CRenderModel& model = *mRenderData->mModels.get()[mRenderData->mModelIndices[i]];
    context.TransformCache().BindModelToWorld(mRenderData->mTransforms.get()[i]);
    rstl::optional_object< CScopedFrontFace > frontFace;
    if (command.mSetFrontFace) {
      frontFace.emplace(context, EFrontFace(GetBit(mRenderData->mMirrored.get(), i)));
    }
    for (const ushort meshIndex : model.GetMeshes(0, kMG_All)) {
      const CRenderMesh& mesh = model.GetMeshes()[meshIndex];
      CMaterialExec::DrawIndexedMesh(context, model.GetVertexBuffer(mesh), model.GetIndexBuffer(mesh),
                                     *command.mMaterial, kPrim_Triangles, mesh.GetFirstIndex(), mesh.GetIndexCount(),
                                     renderContext.mTechnique);
    }
  }
}

void CModConSceneNode::RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                     const CSceneRenderContext& renderContext,
                                                     const SSceneRenderSortEntry& entry) const {
  const uint modelRef = entry.mData >> 3;
  const uint lod = entry.mData & 7;
  const CRenderModel& model = *mRenderData->mModels.get()[mRenderData->mModelIndices[modelRef]];
  const CModelDataSourceStorage* const storages = mRenderData->mStorages.data();
  context.TransformCache().BindModelToWorld(mRenderData->mTransforms.get()[modelRef]);

  CModelRenderState state;
  state.mOverrides |= CModelRenderState::kOM_Color;
  state.mColor = mRenderData->mColors[mRenderData->mColorIndices[modelRef]];
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &state, nullptr, nullptr, 1, 0);
  if (renderContext.mTechnique == EMaterialTechnique(2)) {
    drawContext.AddGBufferFlags(NGBuffer::TRenderFlags(mRenderData->mGBufferFlags[modelRef]));
  }
  const CScopedFrontFace frontFace(context, EFrontFace(GetBit(mRenderData->mMirrored.get(), modelRef)));
  const CScopedCullMode cullMode(context, kCM_Back);
  CModelRenderableDrawHelper helper(context, drawContext);
  CMaterialInstance& instance = helper.Instance();

  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialColorData > > atlasData;
  const CBakedLightingManager* const lighting = renderContext.mBakedLighting;
  if (mRenderData->mAtlasLookups.size() != 0 && lighting != nullptr && lighting->HasTextureData(mGroupId)) {
    const NBakedLighting::SAtlasLookup& lookup = mRenderData->mAtlasLookups[modelRef];
    if (lookup.IsValid()) {
      atlasData.emplace(skUnknownMaterialId, TMaterialFlags(), kMDI_BLAL,
                        CColor4f(lookup.mOffsetX, lookup.mOffsetY, lookup.mScaleX, lookup.mScaleY));
      instance.Append(&*atlasData);
      instance.Append(lighting->GetTextureData(mGroupId));
      instance.Append(lighting->GetModulationColor());
    }
  }
  helper.KeepLinks();

  const EMeshGroup meshes = renderContext.mRenderPass == CSceneRenderContext::kRP_2 ? kMG_Shadow : kMG_Unsorted;
  for (const ushort meshIndex : model.GetMeshes(lod, meshes)) {
    const CRenderMesh& mesh = model.GetMeshes()[meshIndex];
    if (!renderContext.mQuery->MeshDrawFilterCheck(mesh.GetFlags())) {
      continue;
    }
    helper.SetupStateForMesh_Unsorted(model, meshIndex, true);
    const CMaterialInstance::SMaterialInstanceLinkState links = instance.GetState();
    instance.Append(&storages[modelRef].GetMeshMaterialData()[meshIndex]);
    SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
    model.SetupMaterialAndRenderMesh(context, mesh, instance, renderContext.mFallbackMaterialInstance,
                                     renderContext.mFallbackTechnique, info);
    instance.RestoreState(links);
  }
}

void CModConSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                              CSceneRenderContext& renderContext,
                                              const SSceneRenderSortEntry& entry) const {
  const uint modelRef = entry.mData >> 3;
  const uint lod = entry.mData & 7;
  const CRenderModel& model = *mRenderData->mModels.get()[mRenderData->mModelIndices[modelRef]];
  const CModelDataSourceStorage* const storages = mRenderData->mStorages.data();
  const CAABox* const bounds = mRenderData->mBounds.get();
  context.TransformCache().BindModelToWorld(mRenderData->mTransforms.get()[modelRef]);

  CModelRenderState state;
  state.mOverrides |= CModelRenderState::kOM_Color;
  state.mColor = mRenderData->mColors[mRenderData->mColorIndices[modelRef]];
  const CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                                renderContext.mFallbackMaterialInstance, &state, nullptr, nullptr, 1,
                                                0);
  const CScopedFrontFace frontFace(context, EFrontFace(GetBit(mRenderData->mMirrored.get(), modelRef)));
  const CScopedCullMode cullMode(context, kCM_Back);
  CModelRenderableDrawHelper helper(context, drawContext);
  CMaterialInstance& instance = helper.Instance();

  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialColorData > > atlasData;
  const CBakedLightingManager* const lighting = renderContext.mBakedLighting;
  if (mRenderData->mAtlasLookups.size() != 0 && lighting != nullptr && lighting->HasTextureData(mGroupId)) {
    const NBakedLighting::SAtlasLookup& lookup = mRenderData->mAtlasLookups[modelRef];
    if (lookup.IsValid()) {
      atlasData.emplace(skUnknownMaterialId, TMaterialFlags(), kMDI_BLAL,
                        CColor4f(lookup.mOffsetX, lookup.mOffsetY, lookup.mScaleX, lookup.mScaleY));
      instance.Append(&*atlasData);
      instance.Append(lighting->GetTextureData(mGroupId));
      instance.Append(lighting->GetModulationColor());
    }
  }
  helper.KeepLinks();

  for (const ushort meshIndex : model.GetMeshes(lod, kMG_Sorted)) {
    const NModelFormat::EMeshClass meshClass = model.GetMeshClass(meshIndex);
    if (!helper.IsSortedMeshClass(meshClass)) {
      continue;
    }
    const CRenderMesh& mesh = model.GetMeshes()[meshIndex];
    if (!renderContext.mQuery->MeshDrawFilterCheck(mesh.GetFlags())) {
      continue;
    }
    helper.SetupStateForMesh_Sorted(meshClass, model.IsMeshTwoSided(meshIndex), bounds[modelRef]);
    const CMaterialInstance::SMaterialInstanceLinkState links = instance.GetState();
    instance.Append(&storages[modelRef].GetMeshMaterialData()[meshIndex]);
    SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
    model.SetupMaterialAndRenderMesh(context, mesh, instance, renderContext.mFallbackMaterialInstance,
                                     renderContext.mFallbackTechnique, info);
    instance.RestoreState(links);
  }
}

void CModConSceneNode::RenderZPass(const CScene& scene, CGraphicsDeviceContext& context,
                                   const CSceneRenderContext& renderContext,
                                   const SSceneRenderSortEntry& entry) const {
  RenderUnsortedEntryConcurrent(scene, context, renderContext, entry);
}

const CAABox& CModConSceneNode::GetBounds() const { return mRenderData->mTotalBounds; }

const CTransform4f& CModConSceneNode::GetTransform() const { return mTransform; }

CModConSceneNode::SPassInstanceTypeData::SPassInstanceTypeData() : mUsedConfigs(0) {}

CModConSceneNode::CPassInstancingData::CPassInstancingData(EBinDataPass pass) : mPass(pass) {}

void CModConSceneNode::CPassInstancingData::Alloc(uint modelCount, uint refCount) {
  mTypeData.mCopyStarts.resize_uninitialized(modelCount);
  mTypeData.mMeshStarts.resize_uninitialized(modelCount);
  mTypeData.mFirstPackets.reserve(modelCount);
  mTypeData.mPackets.reserve(refCount);
  mTypeData.mRefs.resize_uninitialized(refCount);
  mTypeData.mFirstCopyPackets.reserve(modelCount);
  mTypeData.mCopyPackets.reserve(refCount);
  mTypeData.mCopyRefs.resize_uninitialized(refCount);
  mTypeData.mCopyBatches.resize_uninitialized(refCount);
}

void CModConSceneNode::CPassInstancingData::ResetForContext() {
  for (rstl::ncrc_ptr< CInstancingMetaData >& metaData : mTypeData.mMetaData) {
    metaData = rstl::ncrc_ptr< CInstancingMetaData >();
  }
}

void CModConSceneNode::CPassInstancingData::GenerateBinningPackets(
    SPassInstanceTypeData& data, uint first, uint last, const rstl::pair< uint, uint >* ranges, const uchar* visible,
    const uchar* instanced, const uchar* mirrored, const uchar* lods, const uchar* configs,
    const CRenderModel** models, uint configCount) {
  data.mFirstPackets.clear();
  data.mPackets.clear();
  data.mFirstCopyPackets.clear();
  data.mCopyPackets.clear();
  data.mCopyBatches.clear();

  ushort copyStarts[2];
  ushort meshStarts[2];
  CBasics::FastZeroMemory(copyStarts, sizeof(copyStarts));
  CBasics::FastZeroMemory(meshStarts, sizeof(meshStarts));
  uint usedConfigs = 0;
  ushort firstCopyRef = 0;
  ushort firstRef = 0;
  for (uint i = first; i < last; ++i) {
    const CRenderModel& model = *models[i];
    data.mFirstPackets.push_back(ushort(data.mPackets.size()));
    data.mFirstCopyPackets.push_back(ushort(data.mCopyPackets.size()));
    for (uint config = 0; config < configCount; ++config) {
      data.mCopyStarts[i][config] = copyStarts[config];
      data.mMeshStarts[i][config] = meshStarts[config];
    }

    ushort copyCounts[2][8][2]; // by configuration, level of detail, and whether mirrored
    ushort counts[8];
    CBasics::FastZeroMemory(copyCounts, sizeof(copyCounts));
    CBasics::FastZeroMemory(counts, sizeof(counts));
    const rstl::pair< uint, uint >& range = ranges[i];
    data.mPending.clear();
    data.mPending.reserve(range.second - range.first);
    data.mPendingCopies.clear();
    data.mPendingCopies.reserve(range.second - range.first);
    for (uint modelRef = range.first; modelRef < range.second; ++modelRef) {
      if (!GetBit(visible, modelRef)) {
        continue;
      }
      const uint lod = lods[modelRef];
      const bool asCopy = GetBit(instanced, modelRef) && model.GetMeshes(lod, kMG_Unsorted).size() != 0;
      if (asCopy) {
        ++copyCounts[configs[modelRef]][lod][GetBit(mirrored, modelRef)];
      } else {
        ++counts[lod];
      }
      const SModelRef ref = {modelRef, model.GetMeshes(lod, kMG_Unsorted).size() != 0,
                             model.GetMeshes(lod, kMG_Sorted).size() != 0};
      (asCopy ? data.mPendingCopies : data.mPending).push_back(ref);
    }

    ushort copyPackets[2][8][2];
    for (uint config = 0; config < configCount; ++config) {
      for (uint lod = 0; lod < 8; ++lod) {
        for (uint side = 0; side < 2; ++side) {
          const ushort count = copyCounts[config][lod][side];
          if (count == 0) {
            continue;
          }
          copyPackets[config][lod][side] = ushort(data.mCopyPackets.size());
          const ushort meshCount = ushort(model.GetMeshes(lod, kMG_Unsorted).size());
          data.mCopyPackets.push_back(
              SCopyPacket{uchar(config), uchar(lod), ushort(side), meshCount, 0, firstCopyRef});
          firstCopyRef += count;
          usedConfigs |= 1u << config;
          copyStarts[config] += count;
          meshStarts[config] += count * meshCount;
        }
      }
    }
    for (const SModelRef& ref : data.mPendingCopies) {
      const uint modelRef = ref.mIndex;
      SCopyPacket& packet =
          data.mCopyPackets[copyPackets[configs[modelRef]][lods[modelRef]][GetBit(mirrored, modelRef)]];
      data.mCopyRefs[packet.mFirst + packet.mCount] = ref;
      ++packet.mCount;
    }

    ushort packets[8];
    for (uint lod = 0; lod < 8; ++lod) {
      if (counts[lod] != 0) {
        packets[lod] = ushort(data.mPackets.size());
        data.mPackets.push_back(SModelPacket{0, firstRef, uchar(lod)});
        firstRef += counts[lod];
      }
    }
    for (const SModelRef& ref : data.mPending) {
      SModelPacket& packet = data.mPackets[packets[lods[ref.mIndex]]];
      data.mRefs[packet.mFirst + packet.mCount] = ref;
      ++packet.mCount;
    }
  }
  data.mUsedConfigs = usedConfigs;
  data.mCopyBatches.resize_uninitialized(ulong(long(data.mCopyPackets.size())));
}

CModConSceneNode::SInstancingCounts::SInstancingCounts() : x0_(), x10_(), x20_(0) {}

CModConSceneNode::SInstancingCounts::SInstancingCounts(const rstl::array< ushort, 8 >& x0,
                                                       const rstl::array< ushort, 8 >& x10, uint x20)
: x0_(x0), x10_(x10), x20_(x20) {}

CModConSceneNode::SInstanceBufferData::SInstanceBufferData(const NRenderInstanced::SInstanceDataEntry& entry,
                                                           const NRenderInstanced::TComponents& components, uint count)
: mCount(count)
, mSize(entry.mStride * count)
, mComponents(components)
, mEntryComponents(entry.mComponents)
, mBuffer(rstl::make_ncrc_ptr< NRenderInstanced::CInstancingBufferData >(
      rstl::single_ptr< uchar >(static_cast< uchar* >(__malloc_for_cache_line_private(mSize))), mSize,
      entry.mComponents)) {}

CModConSceneNode::CInstancingMetaData::CInstancingMetaData(const NRenderInstanced::SInstanceDataDesc& desc)
: mBuffers(ulong(long(desc.mBuffers.size())), rstl::ncrc_ptr< SInstanceBufferData >())
, mComponents(desc.mComponentMask) {}

CModConSceneNode::CInstancingMetaData::~CInstancingMetaData() {}

CModConSceneNode::SPreRenderForContextJobContext::SPreRenderForContextJobContext()
: mScene(nullptr), mRenderContext(nullptr), mPassData(kBDP_0) {}

void CModConSceneNode::CheckVisibility(const CSceneRenderContext& renderContext, uint first, uint last) {
  CheckBoundsVisibility(renderContext, first, last);
  if (renderContext.mRenderPass == CSceneRenderContext::kRP_2) {
    CheckShadowCasting(first, last);
  }
}

void CModConSceneNode::CheckBoundsVisibility(const CSceneRenderContext& renderContext, uint first, uint last) {
  const CSceneRenderQuery& query = *renderContext.mQuery;
  const CAABox* const bounds = mRenderData->mBounds.get() + first;
  uchar* const visible = mRenderData->mVisibleRefs.get() + (first >> 3);
  query.CheckVisibleRange(bounds, visible, last - first, GetFrustumForNode(query));
  if (mRenderData->mActive.get() != nullptr) {
    AndBits(mRenderData->mVisibleRefs.get(), mRenderData->mActive.get(), first, last);
  }
}

void CModConSceneNode::CheckShadowCasting(uint first, uint last) {
  AndBits(mRenderData->mVisibleRefs.get(), mRenderData->mShadowCasters.begin(), first, last);
}

void CModConSceneNode::CheckOctreeVisibility(const CSceneRenderContext& renderContext, const CRenderOctree& octree) {
  const CFrustumPlanes& frustum = GetFrustumForNode(*renderContext.mQuery);
  const uint count = mRenderData->mOctreeRefCount;
  rstl::vector< uint >& visible = mRenderData->mOctreeVisible;
  rstl::vector< uint >& inside = mRenderData->mOctreeInside;
  if (visible.size() == 0) {
    visible.resize(octree.GetVisWordCount(), 0u);
    inside.resize(octree.GetVisWordCount(), 0u);
  } else {
    __builtin_memset(visible.data(), 0, visible.size() * sizeof(uint));
    if (inside.size() != 0) {
      __builtin_memset(inside.data(), 0, inside.size() * sizeof(uint));
    }
  }
  const CFrustumPlanes localFrustum =
      CFrustumPlanes::BuildTransformedUsing8Corners(GetTransform().GetInverse(), frustum);
  octree.CheckFrustumPlanes(visible, inside, localFrustum, nullptr);

  uchar* const visibleRefs = mRenderData->mVisibleRefs.get();
  const uchar* const visibleBytes = reinterpret_cast< const uchar* >(visible.data());
  const uchar* const insideBytes = reinterpret_cast< const uchar* >(inside.data());
  const uint bytes = (count + 7) >> 3;
  for (uint i = 0; i < bytes; ++i) {
    visibleRefs[i] = visibleBytes[i];
  }
  // The octree only knows about its nodes: this looks at the models themselves.
  const CAABox* const bounds = mRenderData->mBounds.get();
  for (uint i = 0; i < count; ++i) {
    if (GetBit(visibleRefs, i) && !GetBit(insideBytes, i) && !frustum.BoxInFrustumPlanes(bounds[i])) {
      visibleRefs[i >> 3] &= ~uchar(1 << (i & 7));
    }
  }
  // Those after the octree's that share its last byte.
  const uint aligned = (count + 7) & ~7u;
  const uint end = mRenderData->mModelRefCount <= aligned ? mRenderData->mModelRefCount : aligned;
  for (uint i = count; i < end; ++i) {
    const bool isVisible = frustum.BoxInFrustumPlanes(mRenderData->mBounds.get()[i]);
    uchar& byte = mRenderData->mVisibleRefs.get()[i >> 3];
    const uchar bit = uchar(1 << (i & 7));
    byte = isVisible ? byte | bit : byte & ~bit;
  }
  if (mRenderData->mActive.get() != nullptr) {
    AndBits(mRenderData->mVisibleRefs.get(), mRenderData->mActive.get(), 0, count);
  }
}

void CModConSceneNode::PickLodLevels(const CSceneRenderContext& renderContext, uint first, uint last) {
  const uchar* const visible = mRenderData->mVisibleRefs.get();
  uchar* const lods = mRenderData->mLods.get();
  uchar* const masks = mRenderData->mLodMasks.get();
  for (uint i = first; i < last; ++i) {
    const CModConRenderData::TModelRefRange& range = mRenderData->mModelRefRanges.get()[i];
    const uint end = range.second;
    const CRenderModel& model = *mRenderData->mModels.get()[i];
    uint mask = 0;
    for (uint modelRef = range.first; modelRef < end; ++modelRef) {
      if (!GetBit(visible, modelRef)) {
        continue;
      }
      uchar& lod = lods[modelRef];
      model.PickLodLevels(renderContext.mLodParams, mRenderData->mCenters.get() + modelRef,
                          mRenderData->mRadiiSquared.get() + modelRef,
                          mRenderData->mInvScalesSquared.get() + modelRef, &lod, 1);
      lod += (mRenderData->mLodBiases[modelRef >> 1] >> ((modelRef & 1) * 4)) & 0xf;
      const uchar lowest = uchar(model.GetLods().size() - 1);
      lod = lowest <= lod ? lowest : lod;
      mask |= 1u << lod;
    }
    masks[i] = uchar(mask);
  }
}

void CModConSceneNode::UpdateVisibilityForFrame() {
  uchar* const seen = mRenderData->mSeenRefs.get();
  const uchar* const visible = mRenderData->mVisibleRefs.get();
  const uint bytes = (mRenderData->mModelRefCount + 7) >> 3;
  for (uint i = 0; i < bytes; ++i) {
    seen[i] |= visible[i];
  }
}

void CModConSceneNode::UpdateDataForVisibleRefs(const CScene& scene, const CSceneRenderContext& renderContext,
                                                uint first, uint last) {
  for (uint i = first; i < last; ++i) {
    if (!GetBit(mRenderData->mVisibleRefs.get(), i)) {
      continue;
    }
    const bool forFirstVisible = GetBit(mRenderData->mFirstVisibleRefs.get(), i);
    const bool forContext = GetBit(mRenderData->mContextRefs.get(), i);
    if (!forFirstVisible && !forContext) {
      continue;
    }
    CModelDataSourceStorage& storage = mRenderData->mStorages[i];
    CModConModelDataSourceOwner owner(mRenderData->mBounds.get()[i], storage);
    if (forFirstVisible && !GetBit(mRenderData->mSeenRefs.get(), i)) {
      storage.PreRenderForFirstVisible(scene, owner);
    }
    if (forContext) {
      storage.PreRenderForContext(scene, renderContext, owner);
    }
  }
}

void CModConSceneNode::SetupInstancingDataForPass(CPassInstancingData& pass, const uchar* instanced,
                                                  const uchar* configs) {
  SPassInstanceTypeData& data = pass.mTypeData;
  pass.GenerateBinningPackets(data, 0, mRenderData->mMeshCount, mRenderData->mModelRefRanges.get(),
                              mRenderData->mVisibleRefs.get(), instanced, mRenderData->mMirrored.get(),
                              mRenderData->mLods.get(), configs, mRenderData->mModels.get(),
                              uint(mRenderData->mConfigs.size()));
  for (uint i = 0; i < uint(mRenderData->mConfigs.size()); ++i) {
    if (((data.mUsedConfigs >> i) & 1) == 0) {
      data.mMetaData[i] = rstl::ncrc_ptr< CInstancingMetaData >();
      continue;
    }
    const NRenderInstanced::SInstanceDataDesc& desc = mRenderData->mConfigs[i].mDesc;
    const rstl::ncrc_ptr< CInstancingMetaData > metaData = AllocInstancingMetaData(desc);
    if (desc.mBuffers.size() != 0) {
      metaData->mBuffers[0] =
          AllocInstancingBufferData(desc.mBuffers[0], desc.mComponentMask, mRenderData->mModelRefCount);
    }
    data.mMetaData[i] = metaData;
  }
}

rstl::ncrc_ptr< CModConSceneNode::CInstancingMetaData >&
CModConSceneNode::AllocInstancingMetaData(const NRenderInstanced::SInstanceDataDesc& desc) {
  for (rstl::ncrc_ptr< CInstancingMetaData >& metaData : mMetaData) {
    if (metaData.GetRefCount() == 1 && metaData->mComponents.GetBits() == desc.mComponentMask.GetBits()) {
      return metaData;
    }
  }
  const rstl::ncrc_ptr< CInstancingMetaData > metaData = rstl::make_ncrc_ptr< CInstancingMetaData >(desc);
  rstl::reserve_more(mMetaData, 1);
  mMetaData.push_back(metaData);
  return mMetaData.back();
}

rstl::ncrc_ptr< CModConSceneNode::SInstanceBufferData >&
CModConSceneNode::AllocInstancingBufferData(const NRenderInstanced::SInstanceDataEntry& entry,
                                            const NRenderInstanced::TComponents& components, const uint count) {
  for (rstl::ncrc_ptr< SInstanceBufferData >& buffer : mInstanceBuffers) {
    if (buffer.GetRefCount() == 1 && buffer->mEntryComponents.GetBits() == entry.mComponents.GetBits() &&
        buffer->mComponents.GetBits() == components.GetBits() && count <= buffer->mCount &&
        buffer->mBuffer->CheckReadyForUse()) {
      return buffer;
    }
  }
  const rstl::ncrc_ptr< SInstanceBufferData > buffer =
      rstl::make_ncrc_ptr< SInstanceBufferData >(entry, components, count);
  rstl::reserve_more(mInstanceBuffers, 1);
  mInstanceBuffers.push_back(buffer);
  return mInstanceBuffers.back();
}

inline void CModConSceneNode::AddSortEntry(SSortBinData::TEntries& entries, const SModelRef& ref, uchar lod) const {
  rstl::reserve_more(entries, 1);
  entries.emplace_back(this, ref.mIndex << 3 | lod, 0.f, mRenderData->mBounds.get()[ref.mIndex]);
}

// Which of the packets are a model's.
template < typename T >
static inline rstl::pair< uint, uint > GetPacketRange(const rstl::vector< ushort >& firstPackets,
                                                      const rstl::vector< T >& packets, uint model) {
  const uint count = uint(firstPackets.size());
  const uint first = model < count ? firstPackets[model] : uint(packets.size());
  const uint last = model + 1 < count ? firstPackets[model + 1] : uint(packets.size());
  return rstl::pair< uint, uint >(first, last);
}

void CModConSceneNode::BinDataForPass(uint first, uint last, CPassInstancingData& pass, SSortBinData& bins) {
  SPassInstanceTypeData& data = pass.mTypeData;
  SPassInstanceTypeData::TStarts copyStarts = data.mCopyStarts[first];
  SPassInstanceTypeData::TStarts meshStarts = data.mMeshStarts[first];
  const SPassInstanceTypeData::TStarts* const starts[2] = {&copyStarts, &meshStarts};
  rstl::reserved_vector< rstl::optional_object< SCopyWriter >, 2 > writers;
  for (uint i = 0; i < uint(mRenderData->mConfigs.size()); ++i) {
    writers.push_back(rstl::optional_object< SCopyWriter >());
    const CInstancingMetaData* const metaData = data.mMetaData[i].get();
    if (metaData == nullptr) {
      continue;
    }
    const CModConRenderData::SInstanceConfig& config = mRenderData->mConfigs[i];
    rstl::optional_object< SCopyWriter >& writer = writers.back();
    writer.emplace(&config, config.mDesc.mFunctions);
    for (int buffer = 0; buffer < metaData->mBuffers.size(); ++buffer) {
      if (const SInstanceBufferData* const bufferData = metaData->mBuffers[buffer].get()) {
        const uint stride = bufferData->mCount != 0 ? bufferData->mSize / bufferData->mCount : 0;
        writer->mInfo.SetBufferAndStride(NRenderInstanced::EInstanceBufferType(buffer),
                                         bufferData->mBuffer->Data() + stride * (*starts[buffer])[i], stride);
      }
    }
  }

  for (uint model = first; model < last; ++model) {
    const rstl::pair< uint, uint > packets = GetPacketRange(data.mFirstCopyPackets, data.mCopyPackets, model);
    for (uint i = packets.first; i < packets.second; ++i) {
      const SCopyPacket& packet = data.mCopyPackets[i];
      SCopyWriter& writer = *writers[packet.mConfig];
      const CModConRenderData::SInstanceConfig& config = mRenderData->mConfigs[packet.mConfig];
      for (uint copy = 0; copy < packet.mCount; ++copy) {
        const SModelRef ref = data.mCopyRefs[packet.mFirst + copy];
        writer.mInfo.SetIndex(ref.mIndex);
        writer.mInfo.SetCount(packet.mCount);
        for (int function = 0; function < writer.mFunctions.size(); ++function) {
          writer.mFunctions[function](writer.mInfo, config.mDesc.mContexts[function]);
        }
        writer.mInfo.IncrementBuffersForInstance();
        if (ref.mHasSorted) {
          AddSortEntry(bins.mSorted, ref, packet.mLod);
        }
      }
      SCopyBatch& batch = data.mCopyBatches[i];
      batch.mModelRef = data.mCopyRefs[packet.mFirst].mIndex;
      batch.mFirstCopy = copyStarts[packet.mConfig];
      batch.mFirstMesh = meshStarts[packet.mConfig];
      batch.mCount = packet.mCount;
      batch.mMeshCount = ushort(packet.mMeshCount * packet.mCount);
      batch.mModel = ushort(model);
      batch.mMirrored = packet.mMirrored;
      batch.mConfig = packet.mConfig;
      batch.mLod = packet.mLod;
      copyStarts[packet.mConfig] += packet.mCount;
      meshStarts[packet.mConfig] += batch.mMeshCount;
    }
  }

  for (uint model = first; model < last; ++model) {
    const rstl::pair< uint, uint > packets = GetPacketRange(data.mFirstPackets, data.mPackets, model);
    for (uint i = packets.first; i < packets.second; ++i) {
      const SModelPacket& packet = data.mPackets[i];
      for (uint k = 0; k < packet.mCount; ++k) {
        const SModelRef ref = data.mRefs[packet.mFirst + k];
        if (ref.mHasUnsorted) {
          AddSortEntry(bins.mUnsorted, ref, packet.mLod);
        }
        if (ref.mHasSorted) {
          AddSortEntry(bins.mSorted, ref, packet.mLod);
        }
      }
    }
  }
}

void CModConSceneNode::BeforePreRenderForContextJobs(const CScene& scene, const CSceneRenderContext& renderContext) {
  if (mJobContext.mSortBins.size() == 0) {
    mJobContext.mSortBins.resize(kBinJobCount, SSortBinData());
  }
  mJobContext.mScene = &scene;
  mJobContext.mRenderContext = &renderContext;
  mJobContext.mPassData.ResetForContext();
  for (SSortBinData& bins : mJobContext.mSortBins) {
    bins.mUnsorted.clear();
    bins.mSorted.clear();
  }
}

void CModConSceneNode::AfterPreRenderForContextJobs(const CSceneRenderContext& renderContext,
                                                    CSceneRenderBins& bins) {
  for (const SSortBinData& sortBins : mJobContext.mSortBins) {
    bins.Sort(kSRS_UnsortedConcurrent).AddSortEntries(sortBins.mUnsorted.data(), uint(sortBins.mUnsorted.size()));
    bins.Sort(kSRS_Sorted).AddSortEntries(sortBins.mSorted.data(), uint(sortBins.mSorted.size()));
  }
  FinalizeInstanceDataToMainBins(renderContext, mJobContext.mPassData, bins.Instanced());
}

void CModConSceneNode::FinalizeInstanceDataToMainBins(const CSceneRenderContext& renderContext,
                                                      CPassInstancingData& pass, CSceneRenderInstanced& instanced) {
  for (const SCopyBatch& batch : pass.mTypeData.mCopyBatches) {
    const CInstancingMetaData* const metaData = pass.mTypeData.mMetaData[batch.mConfig].get();
    if (metaData == nullptr) {
      continue;
    }
    const CModConRenderData::SInstanceConfig& config = mRenderData->mConfigs[batch.mConfig];
    CSceneRenderInstancedParams::TBinFlags flags;
    flags.Set(CSceneRenderInstancedParams::kBF_FrontFaceClockwise, (batch.mMirrored & 1) != 0);
    flags.Set(CSceneRenderInstancedParams::kBF_BakedLightingTexture,
              config.mTraits.Has(NModConFormat::kIBT_BakedLighting));
    CSceneRenderInstancedParams params(
        mRenderData->mModels.get()[batch.mModel], &mRenderData->mStorages[batch.mModelRef], &config.mDesc,
        &alloc_scene_render_instance_data< CModelSceneNode::CSceneRenderInstanceData >, mGroupId, batch.mLod, flags,
        0);
    SetupAdditionalInstanceParams(renderContext, params, batch.mModelRef);
    for (int i = 0; i < metaData->mBuffers.size(); ++i) {
      const SInstanceBufferData* const bufferData = metaData->mBuffers[i].get();
      if (bufferData == nullptr) {
        continue;
      }
      const uint stride = config.mDesc.mBuffers[i].mStride;
      const uint first = i == 0 ? batch.mFirstCopy : batch.mFirstMesh;
      const uint count = i == 0 ? batch.mCount : batch.mMeshCount;
      const NRenderInstanced::SDataSegment segment(bufferData->mBuffer, stride * first, stride * count, uint(i));
      static_cast< CModelSceneNode::CSceneRenderInstanceData& >(instanced.ResolveInstanceData(params))
          .AddDataSegment(segment);
    }
  }
}

bool CModConSceneNode::PerformDutyOnRange(NModCon::EDuty duty, ushort job, uint first, uint count) {
  const uint last = first + count;
  switch (duty) {
  case NModCon::kD_CheckVisibility: {
    const CSceneRenderContext& renderContext = *mJobContext.mRenderContext;
    if (const CRenderOctree* const octree = mRenderData->mOctree) {
      const uint octreeRefs = mRenderData->mOctreeRefCount;
      const uint aligned = (octreeRefs + 7) & ~7u;
      if (first == 0) {
        CheckOctreeVisibility(renderContext, *octree);
        if (renderContext.mRenderPass == CSceneRenderContext::kRP_2) {
          CheckShadowCasting(0, octreeRefs);
        }
      }
      first = first <= aligned ? aligned : first;
    }
    if (first < last) {
      CheckVisibility(renderContext, first, last);
    }
    break;
  }
  case NModCon::kD_PickLodLevels:
    if (first < last) {
      PickLodLevels(*mJobContext.mRenderContext, first, last);
    }
    break;
  case NModCon::kD_SetupInstancing: {
    const CSceneRenderContext::ERenderPass renderPass = mJobContext.mRenderContext->mRenderPass;
    const uchar* const instanced = mJobContext.mRenderContext->AllowInstancedRender()
                                       ? mRenderData->mInstancedRefs[renderPass].get()
                                       : mRenderData->mNoRefs.get();
    SetupInstancingDataForPass(mJobContext.mPassData, instanced, mRenderData->mConfigIndices[renderPass].get());
    break;
  }
  case NModCon::kD_BinData:
    if (first < last) {
      BinDataForPass(first, last, mJobContext.mPassData, mJobContext.mSortBins[job]);
    }
    break;
  case NModCon::kD_UpdateVisibleRefs:
    if (first < last) {
      UpdateDataForVisibleRefs(*mJobContext.mScene, *mJobContext.mRenderContext, first, last);
    }
    break;
  case NModCon::kD_RememberVisible:
    UpdateVisibilityForFrame();
    break;
  default:
    return false;
  }
  return true;
}

void CModConSceneNode::SetupAdditionalInstanceParams(const CSceneRenderContext& renderContext,
                                                     CSceneRenderInstancedParams& params, uint modelRef) {}

CModConSceneNode::SPassInstanceTypeData::~SPassInstanceTypeData() {}
