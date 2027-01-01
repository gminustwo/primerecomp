#include "Kyoto/Graphics/CSceneRenderGraph.hpp"

#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CScopedCachedContext.hpp"
#include "Kyoto/Graphics/NGraphicsMultithreaded.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"

// How many jobs share the nodes that several can draw at once. The name is a guess, like those of all that isn't a member here.
static const uint skConcurrentJobs = 2;

namespace {

// One more job in a group, for one run.
class CScopedGroupJob {
public:
  inline CScopedGroupJob(const rstl::strong_ptr< NJobSystem::CJobGroup >& group,
                         const rstl::strong_ptr< NJobSystem::CJob >& job) {
    if (group.get() != nullptr && job.get() != nullptr) {
      NJobSystem::CJobGroup::AddToGroup(group, job);
      mGroup = group;
      mJob = job;
    }
  }
  inline ~CScopedGroupJob() {
    if (mGroup.get() != nullptr) {
      mGroup->RemoveFromGroup(mJob);
    }
  }

private:
  rstl::strong_ptr< NJobSystem::CJobGroup > mGroup;
  rstl::strong_ptr< NJobSystem::CJob > mJob;
};

// The part of the nodes that one of the jobs draws.
struct SRange {
  inline SRange(uint job, uint count) {
    const uint each = ((count + skConcurrentJobs - 1) / skConcurrentJobs + 31) & ~31u;
    mFirst = each * job < count ? each * job : count;
    mLast = each * (job + 1) < count ? each * (job + 1) : count;
  }

  uint mFirst;
  uint mLast;
};

} // namespace

CSceneRenderGraph::CSceneRenderGraph(const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts,
                                     FJob concurrentJob, uint count, FJob sequentialJob, void* user,
                                     TFunctorR< void > begin, TFunctorR< void > end)
: mJobs(count + 4), mContexts(contexts), mNextJob(0) {
  rstl::strong_ptr< NJobSystem::CJobGroup > root;
  root = rstl::make_strong< NJobSystem::CJobGroupSequential, NJobSystem::CJobGroupSequential >(2);
  root->SetJobBeginFunctor(begin ? begin : TFunctorR< void >(this, &CSceneRenderGraph::StartRenderGroup));
  root->SetJobEndFunctor(end ? end : TFunctorR< void >(this, &CSceneRenderGraph::EndRenderGroup));
  mJobs.AddRootGroupJob(root);
  mConcurrentJobs = rstl::make_strong< NJobSystem::CJobGroupUnordered, NJobSystem::CJobGroupUnordered >(count + 1);
  mJobs.AddGroupJob(root, mConcurrentJobs);
  for (uint i = 0; i < count; ++i) {
    const rstl::strong_ptr< NJobSystem::CBasicJob > job =
        rstl::make_strong< NJobSystem::CBasicJob, NJobSystem::CBasicJob >(NJobSystem::EJobClass(0), concurrentJob, user);
    mJobs.AddWorkJob(mConcurrentJobs, job);
  }
  const rstl::strong_ptr< NJobSystem::CBasicJob > job =
      rstl::make_strong< NJobSystem::CBasicJob, NJobSystem::CBasicJob >(NJobSystem::EJobClass(0), sequentialJob, user);
  mJobs.AddWorkJob(root, job);
}

void CSceneRenderGraph::StartRenderGroup() {
  mPass.emplace(*mData.mScene, *mData.mRenderContext, mData.mTechnique, mData.mPass);
}

void CSceneRenderGraph::EndRenderGroup() { mPass.clear(); }

CSceneRenderGraph::~CSceneRenderGraph() {}

void CSceneRenderGraph::ResetData(const CSceneRenderGraphData& data) { mData = data; }

void CSceneRenderGraph::ResetForJobbedRun() {
  mJobs.PerformResetOnJobs();
  mNextJob = 0;
}

CSceneRenderUnsortedGraph::CSceneRenderUnsortedGraph(const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts)
: CSceneRenderGraph(contexts, RenderNonInstanced_Concurrent, skConcurrentJobs, RenderNonInstanced_Sequential, this,
                    TFunctorR< void >(), TFunctorR< void >()) {}

