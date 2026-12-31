#include "Kyoto/Graphics/CSceneRenderInstanced.hpp"

#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContextCache.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CModelDataSourceStorage.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawHelper.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/reserve_by_doubling.hpp"

// Asks for the shaders that draw copies.
static const CMaterialInstanceData_Query sInstancedQuery(skUnknownMaterialId, TMaterialFlags(1 << kMF_MFIN));

ISceneRenderInstanceData::~ISceneRenderInstanceData() {}

void ISceneRenderInstanceData::BeginDraw(CGraphicsDeviceContext&) {}

void ISceneRenderInstanceData::EndDraw(CGraphicsDeviceContext&) {}

void ISceneRenderInstanceData::SetupInstanceMaterialData(CMaterialInstance&) {}

bool ISceneRenderInstanceData::SetupNextDraw(CGraphicsDeviceContext&) {
  return false;
}

bool ISceneRenderInstanceData::ShouldRenderMesh(uint) const {
  return true;
}

CSceneRenderInstancedParams::CSceneRenderInstancedParams()
: mModel(nullptr)
, mDataSources(nullptr)
, mDesc(nullptr)
, mMakeData(nullptr)
, mBakedLightingGroup(0)
, mLod(0)
, x24_(0) {}

CSceneRenderInstancedParams::CSceneRenderInstancedParams(const CRenderModel* model,
                                                         const CModelDataSourceStorage* dataSources,
                                                         const NRenderInstanced::SInstanceDataDesc* desc,
                                                         FMakeInstanceData makeData, uchar bakedLightingGroup,
                                                         uchar lod, TBinFlags flags, uint x24)
: mModel(model)
, mDataSources(dataSources)
, mDesc(desc)
, mMakeData(makeData)
, mBakedLightingGroup(bakedLightingGroup)
, mLod(lod)
, mFlags(flags)
, x24_(x24) {}

CSceneRenderInstancedEntry::CSceneRenderInstancedEntry(const CSceneRenderInstancedParams& params)
: mParams(params), mData(nullptr), mBuffer(-1) {}

CSceneRenderInstancedEntry::CSceneRenderInstancedEntry(CSceneRenderInstancedEntry&& other)
: mParams(other.mParams), mData(static_cast< TInstanceData&& >(other.mData)), mBuffer(other.mBuffer) {}

CSceneRenderInstancedEntry::~CSceneRenderInstancedEntry() {}

void CSceneRenderInstancedEntry::SetInstanceData(TInstanceData&& data) {
  mData = static_cast< TInstanceData&& >(data);
}

void CSceneRenderInstancedEntry::SetInstanceBufferCacheHandle(int handle) {
  mBuffer = handle;
}

