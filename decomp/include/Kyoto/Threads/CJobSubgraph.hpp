#pragma once

#include "Kyoto/Threads/CJob.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NJobSystem {
// Jobs that belong together. The names of the fields are guesses.
class CJobGroup : public CJob {
public:
  enum EExecution : int { kE_Unordered, kE_Sequential }; // the names of the values are guesses

  CJobGroup(EExecution execution, uint count);
  ~CJobGroup() override;
  void PerformReset() override;
  EJobResult PerformJob() override;
  void PostPerformJob(CJobManager& manager) override;
  bool IsComplete() const override;
  void OnChildCompleted(CJobManager& manager) override;
  void BreakSubGraphDependencies() override;

  static void AddToGroup(const rstl::strong_ptr< CJobGroup >& group, const rstl::strong_ptr< CJob >& job);
  void RemoveFromGroup(const rstl::strong_ptr< CJob >& job);
  void ClearGroupJobs();
  void SetJobBeginFunctor(TFunctorR< void > functor);
  void SetJobEndFunctor(TFunctorR< void > functor);

private:
  enum EState { kS_Idle, kS_Running, kS_WaitingForChildren, kS_Complete };

  EExecution mExecution;
  EState mState;
  rstl::vector< rstl::strong_ptr< CJob > > mJobs;
  uint mJobsCompleted;
  TFunctorR< void > mBegin;
  TFunctorR< void > mEnd;
};
CHECK_SIZEOF(CJobGroup, 0xa0);

class CJobGroupUnordered final : public CJobGroup {
public:
  inline explicit CJobGroupUnordered(uint count) : CJobGroup(kE_Unordered, count) {}
};
CHECK_SIZEOF(CJobGroupUnordered, 0xa0);

class CJobGroupSequential final : public CJobGroup {
public:
  inline explicit CJobGroupSequential(uint count) : CJobGroup(kE_Sequential, count) {}
};
CHECK_SIZEOF(CJobGroupSequential, 0xa0);

// Calls a function. The names of the fields are guesses.
class CBasicJob final : public CJob {
public:
  CBasicJob(EJobClass jobClass, const EJobResult (*function)(void*), void* user);
  ~CBasicJob() override;
  EJobResult PerformJob() override;

private:
  const EJobResult (*mFunction)(void*);
  void* mUser;
};
CHECK_SIZEOF(CBasicJob, 0x50);

// The groups and what is in them, made once and used again for every picture.
class CJobSubgraph {
public:
  typedef rstl::vector< rstl::strong_ptr< CJob > > TJobs; // the name is a guess

  inline CJobSubgraph() : mGroupCount(0) {}
  explicit CJobSubgraph(uint count);
  virtual ~CJobSubgraph();
  void Reserve(uint count);
  void Destroy();
  bool IsInit() const;
  void AddRootGroupJob(const rstl::strong_ptr< CJobGroup >& group);
  void AddGroupJob(const rstl::strong_ptr< CJobGroup >& parent, const rstl::strong_ptr< CJobGroup >& group);
  void AddWorkJob(const rstl::strong_ptr< CJobGroup >& parent, const rstl::strong_ptr< CJob >& job);
  void BreakImmediateDependencies();
  void PerformResetOnJobs();

  // The names are guesses.
  inline const rstl::strong_ptr< CJobGroup >& GetRoot() const { return mRoot; }
  inline const TJobs& GetJobs() const { return mJobs; }
  inline uint GetGroupCount() const { return mGroupCount; }

private:
  rstl::strong_ptr< CJobGroup > mRoot;
  TJobs mJobs; // the groups first
  uint mGroupCount;
};
CHECK_SIZEOF(CJobSubgraph, 0x30);

// Jobs that all can run at the same time. Only what others use.
class CJobSubgraph_1Stage {
public:
  CJobSubgraph_1Stage();
  virtual ~CJobSubgraph_1Stage();

  void Init(uint count);
  const rstl::strong_ptr< CJobGroup >& RootJob();
  void AddJob(const rstl::strong_ptr< CJob >& job);
  void AddTempJob(const rstl::strong_ptr< CJob >& job);
  void RemoveTempJob(const rstl::strong_ptr< CJob >& job);
  void PerformResetOnJobs();

private:
  CJobSubgraph mGraph; // the name is a guess
};
CHECK_SIZEOF(CJobSubgraph_1Stage, 0x38);
} // namespace NJobSystem
