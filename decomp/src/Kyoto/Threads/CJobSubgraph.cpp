#include "Kyoto/Threads/CJobSubgraph.hpp"

namespace NJobSystem {

CJobSubgraph::CJobSubgraph(uint count) : mGroupCount(0) { mJobs.reserve(count); }

void CJobSubgraph::Reserve(uint count) { mJobs.reserve(count); }

CJobSubgraph::~CJobSubgraph() { Destroy(); }

void CJobSubgraph::Destroy() {
  if (mRoot.get() != nullptr) {
    mRoot->BreakDependencies();
    mRoot.reset();
  }
  mJobs.clear();
}

bool CJobSubgraph::IsInit() const { return mRoot.get() != nullptr; }

void CJobSubgraph::AddRootGroupJob(const rstl::strong_ptr< CJobGroup >& group) {
  mRoot = group;
  if (group.get() != nullptr) {
    AddGroupJob(rstl::strong_ptr< CJobGroup >(), mRoot);
  }
}

static inline void Swap(rstl::strong_ptr< CJob >& a, rstl::strong_ptr< CJob >& b) {
  rstl::strong_ptr< CJob > old(rstl::move(a));
  a.operator=< CJob >(rstl::move(b));
  b.operator=< CJob >(rstl::move(old));
}

void CJobSubgraph::AddGroupJob(const rstl::strong_ptr< CJobGroup >& parent, const rstl::strong_ptr< CJobGroup >& group) {
  if (mRoot.get() == nullptr) {
    mRoot = group;
  }
  if (parent.get() != nullptr) {
    CJobGroup::AddToGroup(parent, rstl::strong_ptr< CJob >(group));
  }
  if (mGroupCount == uint(mJobs.size())) {
    mJobs.push_back(rstl::strong_ptr< CJob >(group));
  } else {
    mJobs.push_back(rstl::strong_ptr< CJob >(group));
    Swap(mJobs[mGroupCount + 1], mJobs[mJobs.size() - 1]);
  }
  ++mGroupCount;
}

void CJobSubgraph::AddWorkJob(const rstl::strong_ptr< CJobGroup >& parent, const rstl::strong_ptr< CJob >& job) {
  if (parent.get() != nullptr) {
    CJobGroup::AddToGroup(parent, job);
  }
  mJobs.push_back(job);
}

void CJobSubgraph::BreakImmediateDependencies() {
  if (mRoot.get() != nullptr) {
    mRoot->BreakImmediateDependencies();
  }
}

void CJobSubgraph::PerformResetOnJobs() {
  for (const rstl::strong_ptr< CJob >& job : mJobs) {
    job->PerformReset();
  }
}

CJobSubgraph_1Stage::CJobSubgraph_1Stage() {}

CJobSubgraph_1Stage::~CJobSubgraph_1Stage() {}

void CJobSubgraph_1Stage::Init(uint count) {
  mGraph.Reserve(count + 1);
  mGraph.AddRootGroupJob(rstl::make_strong< CJobGroupUnordered, CJobGroupUnordered >(count));
}

const rstl::strong_ptr< CJobGroup >& CJobSubgraph_1Stage::RootJob() { return mGraph.GetRoot(); }

void CJobSubgraph_1Stage::AddJob(const rstl::strong_ptr< CJob >& job) {
  if (job.get() != nullptr) {
    mGraph.AddWorkJob(mGraph.GetRoot(), job);
  }
}

void CJobSubgraph_1Stage::AddTempJob(const rstl::strong_ptr< CJob >& job) {
  if (job.get() != nullptr) {
    CJobGroup::AddToGroup(mGraph.GetRoot(), job);
  }
}

void CJobSubgraph_1Stage::RemoveTempJob(const rstl::strong_ptr< CJob >& job) {
  if (job.get() != nullptr) {
    mGraph.GetRoot()->RemoveFromGroup(job);
  }
}

void CJobSubgraph_1Stage::PerformResetOnJobs() { mGraph.PerformResetOnJobs(); }

} // namespace NJobSystem