void CSceneRenderInstancedEntry::RenderUnsorted(CGraphicsDeviceContext& context,
                                                const CSceneRenderContext& renderContext) {
  const bool clockwise = mParams.mFlags.Has(CSceneRenderInstancedParams::kBF_FrontFaceClockwise);
  const EFrontFace savedFrontFace = context.GetBoundState().GetFrontFace();
  {
    CGraphicsState state;
    state.SetFrontFace(EFrontFace(clockwise));
    context.BindState(state);
  }
  const ECullMode savedCullMode = context.GetBoundState().GetCullMode();
  {
    CGraphicsState state;
    state.SetCullMode(kCM_Back);
    context.BindState(state);
  }

  const CRenderModel& model = *mParams.mModel;
  {
    CModelRenderableDrawHelper helper(context, renderContext, renderContext.mMaterialInstance, kCF_Greater,
                                      kDWE_Enabled, false, false, nullptr);
    CMaterialInstance& instance = helper.Instance();
    instance.Append(&sInstancedQuery);
    if (mParams.mFlags.Has(CSceneRenderInstancedParams::kBF_VertexBlend) && model.ModelAllowsVertexBlend()) {
      instance.Append(renderContext.mVertexPaintMaterial.get());
    }
    if (const CBakedLightingManager* bakedLighting = renderContext.mBakedLighting) {
      if (mParams.mFlags.Has(CSceneRenderInstancedParams::kBF_BakedLightingTexture)) {
        instance.Append(bakedLighting->GetTextureData(mParams.mBakedLightingGroup));
        instance.Append(bakedLighting->GetModulationColor());
      } else if (mParams.mFlags.Has(CSceneRenderInstancedParams::kBF_BakedLightingProbes)) {
        if (bakedLighting->HasProbeData(mParams.mBakedLightingGroup)) {
          instance.Append(bakedLighting->GetProbeMaterialData());
          instance.Append(bakedLighting->GetModulationColor());
        }
      } else if (mParams.mFlags.Has(CSceneRenderInstancedParams::kBF_BakedLightingProbeTexture)) {
        instance.Append(bakedLighting->GetBakedLightingProbeTextureMtrl());
        instance.Append(bakedLighting->GetModulationColor());
      }
    }
    helper.KeepLinks();

    mData->BeginDraw(context);
    rstl::reserved_vector< uint, 4 > instanceOffsets(4, 0);
    const EMeshGroup group =
        renderContext.mRenderPass == CSceneRenderContext::kRP_2 ? kMG_Shadow : kMG_Unsorted;
    if (mParams.mFlags.Has(CSceneRenderInstancedParams::kBF_AskForEachMesh)) {
      do {
        for (ushort mesh : model.GetMeshes(mParams.mLod, group)) {
          if (mData->ShouldRenderMesh(mesh) &&
              renderContext.mQuery->MeshDrawFilterCheck(model.GetMeshes()[mesh].GetFlags())) {
            helper.SetupStateForMesh_Unsorted(model, mesh, true);
            RenderMesh(context, renderContext, instance, model, mesh, instanceOffsets);
          }
        }
      } while (mData->SetupNextDraw(context));
    } else {
      do {
        for (ushort mesh : model.GetMeshes(mParams.mLod, group)) {
          if (renderContext.mQuery->MeshDrawFilterCheck(model.GetMeshes()[mesh].GetFlags())) {
            helper.SetupStateForMesh_Unsorted(model, mesh, true);
            RenderMesh(context, renderContext, instance, model, mesh, instanceOffsets);
          }
        }
      } while (mData->SetupNextDraw(context));
    }
    mData->EndDraw(context);
  }

  {
    CGraphicsState state;
    state.SetCullMode(savedCullMode);
    context.BindState(state);
  }
  {
    CGraphicsState state;
    state.SetFrontFace(savedFrontFace);
    context.BindState(state);
  }
}

void CSceneRenderInstancedEntry::RenderMesh(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                            CMaterialInstance& instance, const CRenderModel& model, uint meshIndex,
                                            rstl::reserved_vector< uint, 4 >& instanceOffsets) {
  const CRenderMesh& mesh = model.GetMeshes()[meshIndex];
  const CMaterialInstance::SMaterialInstanceLinkState links = instance.GetState();
  if (mParams.mDataSources != nullptr) {
    instance.Append(&mParams.mDataSources->GetMeshMaterialData()[meshIndex]);
  }
  instance.Append(model.GetMaterialCache().GetMaterials()[mesh.GetMaterialIndex()].GetData());
  mData->SetupInstanceMaterialData(instance);

  SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, nullptr, 0, 0);
  const CGraphicsVertexBufferToken& vertexBuffer = model.GetVertexBuffer(mesh);
  const CGraphicsIndexBufferToken& indexBuffer = model.GetIndexBuffer(mesh);
  info.SetIndexData(mesh.GetFirstIndex(), mesh.GetIndexCount());
  info.SetVertexData(vertexBuffer.GetVertexCount());
  const CMaterial* material =
      model.SetupMaterialForRenderMesh(context, mesh, instance, renderContext.mFallbackMaterialInstance,
                                       renderContext.mFallbackTechnique, info);
  if (material != nullptr) {
    mData->SetupInstanceVertexData(info);
    bool bound = true;
    if (info.mInstances.mBuffer != nullptr) {
      SVertexBufferBindLayout layout;
      layout.mBuffers[0] = SVertexBufferBindDesc(&vertexBuffer);
      layout.mBuffers[1] = info.mInstances;
      bound = context.BindVertexBuffer(layout, info.mFirstInstance, instanceOffsets);
    } else if (info.mInstances.mVertexBuffer != nullptr) {
      bound = context.BindVertexBuffer(vertexBuffer, *info.mInstances.mVertexBuffer, info.mFirstInstance,
                                       instanceOffsets);
    }
    if (bound && context.BindIndexBuffer(indexBuffer)) {
      context.DrawInstancedIndexedPrimitives(kPrim_Triangles, info.mFirstIndex, info.mIndexCount,
                                             info.mInstanceCount);
      for (const NRenderInstanced::SInstanceDataEntry& entry : mParams.mDesc->mBuffers) {
        if (entry.mType == NRenderInstanced::kIBT_Mesh) {
          instanceOffsets[entry.mBuffer] += info.mInstanceCount;
        }
      }
      material->DetachMaterial(context, info);
    }
  }
  instance.RestoreState(links);
}

