#include "Kyoto/Graphics/CScenePreRenderForContextGraph.hpp"

#include "Kyoto/Graphics/CModConManager.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CScopedCachedContext.hpp"
#include "Kyoto/Graphics/NGraphicsMultithreaded.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"

// How many jobs share the nodes. The name is a guess.
static const uint skConcurrentJobs = 2;

CScenePreRenderForContextGraphData::CScenePreRenderForContextGraphData(const CScene* scene,
                                                                       const CGraphicsDeviceContext* context,
                                                                       CSceneRenderContext* renderContext,
                                                                       TRenderSceneNodeList* nodes,
                                                                       NScene::SPreRenderForContextCustom* custom,
                                                                       const CTransform4f& camera)
: mScene(scene), mContext(context), mCamera(camera), mRenderContext(renderContext), mNodes(nodes), mCustom(custom) {}

CScenePreRenderForContextGraph::CScenePreRenderForContextGraph(
    const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts)
: mContexts(contexts), mNextJob(0) {
  mJobs.Init(skConcurrentJobs);
  for (uint i = 0; i < skConcurrentJobs; ++i) {
    const rstl::strong_ptr< NJobSystem::CJob > job = rstl::make_strong< NJobSystem::CBasicJob, NJobSystem::CBasicJob >(
        NJobSystem::EJobClass(0), PreRenderSceneNodes_Concurrent, this);
    mJobs.AddJob(job);
  }
}

const NJobSystem::EJobResult CScenePreRenderForContextGraph::PreRenderSceneNodes_Concurrent(void* user) {
  CScenePreRenderForContextGraph& graph = *static_cast< CScenePreRenderForContextGraph* >(user);
  const uint job = __atomic_fetch_add(&graph.mNextJob, 1, __ATOMIC_RELAXED);
  const TNodeList& nodes = *graph.mData.mNodes;
  const uint count = nodes.size();
  const uint each = ((count + skConcurrentJobs - 1) / skConcurrentJobs + 31) & ~31u;
  const uint first = each * job < count ? each * job : count;
  const uint last = each * (job + 1) < count ? each * (job + 1) : count;
  if (first < last) {
    CScopedCachedContext scoped(*graph.mContexts, CGraphicsDeviceContextCache::kRO_First);
    if (CGraphicsDeviceContext* context = scoped.Get()) {
      context->Sync(*graph.mData.mContext);
      CScopedSceneRenderBinData data(graph.mAuxBins, graph.mData.mCamera);
      CSceneRenderBins& bins = data.BinData();
      // One from the front, the other from the back.
      if (job == 0) {
        CRenderSceneNode* node = nodes.first();
        for (uint i = 0; i < last - first; ++i) {
          CRenderSceneNode* const next = TNodeList::next(*node);
          node->PreRenderForContextConcurrent(*graph.mData.mScene, *context, *graph.mData.mRenderContext, bins);
          node = next;
        }
      } else {
        CRenderSceneNode* node = nodes.last();
        for (uint i = 0; i < last - first; ++i) {
          node->PreRenderForContextConcurrent(*graph.mData.mScene, *context, *graph.mData.mRenderContext, bins);
          node = TNodeList::previous(*node);
        }
      }
      const NScene::SPreRenderForContextCustom* const custom = graph.mData.mCustom;
      if (custom != nullptr && custom->mPreRenderConcurrent != nullptr) {
        custom->mPreRenderConcurrent(*graph.mData.mScene, *context, *graph.mData.mRenderContext, bins, job != 0,
                                     skConcurrentJobs, custom->mUser);
      }
    }
  }
  return NJobSystem::kJR_Done;
}

CScenePreRenderForContextGraph::~CScenePreRenderForContextGraph() {}

