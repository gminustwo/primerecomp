#include "Kyoto/Threads/CJob.hpp"

#include "rstl/reserve_by_doubling.hpp"

namespace NJobSystem {

CJob::CJob(EJobClass jobClass, uint children, uint parents)
: mClass(jobClass), mWaitingFor(0), mChildrenCompleted(0), mComplete(false), mFailed(false) {
  mChildren.reserve(children);
  mParents.reserve(parents);
}

CJob::~CJob() {}

void CJob::AddChild(const rstl::strong_ptr< CJob >& parent, const rstl::strong_ptr< CJob >& child) {
  if (parent.get() != nullptr && child.get() != nullptr) {
    rstl::reserve_by_doubling(parent->mChildren, ulong(parent->mChildren.size()) + 1, 1);
    parent->mChildren.push_back(child);
    child->AddParent(parent);
    child->IncWaitDep();
  }
}

int CJob::IncWaitDep() { return __atomic_add_fetch(&mWaitingFor, 1, __ATOMIC_RELAXED); }

void CJob::ClearChildren() {
  for (const rstl::strong_ptr< CJob >& child : mChildren) {
    ClearMeAsParent(*child);
  }
  mChildren.clear();
}

void CJob::ClearMeAsParent(CJob& child) {
  for (auto it = child.mParents.begin(); it != child.mParents.end();) {
    const rstl::strong_ptr< CJob > parent = it->lock();
    if (parent.get() == this) {
      it = child.mParents.erase(it);
    } else {
      ++it;
    }
  }
}

void CJob::PerformReset() {
  __atomic_store_n(&mWaitingFor, mParents.size(), __ATOMIC_RELEASE);
  __atomic_store_n(&mChildrenCompleted, 0, __ATOMIC_RELEASE);
  __atomic_store_n(&mComplete, false, __ATOMIC_RELEASE);
  __atomic_store_n(&mFailed, false, __ATOMIC_RELEASE);
}

void CJob::PostPerformJob(CJobManager& manager) {
  if (!mChildren.empty()) {
    DecChildrenWaitDep(manager);
    __atomic_store_n(&mComplete, true, __ATOMIC_RELEASE);
  } else {
    __atomic_store_n(&mComplete, true, __ATOMIC_RELEASE);
    NotifyParents(manager);
  }
}

void CJob::DecChildrenWaitDep(CJobManager& manager) {
  for (const rstl::strong_ptr< CJob >& child : mChildren) {
    if (child->DecWaitDep() == 0) {
      manager.Enqueue(*child);
    }
  }
}

void CJob::NotifyParents(CJobManager& manager) {
  for (const rstl::weak_ptr< CJob >& item : mParents) {
    const rstl::strong_ptr< CJob > parent = item.lock();
    if (parent.get() != nullptr) {
      parent->OnChildCompleted(manager);
    }
  }
}

bool CJob::IsComplete() const { return __atomic_load_n(&mComplete, __ATOMIC_ACQUIRE); }

bool CJob::IsFailed() const { return IsComplete() && __atomic_load_n(&mFailed, __ATOMIC_ACQUIRE); }

void CJob::FailJob() { __atomic_store_n(&mFailed, true, __ATOMIC_RELEASE); }

void CJob::BreakDependencies() {
  BreakImmediateDependencies();
  BreakSubGraphDependencies();
}

void CJob::BreakImmediateDependencies() {
  const rstl::vector< rstl::weak_ptr< CJob > > parents(rstl::move(mParents));
  for (const rstl::weak_ptr< CJob >& item : parents) {
    const rstl::strong_ptr< CJob > parent = item.lock();
    if (parent.get() != nullptr) {
      ClearMeAsChild(*parent);
    }
  }
  const rstl::vector< rstl::strong_ptr< CJob > > children(rstl::move(mChildren));
  for (const rstl::strong_ptr< CJob >& child : children) {
    ClearMeAsParent(*child);
  }
}

void CJob::OnChildCompleted(CJobManager& manager) {
  if (IncChildCompleteCount() == mChildren.size()) {
    NotifyParents(manager);
  }
}

int CJob::IncChildCompleteCount() { return __atomic_add_fetch(&mChildrenCompleted, 1, __ATOMIC_RELAXED); }

int CJob::GetChildCount() const { return mChildren.size(); }

void CJob::BreakSubGraphDependencies() {}

int CJob::DecWaitDep() { return __atomic_sub_fetch(&mWaitingFor, 1, __ATOMIC_RELAXED); }

void CJob::ClearMeAsChild(CJob& parent) {
  for (auto it = parent.mChildren.begin(); it != parent.mChildren.end();) {
    if (it->get() == this) {
      it = parent.mChildren.erase(it);
    } else {
      ++it;
    }
  }
}

void CJob::AddParent(const rstl::strong_ptr< CJob >& parent) {
  if (parent.get() != nullptr) {
    rstl::reserve_by_doubling(mParents, ulong(mParents.size()) + 1, 1);
    mParents.push_back(rstl::weak_ptr< CJob >(parent));
  }
}

void CJob::ClearChild(CJob& child) {
  for (auto it = mChildren.begin(); it != mChildren.end();) {
    if (it->get() == &child) {
      it = mChildren.erase(it);
    } else {
      ++it;
    }
  }
}

} // namespace NJobSystem