CSceneRenderInstancedJobGraph::CSceneRenderInstancedJobGraph(uint count) : CJobSubgraph(count) {}

CSceneRenderInstancedJobGraph::~CSceneRenderInstancedJobGraph() {}

CSceneRenderInstancedManager::CSceneRenderInstancedManager() {}

CSceneRenderInstancedManager::~CSceneRenderInstancedManager() {
  for (CInstanceBuffer* buffer = mBuffers.first(); buffer != nullptr;) {
    CInstanceBuffer* next = mBuffers.next(*buffer);
    mBuffers.remove(*buffer);
    delete buffer;
    buffer = next;
  }
  for (CSceneRenderInstancedJobGraph* graph = mJobGraphs.first(); graph != nullptr;) {
    CSceneRenderInstancedJobGraph* next = mJobGraphs.next(*graph);
    mJobGraphs.remove(*graph);
    delete graph;
    graph = next;
  }
}

CInstanceBuffer*
CSceneRenderInstancedManager::RemoveInstanceBufferFromFreeList(const NRenderInstanced::SInstanceDataDesc& desc) {
  for (CInstanceBuffer* buffer = mBuffers.first(); buffer != nullptr; buffer = mBuffers.next(*buffer)) {
    if (buffer->GetFormat().GetBits() == desc.mComponentMask.GetBits()) {
      mBuffers.remove(*buffer);
      return buffer;
    }
  }
  return new ("NA", nullptr) CInstanceBuffer(desc);
}

void CSceneRenderInstancedManager::AddInstanceBufferToFreeList(CInstanceBuffer* buffer) {
  if (buffer != nullptr) {
    mBuffers.push_back(*buffer);
  }
}

CSceneRenderInstancedJobGraph* CSceneRenderInstancedManager::RemoveJobGraphFromFreeList() {
  CSceneRenderInstancedJobGraph* graph = mJobGraphs.first();
  if (graph != nullptr) {
    mJobGraphs.remove(*graph);
  }
  return graph;
}

void CSceneRenderInstancedManager::AddJobGraphToFreeList(CSceneRenderInstancedJobGraph* graph) {
  if (graph != nullptr) {
    mJobGraphs.push_back(*graph);
  }
}

CSceneRenderInstanced::CSceneRenderInstanced(NRenderMemory::TAllocator& alloc, uint reserve)
: mAllocator(&alloc)
, mEntries(alloc)
, mNextEntry(0)
, mBuffers(alloc)
, mManager(nullptr)
, mJobGraph(nullptr)
, mReserve(reserve) {}

CSceneRenderInstanced::~CSceneRenderInstanced() {
  if (mManager != nullptr) {
    for (CInstanceBuffer* buffer : mBuffers) {
      mManager->AddInstanceBufferToFreeList(buffer);
    }
    mManager->AddJobGraphToFreeList(mJobGraph);
  }
}

void CSceneRenderInstanced::SetRenderInstancedManager(CSceneRenderInstancedManager* manager) {
  mManager = manager;
}

CSceneRenderInstancedEntry& CSceneRenderInstanced::ResolveInstanceEntry(const CSceneRenderInstancedParams& params) {
  CSceneRenderInstancedKey key(params);
  if (mEntries.empty()) {
    mEntries.reserve(mReserve);
  } else {
    for (uint i = 0; i < mEntries.keys().size(); ++i) {
      if (mEntries.keys()[i] == key) {
        if (CSceneRenderInstancedEntry* entry = mEntries.values().data() + i) {
          return *entry;
        }
        break;
      }
    }
  }
  rstl::reserve_by_doubling(mEntries, mEntries.size() + 1, 1);
  mEntries.insert_unsorted(rstl::move(key), CSceneRenderInstancedEntry(params));
  return mEntries.values().back();
}