void CScenePreRenderForContextGraph::PreRender(CScene& scene, CGraphicsDeviceContext& context,
                                               CSceneRenderContext& renderContext, TNodeList& nodes,
                                               NScene::SPreRenderForContextCustom* custom, const CTransform4f& camera) {
  const bool concurrent = NRenderDebugDefaults::skEnableMultiThreadedPreRendering &&
                          renderContext.mBins.GetFlags().Has(NSceneRenderContext::kF_Jobs) &&
                          NGraphicsMultithreaded::allowed_by_driver();
  ResetData(CScenePreRenderForContextGraphData(&scene, &context, &renderContext, &nodes, custom, camera));
  if (concurrent) {
    ResetForJobbedRun();
    mJobs.PerformResetOnJobs();
    scene.AddSceneJobAndWait(*mJobs.RootJob());
    RenderSynchronousNodes(scene, context, renderContext, nodes, custom);
    MergeAndClearAuxRenderBins();
  } else {
    for (CRenderSceneNode* node = nodes.first(); node != nullptr; node = TNodeList::next(*node)) {
      node->PreRenderForContextConcurrent(scene, context, renderContext, renderContext.mBins);
    }
    if (custom != nullptr && custom->mPreRenderConcurrent != nullptr) {
      for (uint i = 0; i < skConcurrentJobs; ++i) {
        custom->mPreRenderConcurrent(scene, context, renderContext, renderContext.mBins, i, skConcurrentJobs,
                                     custom->mUser);
      }
    }
    RenderSynchronousNodes(scene, context, renderContext, nodes, custom);
  }
  if (renderContext.mBins.HasModConNodes()) {
    PreRenderModConInternal(scene, renderContext, concurrent);
  }
  mContexts->ExecuteDeferredCommandBuffers(context);
}

void CScenePreRenderForContextGraph::ResetData(const CScenePreRenderForContextGraphData& data) { mData = data; }

void CScenePreRenderForContextGraph::ResetForJobbedRun() {
  __atomic_store_n(&mNextJob, 0, __ATOMIC_RELEASE);
  mAuxBins.ResetForRun();
}

void CScenePreRenderForContextGraph::RenderSynchronousNodes(CScene& scene, CGraphicsDeviceContext& context,
                                                            CSceneRenderContext& renderContext, TNodeList& nodes,
                                                            NScene::SPreRenderForContextCustom* custom) {
  for (CRenderSceneNode* node = nodes.first(); node != nullptr; node = TNodeList::next(*node)) {
    node->PreRenderForContext(scene, context, renderContext);
  }
  if (custom != nullptr && custom->mPreRender != nullptr) {
    custom->mPreRender(scene, context, renderContext, custom->mUser);
  }
}

void CScenePreRenderForContextGraph::MergeAndClearAuxRenderBins() {
  mAuxBins.MergeAndClear(mData.mRenderContext->mBins);
}

void CScenePreRenderForContextGraph::PreRenderModConInternal(CScene& scene, CSceneRenderContext& renderContext,
                                                             bool concurrent) {
  const rstl::memory_array< CModConSceneNode* > nodes = renderContext.mBins.ModConNodes();
  if (nodes.size() != 0) {
    const rstl::strong_ptr< NJobSystem::CJob > job =
        scene.ModConManager().SetupPreRenderForContextJob(CModConManagerPreRenderForContextData(
            &scene, &renderContext, &mAuxBins, mContexts.get(), nodes));
    if (job.get() != nullptr) {
      if (concurrent) {
        scene.AddSceneJobAndWait(*job);
      } else {
        scene.AddSceneJobAndWait_SingleThreaded(*job);
      }
      MergeAndClearAuxRenderBins();
    }
  }
}

void CScenePreRenderForContextGraph::PreRenderJustModCon(CScene& scene, CGraphicsDeviceContext& context,
                                                         CSceneRenderContext& renderContext) {
  if (renderContext.mBins.HasModConNodes()) {
    const bool concurrent = NRenderDebugDefaults::skEnableMultiThreadedPreRendering &&
                            renderContext.mBins.GetFlags().Has(NSceneRenderContext::kF_Jobs) &&
                            NGraphicsMultithreaded::allowed_by_driver();
    ResetData(
        CScenePreRenderForContextGraphData(&scene, &context, &renderContext, nullptr, nullptr, renderContext.mCamera));
    ResetForJobbedRun();
    PreRenderModConInternal(scene, renderContext, concurrent);
    mContexts->ExecuteDeferredCommandBuffers(context);
  }
}
