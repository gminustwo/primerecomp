#include "Kyoto/Graphics/CModConManager.hpp"

#include "Kyoto/Graphics/CConcurrentSceneRenderBins.hpp"
#include "Kyoto/Graphics/CModConSceneNode.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/reserve_by_doubling.hpp"

CModConManagerPreRenderForContextData::CModConManagerPreRenderForContextData()
: mScene(nullptr), mRenderContext(nullptr), mBins(nullptr), mContexts(nullptr) {}

CModConManagerPreRenderForContextData::CModConManagerPreRenderForContextData(
    const CScene* scene, const CSceneRenderContext* renderContext, CConcurrentSceneRenderBins* bins,
    CGraphicsDeviceContextCache* contexts, rstl::memory_array< CModConSceneNode* > nodes)
: mScene(scene), mRenderContext(renderContext), mBins(bins), mContexts(contexts), mNodes(nodes) {}

CModConManager::CModConManager() : mJobs(0) {}

CModConManager::~CModConManager() {}

CModConManager::CModConSharedPreRenderForContext::CModConSharedPreRenderForContext(CModConManager& manager,
                                                                                   NModCon::EDuty duty, ushort index,
                                                                                   ushort count)
: CJob(NJobSystem::EJobClass(0), 0, 0), mManager(manager), mDuty(duty), mIndex(index), mCount(count) {}

CModConManager::CModConSharedPreRenderForContext::~CModConSharedPreRenderForContext() {}

NJobSystem::EJobResult CModConManager::CModConSharedPreRenderForContext::PerformJob() {
  return NJobSystem::EJobResult(mManager.PerformDuty(mDuty, mIndex, mCount, mPackets));
}

bool CModConManager::PerformDuty(NModCon::EDuty duty, ushort index, ushort count, TWorkPackets& packets) {
  const rstl::memory_array< CModConSceneNode* > nodes = mData.mNodes;
  for (int i = 0; i < packets.size(); ++i) {
    const SWorkPacket& packet = packets[i];
    if (!nodes[packet.mNode]->PerformDutyOnRange(duty, index, packet.mFirst, packet.mCount)) {
      return false;
    }
  }
  return true;
}

void CModConManager::CModConSharedPreRenderForContext::AddWorkPacket(const SWorkPacket& packet) {
  rstl::reserve_by_doubling(mPackets, mPackets.size() + 1, 1);
  mPackets.push_back(packet);
}

void CModConManager::PerformPreRenderForContext_SingleThreaded(const CModConManagerPreRenderForContextData& data) {
  const rstl::strong_ptr< NJobSystem::CJob > job = SetupPreRenderForContextJob(data);
  if (job.get() != nullptr) {
    data.mScene->AddSceneJobAndWait_SingleThreaded(*job);
  }
}

rstl::strong_ptr< NJobSystem::CJob >
CModConManager::SetupPreRenderForContextJob(const CModConManagerPreRenderForContextData& data) {
  SetupPreRenderForContextJobGraph();
  ResetForRun(data);
  return mJobs.GetRoot();
}

void CModConManager::SetupPreRenderForContextJobGraph() {
  if (mJobs.IsInit()) {
    return;
  }
  uint count = 0;
  for (int i = 0; i < NModCon::kD_Count; ++i) {
    count += NModCon::get_job_count_for_duty(NModCon::EDuty(i));
  }
  mJobs.Reserve(count + NModCon::kD_Count + 1);
  const rstl::strong_ptr< NJobSystem::CJobGroup > root =
      rstl::make_strong< NJobSystem::CJobGroupSequential, NJobSystem::CJobGroupSequential >(NModCon::kD_Count);
  root->SetJobBeginFunctor(TFunctorR< void >(this, &CModConManager::BeginPreRenderForContextJob));
  root->SetJobEndFunctor(TFunctorR< void >(this, &CModConManager::EndPreRenderForContextJob));
  mJobs.AddRootGroupJob(root);
  for (int i = 0; i < NModCon::kD_Count; ++i) {
    const NModCon::EDuty duty = NModCon::EDuty(i);
    TSharedJobs& jobs = mSharedJobs[i];
    const ushort shares = NModCon::get_job_count_for_duty(duty);
    const rstl::strong_ptr< NJobSystem::CJobGroup > group =
        rstl::make_strong< NJobSystem::CJobGroupUnordered, NJobSystem::CJobGroupUnordered >(shares);
    jobs.reserve(shares);
    for (ushort share = 0; share < shares; ++share) {
      const rstl::strong_ptr< CModConSharedPreRenderForContext > job =
          rstl::make_strong< CModConSharedPreRenderForContext, CModConSharedPreRenderForContext >(*this, duty, share,
                                                                                                  shares);
      mJobs.AddWorkJob(group, job);
      jobs.push_back(job);
    }
    mJobs.AddGroupJob(root, group);
  }
}