void CSceneRenderInstanced::RenderUnsorted_SingleThreaded(CGraphicsDeviceContext& context,
                                                          const CSceneRenderContext& renderContext) {
  if (!mEntries.empty()) {
    SetupRender(context);
    RenderRange(context, renderContext, 0, mEntries.size());
  }
}

void CSceneRenderInstanced::SetupRender(CGraphicsDeviceContext& context) {
  context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
}

void CSceneRenderInstanced::RenderRange(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                        uint first, uint count) {
  for (uint i = first; i != count; ++i) {
    RenderOne(context, renderContext, i);
  }
}

rstl::strong_ptr< NJobSystem::CJob >
CSceneRenderInstanced::GetRenderUnsortedJob(CGraphicsDeviceContextCache& contexts, const CScene& scene,
                                            const CSceneRenderContext& renderContext) {
  if (mEntries.empty()) {
    return rstl::strong_ptr< NJobSystem::CJob >();
  }
  SetupRenderDistributedGraph(contexts, scene, renderContext);
  mJobGraph->PerformResetOnJobs();
  return mJobGraph->GetRoot();
}

CSceneRenderInstancedJobGraph* CSceneRenderInstanced::MakeJobGraph() {
  static const uint skJobCount = 2;
  CSceneRenderInstancedJobGraph* graph = new ("NA", nullptr) CSceneRenderInstancedJobGraph(skJobCount + 1);
  {
    const rstl::strong_ptr< NJobSystem::CJobGroupUnordered > group =
        rstl::make_strong< NJobSystem::CJobGroupUnordered, NJobSystem::CJobGroupUnordered >(skJobCount);
    graph->AddRootGroupJob(group);
  }
  for (uint i = 0; i < skJobCount; ++i) {
    const rstl::strong_ptr< NJobSystem::CJob > job = rstl::make_strong< CRenderInstancedJob, CRenderInstancedJob >();
    graph->AddWorkJob(graph->GetRoot(), job);
  }
  return graph;
}

void CSceneRenderInstanced::SetupRenderDistributedGraph(CGraphicsDeviceContextCache& contexts, const CScene& scene,
                                                        const CSceneRenderContext& renderContext) {
  if (mJobGraph == nullptr) {
    mJobGraph = mManager->RemoveJobGraphFromFreeList();
    if (mJobGraph == nullptr) {
      mJobGraph = MakeJobGraph();
    }
  }
  const NJobSystem::CJobSubgraph::TJobs& jobs = mJobGraph->GetJobs();
  for (NJobSystem::CJobSubgraph::TJobs::const_iterator it = jobs.begin() + mJobGraph->GetGroupCount();
       it != jobs.end(); ++it) {
    static_cast< CRenderInstancedJob* >(it->get())->SetData(contexts, scene, renderContext, *this);
  }
  mNextEntry = 0;
}

void CSceneRenderInstanced::MergeEntries(const CSceneRenderInstanced& other) {
  for (int i = 0; i < other.mEntries.values().size(); ++i) {
    const CSceneRenderInstancedEntry& entry = other.mEntries.values()[i];
    ResolveInstanceData(entry.GetParams()).MergeData(*entry.GetInstanceData());
  }
}

ISceneRenderInstanceData& CSceneRenderInstanced::ResolveInstanceData(const CSceneRenderInstancedParams& params) {
  CSceneRenderInstancedEntry& entry = ResolveInstanceEntry(params);
  if (entry.GetInstanceData() == nullptr) {
    entry.SetInstanceData(CSceneRenderInstancedEntry::TInstanceData(params.mMakeData(*mAllocator)));
  }
  return *entry.GetInstanceData();
}

CSceneRenderInstanced::CSceneRenderInstancedKey::CSceneRenderInstancedKey(const CSceneRenderInstancedParams& params)
: mModel(params.mModel)
, mBakedLightingGroup(params.mBakedLightingGroup)
, mLod(params.mLod)
, mFlags(params.mFlags)
, xc_(params.x24_)
, mComponents(params.mDesc->mComponentMask) {}

