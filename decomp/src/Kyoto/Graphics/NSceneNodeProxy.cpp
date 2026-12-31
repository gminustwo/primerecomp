#include "Kyoto/Graphics/CSceneNodeProxyGraveyard.hpp"

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Threads/CThread.hpp"

namespace NSceneNodeProxy {

static CSceneNodeProxyGraveyard* sGraveyard; // the name is a guess

namespace {

// Empties the graveyard a little while the game goes on. The names are guesses.
class CProcessGraveyardJob final : public NJobSystem::CJob {
public:
  inline CProcessGraveyardJob() : CJob(NJobSystem::EJobClass(2), 0, 0), mQueued(false) {}
  NJobSystem::EJobResult PerformJob() override;
  void PostPerformJob(NJobSystem::CJobManager& manager) override;

  inline bool IsQueued() const { return __atomic_load_n(&mQueued, __ATOMIC_ACQUIRE); }
  inline void SetQueued(bool queued) { __atomic_store_n(&mQueued, queued, __ATOMIC_RELEASE); }

private:
  bool mQueued;
};
CHECK_SIZEOF(CProcessGraveyardJob, 0x40);

} // namespace

CSceneNodeProxyGraveyardNew::CSceneNodeProxyGraveyardNew() {
  for (auto& proxies : mProxies) {
    proxies.reserve(128);
  }
}

CSceneNodeProxyGraveyardNew::~CSceneNodeProxyGraveyardNew() {}

int CSceneNodeProxyGraveyardNew::GetCount() const {
  int count = 0;
  for (const volatile int& bin : mBins.mCounts) {
    count += bin;
  }
  return count;
}

void CSceneNodeProxyGraveyardNew::AddProxy(CSceneNodeProxy* proxy) {
  const int bin = mBins.LockSmallestNoFail(32);
  auto& proxies = mProxies[bin];
  if (uint(proxies.capacity()) < uint(proxies.size() + 1)) {
    const uint more = uint(proxies.size()) / 4;
    proxies.reserve(ulong(long(int(proxies.capacity() + (more > 16 ? more : 16)))));
  }
  proxies.push_back(proxy);
  mBins.mCounts[bin] = mBins.mCounts[bin] + 1;
  mBins.Unlock(bin);
}

void CSceneNodeProxyGraveyardNew::ProcessGraveyard(const rstl::optional_object< float >& timeLimit) {
  const long start = CStopwatch::Now();
  while (GetCount() != 0) {
    const int bin = mBins.TryLockByLargestSpinIfAvail(8);
    if (bin < 0) {
      return;
    }
    auto& proxies = mProxies[bin];
    int done = 0;
    while (done < proxies.size()) {
      delete proxies[done];
      proxies[done] = nullptr;
      ++done;
      if (timeLimit.valid() && *timeLimit <= CStopwatch::ToSeconds(CStopwatch::Now() - start)) {
        break;
      }
    }
    if (done == proxies.size()) {
      proxies.clear();
    } else {
      proxies.erase(proxies.begin(), proxies.begin() + done);
    }
    mBins.mCounts[bin] = proxies.size();
    mBins.Unlock(bin);
    if (timeLimit.valid() && *timeLimit <= CStopwatch::ToSeconds(CStopwatch::Now() - start)) {
      return;
    }
  }
}

CSceneNodeProxyGraveyard::CSceneNodeProxyGraveyard() : mRefCount(0) {
  mProxies.reset(NEW CSceneNodeProxyGraveyardNew());
  mJob = rstl::make_strong< CProcessGraveyardJob, CProcessGraveyardJob >();
}

CSceneNodeProxyGraveyard::~CSceneNodeProxyGraveyard() {
  ProcessGraveyard(rstl::optional_object< float >());
  while (static_cast< const CProcessGraveyardJob& >(*mJob).IsQueued()) {
    CThread::YieldCurrentThread();
  }
  mProxies.reset();
}

void CSceneNodeProxyGraveyard::ProcessGraveyard(const rstl::optional_object< float >& timeLimit) {
  if (sGraveyard != nullptr) {
    sGraveyard->mProxies->ProcessGraveyard(timeLimit);
  }
}

void CSceneNodeProxyGraveyard::AddRef() {
  if (sGraveyard == nullptr) {
    sGraveyard = ::new (CMemoryPooled::AllocPooled(sizeof(CSceneNodeProxyGraveyard), true, IAllocator::ECategory(6),
                                                   nullptr)) CSceneNodeProxyGraveyard();
  }
  ++sGraveyard->mRefCount;
}

void CSceneNodeProxyGraveyard::DecRef() {
  if (sGraveyard != nullptr && --sGraveyard->mRefCount == 0) {
    sGraveyard->~CSceneNodeProxyGraveyard();
    CMemoryPooled::FreePooled(sGraveyard);
    sGraveyard = nullptr;
  }
}

CSceneNodeProxyGraveyard* CSceneNodeProxyGraveyard::Instance() { return sGraveyard; }

void CSceneNodeProxyGraveyard::AddProxyNodeToGraveyard(CSceneNodeProxy* proxy) {
  if (sGraveyard != nullptr) {
    sGraveyard->mProxies->AddProxy(proxy);
  } else {
    delete proxy;
  }
}

void CSceneNodeProxyGraveyard::QueueGraveyardProcessingJob() {
  CProcessGraveyardJob& job = static_cast< CProcessGraveyardJob& >(*sGraveyard->mJob);
  if (!job.IsQueued()) {
    job.SetQueued(true);
    NJobSystem::default_priority_manager().ResetAndEnqueue(job);
  }
}

void move_scene_node_proxy_to_graveyard(CSceneNodeProxy* proxy) {
  proxy->OnDelete();
  CSceneNodeProxyGraveyard::AddProxyNodeToGraveyard(proxy);
}

NJobSystem::EJobResult CProcessGraveyardJob::PerformJob() {
  CSceneNodeProxyGraveyard::ProcessGraveyard(rstl::optional_object< float >(0.001f));
  return NJobSystem::kJR_Done;
}

void CProcessGraveyardJob::PostPerformJob(NJobSystem::CJobManager& manager) {
  CJob::PostPerformJob(manager);
  SetQueued(false);
}

} // namespace NSceneNodeProxy