void CModConManager::ResetForRun(const CModConManagerPreRenderForContextData& data) {
  mData = data;
  mJobs.PerformResetOnJobs();
  for (TSharedJobs& jobs : mSharedJobs) {
    for (const rstl::strong_ptr< CModConSharedPreRenderForContext >& job : jobs) {
      job->ClearWorkPackets();
    }
  }
}

void CModConManager::BeginPreRenderForContextJob() {
  for (CModConSceneNode* node : mData.mNodes) {
    node->BeforePreRenderForContextJobs(*mData.mScene, *mData.mRenderContext);
  }
  ClassifyPreRenderForContextWork();
}

void CModConManager::EndPreRenderForContextJob() {
  CScopedSceneRenderBinData scoped(*mData.mBins, mData.mRenderContext->mCamera);
  CSceneRenderBins& bins = scoped.BinData();
  for (CModConSceneNode* node : mData.mNodes) {
    node->AfterPreRenderForContextJobs(*mData.mRenderContext, bins);
  }
}

void CModConManager::ClassifyPreRenderForContextWork() {
  for (int i = 0; i < NModCon::kD_Count; ++i) {
    const NModCon::EDuty duty = NModCon::EDuty(i);
    const rstl::memory_array< CModConSceneNode* > nodes = mData.mNodes;
    uint total = 0;
    for (const CModConSceneNode* node : nodes) {
      total += PickCountForDuty(duty, *node);
    }
    const TSharedJobs& jobs = mSharedJobs[i];
    const uint each = (total + jobs.size() - 1) / uint(jobs.size());
    const uint align = PickAlignForDuty(duty);
    rstl::strong_ptr< CModConSharedPreRenderForContext > job = jobs[0];
    int share = 0;
    uint used = 0; // of the job's share
    for (ulong n = 0; n < nodes.size(); ++n) {
      uint left = PickCountForDuty(duty, *nodes[n]);
      uint first = 0;
      while (left != 0) {
        if (left + used < each) {
          job->AddWorkPacket(SWorkPacket{int(n), first, left});
          used += left;
          break;
        }
        uint count = each - used;
        if (align > 1) {
          count = (count + align - 1) & -align;
          count = left < count ? left : count;
        }
        job->AddWorkPacket(SWorkPacket{int(n), first, count});
        ++share;
        if (share < jobs.size()) {
          job = jobs[share];
        }
        used = 0;
        first += count;
        left -= count;
      }
    }
  }
}

uint CModConManager::PickCountForDuty(NModCon::EDuty duty, const CModConSceneNode& node) const {
  switch (duty) {
  case NModCon::kD_CheckVisibility:
  case NModCon::kD_UpdateVisibleRefs:
    return node.GetRenderData().GetModelRefCount();
  case NModCon::kD_PickLodLevels:
  case NModCon::kD_BinData:
    return node.GetRenderData().GetMeshCount();
  case NModCon::kD_SetupInstancing:
  case NModCon::kD_RememberVisible:
    return 1;
  default:
    return 0;
  }
}

uint CModConManager::PickAlignForDuty(NModCon::EDuty duty) const {
  switch (duty) {
  case NModCon::kD_CheckVisibility:
  case NModCon::kD_UpdateVisibleRefs:
    return 8; // bits of the same byte are for the same job
  case NModCon::kD_PickLodLevels:
  case NModCon::kD_SetupInstancing:
  case NModCon::kD_BinData:
  case NModCon::kD_RememberVisible:
    return 1;
  default:
    return 0;
  }
}
