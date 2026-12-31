#include "Kyoto/Threads/CJobSubgraph.hpp"

#include "rstl/reserve_by_doubling.hpp"

namespace NJobSystem {

CJobGroup::CJobGroup(EExecution execution, uint count)
: CJob(EJobClass(3), 0, 0), mExecution(execution), mState(kS_Idle), mJobsCompleted(0), mBegin(), mEnd() {
  mJobs.reserve(count);
}

CJobGroup::~CJobGroup() {}

void CJobGroup::PerformReset() {
  CJob::PerformReset();
  __atomic_store_n(&mState, kS_Idle, __ATOMIC_RELEASE);
  __atomic_store_n(&mJobsCompleted, 0u, __ATOMIC_RELEASE);
}

EJobResult CJobGroup::PerformJob() { return kJR_Done; }

void CJobGroup::PostPerformJob(CJobManager& manager) {
  if (mBegin) {
    mBegin();
  }
  if (!mJobs.empty()) {
    __atomic_store_n(&mState, kS_Running, __ATOMIC_RELEASE);
    switch (mExecution) {
    case kE_Sequential:
      manager.Enqueue(*mJobs[0]);
      break;
    case kE_Unordered:
      for (const rstl::strong_ptr< CJob >& job : mJobs) {
        manager.Enqueue(*job);
      }
      manager.CheckJobsEvent().Signal();
      break;
    default:
      NotifyParents(manager);
      break;
    }
    return;
  }
  CJob::PostPerformJob(manager);
  if (mEnd) {
    mEnd();
  }
  __atomic_store_n(&mState, mChildren.empty() ? kS_Complete : kS_WaitingForChildren, __ATOMIC_RELEASE);
}

bool CJobGroup::IsComplete() const { return __atomic_load_n(&mState, __ATOMIC_ACQUIRE) == kS_Complete; }

void CJobGroup::AddToGroup(const rstl::strong_ptr< CJobGroup >& group, const rstl::strong_ptr< CJob >& job) {
  if (job.get() != nullptr) {
    job->AddParent(group);
    rstl::reserve_by_doubling(group->mJobs, ulong(group->mJobs.size()) + 1, 1);
    group->mJobs.push_back(job);
  }
}

void CJobGroup::RemoveFromGroup(const rstl::strong_ptr< CJob >& job) {
  if (job.get() != nullptr) {
    ClearMeAsParent(*job);
    for (auto it = mJobs.begin(); it != mJobs.end();) {
      if (it->get() == job.get()) {
        it = mJobs.erase(it);
      } else {
        ++it;
      }
    }
  }
}

void CJobGroup::ClearGroupJobs() {
  for (const rstl::strong_ptr< CJob >& job : mJobs) {
    ClearMeAsParent(*job);
  }
  mJobs.clear();
}

void CJobGroup::SetJobBeginFunctor(TFunctorR< void > functor) { mBegin = functor; }

void CJobGroup::SetJobEndFunctor(TFunctorR< void > functor) { mEnd = functor; }

void CJobGroup::BreakSubGraphDependencies() {
  const rstl::vector< rstl::strong_ptr< CJob > > jobs(rstl::move(mJobs));
  for (const rstl::strong_ptr< CJob >& job : jobs) {
    job->BreakDependencies();
  }
}

void CJobGroup::OnChildCompleted(CJobManager& manager) {
  switch (__atomic_load_n(&mState, __ATOMIC_ACQUIRE)) {
  case kS_Running: {
    const uint completed = __atomic_add_fetch(&mJobsCompleted, 1, __ATOMIC_RELEASE);
    if (completed == uint(mJobs.size())) {
      if (mEnd) {
        mEnd();
      }
      if (!mChildren.empty()) {
        __atomic_store_n(&mState, kS_WaitingForChildren, __ATOMIC_RELEASE);
        DecChildrenWaitDep(manager);
      } else {
        __atomic_store_n(&mState, kS_Complete, __ATOMIC_RELEASE);
        NotifyParents(manager);
      }
    } else if (mExecution == kE_Sequential) {
      manager.Enqueue(*mJobs[completed]);
    }
    break;
  }
  case kS_WaitingForChildren:
    if (IncChildCompleteCount() == mChildren.size()) {
      __atomic_store_n(&mState, kS_Complete, __ATOMIC_RELEASE);
      NotifyParents(manager);
    }
    break;
  default:
    break;
  }
}

} // namespace NJobSystem