const NJobSystem::EJobResult CSceneRenderUnsortedGraph::RenderNonInstanced_Concurrent(void* user) {
  if (CSceneRenderUnsortedGraph* graph = static_cast< CSceneRenderUnsortedGraph* >(user)) {
    const uint job = __atomic_fetch_add(&graph->mNextJob, 1, __ATOMIC_RELAXED);
    const CSceneRenderSort::TEntries& entries =
        graph->mData.mRenderContext->mBins.GetSort(kSRS_UnsortedConcurrent).GetEntries();
    const SSceneRenderSortEntry* const items = entries.data();
    const SRange range(job, entries.size());
    const bool custom = graph->mData.mCustom != nullptr && graph->mData.mCustom->mRenderConcurrent != nullptr;
    if (range.mFirst < range.mLast || custom) {
      CScopedCachedContext scoped(*graph->mContexts, CGraphicsDeviceContextCache::kRO_First);
      if (CGraphicsDeviceContext* context = scoped.Get()) {
        context->Sync(*graph->mData.mContext);
        const NScene::SRenderUnsortedCustom* const own = graph->mData.mCustom;
        if (own != nullptr && own->mRenderConcurrent != nullptr) {
          own->mRenderConcurrent(*graph->mData.mScene, *context, *graph->mData.mRenderContext, job, skConcurrentJobs,
                                 own->mUser);
        }
        for (uint i = range.mFirst; i < range.mLast; ++i) {
          items[i].mNode->RenderUnsortedEntryConcurrent(*graph->mData.mScene, *context, *graph->mData.mRenderContext,
                                                        items[i]);
        }
      }
    }
  }
  return NJobSystem::kJR_Done;
}

const NJobSystem::EJobResult CSceneRenderUnsortedGraph::RenderNonInstanced_Sequential(void* user) {
  if (CSceneRenderUnsortedGraph* graph = static_cast< CSceneRenderUnsortedGraph* >(user)) {
    const CSceneRenderSort::TEntries& entries =
        graph->mData.mRenderContext->mBins.GetSort(kSRS_Unsorted).GetEntries();
    const SSceneRenderSortEntry* const items = entries.data();
    const uint count = entries.size();
    if (count != 0 || graph->mData.mCustom != nullptr) {
      CScopedCachedContext scoped(*graph->mContexts, CGraphicsDeviceContextCache::kRO_Last);
      if (CGraphicsDeviceContext* context = scoped.Get()) {
        context->Sync(*graph->mData.mContext);
        const NScene::SRenderUnsortedCustom* const own = graph->mData.mCustom;
        if (own != nullptr && own->mRender != nullptr) {
          own->mRender(*graph->mData.mScene, *context, *graph->mData.mRenderContext, own->mUser);
        }
        for (uint i = 0; i < count; ++i) {
          items[i].mNode->RenderUnsortedEntry(*graph->mData.mScene, *context, *graph->mData.mRenderContext, items[i]);
        }
      }
    }
  }
  return NJobSystem::kJR_Done;
}

void CSceneRenderUnsortedGraph::Render(const CSceneRenderGraphData& data) {
  if (NRenderDebugDefaults::skEnableMultiThreadedRendering &&
      data.mRenderContext->mBins.GetFlags().Has(NSceneRenderContext::kF_Jobs) &&
      NGraphicsMultithreaded::allowed_by_driver()) {
    ResetData(data);
    ResetForJobbedRun();
    const rstl::strong_ptr< NJobSystem::CJob > instanced =
        data.mRenderContext->mBins.Instanced().GetRenderUnsortedJob(*mContexts, *data.mScene, *data.mRenderContext);
    CScopedGroupJob scoped(mConcurrentJobs, instanced);
    data.mScene->AddSceneJobAndWait(*mJobs.GetRoot());
    mContexts->ExecuteDeferredCommandBuffers(*data.mContext);
    return;
  }
  NSceneRenderGraphs::SContext pass(*data.mScene, *data.mRenderContext, data.mTechnique, data.mPass);
  data.mRenderContext->mBins.Instanced().RenderUnsorted_SingleThreaded(*data.mContext, *data.mRenderContext);
  for (const SSceneRenderSortEntry& entry :
       data.mRenderContext->mBins.GetSort(kSRS_UnsortedConcurrent).GetEntries()) {
    entry.mNode->RenderUnsortedEntryConcurrent(*data.mScene, *data.mContext, *data.mRenderContext, entry);
  }
  for (const SSceneRenderSortEntry& entry : data.mRenderContext->mBins.GetSort(kSRS_Unsorted).GetEntries()) {
    entry.mNode->RenderUnsortedEntry(*data.mScene, *data.mContext, *data.mRenderContext, entry);
  }
  if (data.mCustom != nullptr) {
    if (data.mCustom->mRenderConcurrent != nullptr) {
      for (uint i = 0; i < skConcurrentJobs; ++i) {
        data.mCustom->mRenderConcurrent(*data.mScene, *data.mContext, *data.mRenderContext, i, skConcurrentJobs,
                                        data.mCustom->mUser);
      }
    }
    if (data.mCustom->mRender != nullptr) {
      data.mCustom->mRender(*data.mScene, *data.mContext, *data.mRenderContext, data.mCustom->mUser);
    }
  }
}