bool CSceneRenderInstanced::CSceneRenderInstancedKey::operator==(const CSceneRenderInstancedKey& other) const {
  return mModel == other.mModel && mBakedLightingGroup == other.mBakedLightingGroup && mLod == other.mLod &&
         mFlags.GetBits() == other.mFlags.GetBits() && xc_ == other.xc_ &&
         mComponents.GetBits() == other.mComponents.GetBits();
}

CSceneRenderInstanced::CRenderInstancedJob::CRenderInstancedJob()
: CJob(NJobSystem::EJobClass(0), 0, 0)
, mRenderer(nullptr)
, mScene(nullptr)
, mRenderContext(nullptr)
, mContexts(nullptr) {}

CSceneRenderInstanced::CRenderInstancedJob::~CRenderInstancedJob() {}

void CSceneRenderInstanced::CRenderInstancedJob::SetData(CGraphicsDeviceContextCache& contexts, const CScene& scene,
                                                         const CSceneRenderContext& renderContext,
                                                         CSceneRenderInstanced& renderer) {
  mRenderer = &renderer;
  mScene = &scene;
  mRenderContext = &renderContext;
  mContexts = &contexts;
}

void CSceneRenderInstanced::CRenderInstancedJob::ClearData() {
  mRenderer = nullptr;
  mScene = nullptr;
  mRenderContext = nullptr;
  mContexts = nullptr;
}

NJobSystem::EJobResult CSceneRenderInstanced::CRenderInstancedJob::PerformJob() {
  const uint count = mRenderer->mEntries.size();
  uint index = __atomic_fetch_add(&mRenderer->mNextEntry, 1, __ATOMIC_RELAXED);
  if (index < count) {
    CGraphicsDeviceContextCache::SHandle handle = mContexts->ReserveContext(CGraphicsDeviceContextCache::kRO_First);
    if (CGraphicsDeviceContext* context = handle.mContext.get()) {
      context->Sync(CGraphicsServerDevice::DefaultContext());
      mRenderer->SetupRender(*context);
      do {
        mRenderer->RenderOne(*context, *mRenderContext, index);
        index = __atomic_fetch_add(&mRenderer->mNextEntry, 1, __ATOMIC_RELAXED);
      } while (index < count);
    }
    mContexts->FreeContext(handle);
  }
  return NJobSystem::kJR_Done;
}

void CSceneRenderInstanced::RenderOne(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                      uint index) {
  mEntries.values()[index].RenderUnsorted(context, renderContext);
}

int CSceneRenderInstanced::FindOrBuildInstanceBufferCache(const NRenderInstanced::SInstanceDataDesc& desc) {
  for (int i = 0; i < mBuffers.size(); ++i) {
    if (mBuffers[i]->GetFormat().GetBits() == desc.mComponentMask.GetBits()) {
      return i;
    }
  }
  CInstanceBuffer* buffer = mManager->RemoveInstanceBufferFromFreeList(desc);
  rstl::reserve_by_doubling(mBuffers, mBuffers.size() + 1, 1);
  mBuffers.push_back(buffer);
  return mBuffers.size() - 1;
}

void CSceneRenderInstanced::FinalizeInstanceBuffers(CGraphicsDeviceContext& context) {
  for (CSceneRenderInstancedEntry& entry : mEntries.values()) {
    entry.SetInstanceBufferCacheHandle(FindOrBuildInstanceBufferCache(*entry.GetParams().mDesc));
  }
  for (CInstanceBuffer* buffer : mBuffers) {
    buffer->ResetForWrite();
  }
  for (CSceneRenderInstancedEntry& entry : mEntries.values()) {
    entry.GetInstanceData()->PrepareStreamSpace(entry.GetParams(), *mBuffers[entry.GetInstanceBufferCacheHandle()]);
  }
  for (CInstanceBuffer* buffer : mBuffers) {
    buffer->AllocateAndMapBuffer(context);
  }
  for (CSceneRenderInstancedEntry& entry : mEntries.values()) {
    entry.GetInstanceData()->FinalizeStream(entry.GetParams(), *mBuffers[entry.GetInstanceBufferCacheHandle()]);
  }
  for (CInstanceBuffer* buffer : mBuffers) {
    buffer->UnmapBuffer(context);
  }
}