CSceneRenderZPassGraph::CSceneRenderZPassGraph(const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts)
: CSceneRenderGraph(contexts, RenderNonInstanced_Concurrent, skConcurrentJobs, RenderNonInstanced_Sequential, this,
                    TFunctorR< void >(), TFunctorR< void >()) {}

const NJobSystem::EJobResult CSceneRenderZPassGraph::RenderNonInstanced_Concurrent(void* user) {
  if (CSceneRenderZPassGraph* graph = static_cast< CSceneRenderZPassGraph* >(user)) {
    const uint job = __atomic_fetch_add(&graph->mNextJob, 1, __ATOMIC_RELAXED);
    const CSceneRenderContext* const renderContext = graph->mData.mRenderContext;
    const CSceneRenderSort::TEntries& entries = renderContext->mBins.GetSort(kSRS_UnsortedConcurrent).GetEntries();
    const SSceneRenderSortEntry* const items = entries.data();
    const SRange range(job, entries.size());
    if (renderContext != nullptr || range.mFirst < range.mLast) { // the first is always so
      CScopedCachedContext scoped(*graph->mContexts, CGraphicsDeviceContextCache::kRO_First);
      if (CGraphicsDeviceContext* context = scoped.Get()) {
        context->Sync(*graph->mData.mContext);
        for (uint i = range.mFirst; i < range.mLast; ++i) {
          items[i].mNode->RenderZPass(*graph->mData.mScene, *context, *graph->mData.mRenderContext, items[i]);
        }
      }
    }
  }
  return NJobSystem::kJR_Done;
}

const NJobSystem::EJobResult CSceneRenderZPassGraph::RenderNonInstanced_Sequential(void* user) {
  if (CSceneRenderZPassGraph* graph = static_cast< CSceneRenderZPassGraph* >(user)) {
    const CSceneRenderSort::TEntries& entries =
        graph->mData.mRenderContext->mBins.GetSort(kSRS_Unsorted).GetEntries();
    const SSceneRenderSortEntry* const items = entries.data();
    const uint count = entries.size();
    if (count != 0 || graph->mData.mCustom != nullptr) {
      CScopedCachedContext scoped(*graph->mContexts, CGraphicsDeviceContextCache::kRO_Last);
      if (CGraphicsDeviceContext* context = scoped.Get()) {
        context->Sync(*graph->mData.mContext);
        for (uint i = 0; i < count; ++i) {
          items[i].mNode->RenderZPass(*graph->mData.mScene, *context, *graph->mData.mRenderContext, items[i]);
        }
      }
    }
  }
  return NJobSystem::kJR_Done;
}

void CSceneRenderZPassGraph::Render(const CSceneRenderGraphData& data) {
  ResetData(data);
  if (NRenderDebugDefaults::skEnableMultiThreadedRendering &&
      data.mRenderContext->mBins.GetFlags().Has(NSceneRenderContext::kF_Jobs) &&
      NGraphicsMultithreaded::allowed_by_driver()) {
    ResetForJobbedRun();
    CScopedGroupJob scoped(mConcurrentJobs, data.mRenderContext->mBins.Instanced().GetRenderUnsortedJob(
                                                *mContexts, *data.mScene, *data.mRenderContext));
    data.mScene->AddSceneJobAndWait(*mJobs.GetRoot());
    mContexts->ExecuteDeferredCommandBuffers(*data.mContext);
    return;
  }
  NSceneRenderGraphs::SContext pass(*data.mScene, *data.mRenderContext, data.mTechnique, data.mPass);
  data.mRenderContext->mBins.Instanced().RenderUnsorted_SingleThreaded(*data.mContext, *data.mRenderContext);
  for (const SSceneRenderSortEntry& entry :
       data.mRenderContext->mBins.GetSort(kSRS_UnsortedConcurrent).GetEntries()) {
    entry.mNode->RenderZPass(*data.mScene, *data.mContext, *data.mRenderContext, entry);
  }
  for (const SSceneRenderSortEntry& entry : data.mRenderContext->mBins.GetSort(kSRS_Unsorted).GetEntries()) {
    entry.mNode->RenderZPass(*data.mScene, *data.mContext, *data.mRenderContext, entry);
  }
}
