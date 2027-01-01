#pragma once

#include "Kyoto/Threads/CSynchronizationEvent.hpp"
#include "rstl/array.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace boost {
namespace lockfree {
template < size_t N >
struct capacity;
template < typename T, typename... Options >
class queue;
} // namespace lockfree
} // namespace boost

namespace NJobSystem {

class CJob;
enum EJobClass : int;
enum EJobResult { kJR_Failed, kJR_Done, kJR_Again, kJR_ResetAndAgain }; // names are guesses; the last one waits for the next frame

typedef rstl::enum_bit_field< EJobClass, uchar, EJobClass(4) > TJobClasses; // the name is a guess

// Several threads may add and take jobs at the same time.
class CJobQueue {
public:
  CJobQueue();
  ~CJobQueue();

  void Push(CJob* job);
  CJob* Pop(); // null when it is empty

private:
  typedef boost::lockfree::queue< CJob*, boost::lockfree::capacity< 1024 > > TQueue;

  TQueue* mQueue;
};
CHECK_SIZEOF(CJobQueue, 0x8);

// The jobs that wait for a thread: one queue for each class, and one for those that go on in the next frame.
class CJobManager {
public:
  CJobManager();
  ~CJobManager();

  void Enqueue(CJob& job);
  void EnqueueNoSignal(CJob& job);
  void EnqueueFrameDelayed(CJob& job);
  void ResetAndEnqueue(CJob& job);
  // Works on jobs of those classes until running is false.
  void Process(TJobClasses classes, CMultiWaitEvent& event, volatile bool& running);
  // Works on jobs of those classes itself until that one is done.
  void ProcessUntilJobComplete(CJob& job, TJobClasses classes);
  void ProcessOneJob(TJobClasses classes);
  void OnFrameEnd();
  void SignalCheckJobsEvent();
  CMultiWaitSynchronizationEvent& CheckJobsEvent();

private:
  enum { kClasses = 4 };

  void EnqueueInternal(CJob& job);
  void ConstructJobQueueVecForClassMask(rstl::reserved_vector< CJobQueue*, kClasses >& queues, TJobClasses classes);
  void HandleJob(CJob& job);

  rstl::array< CJobQueue, kClasses > mQueues;
  CJobQueue mFrameDelayed;
  CMultiWaitSynchronizationEvent mCheckJobsEvent;
};
CHECK_SIZEOF(CJobManager, 0x50);

// Each has a thread of its own. They are there while someone has a reference.
void add_ref();
void dec_ref();
CJobManager& default_priority_manager();
CJobManager& kernel_priority_manager();

// A piece of work for one of the threads that wait for such. The names of the fields are guesses.
class CJob {
public:
  CJob(EJobClass jobClass, uint children, uint parents);
  virtual ~CJob();
  virtual void PerformReset();
  virtual EJobResult PerformJob() = 0;
  virtual void PostPerformJob(CJobManager& manager);
  virtual bool IsComplete() const;
  virtual void OnChildCompleted(CJobManager& manager);
  virtual void BreakSubGraphDependencies();

  // The child waits until the parent is done.
  static void AddChild(const rstl::strong_ptr< CJob >& parent, const rstl::strong_ptr< CJob >& child);
  void AddParent(const rstl::strong_ptr< CJob >& parent);
  void ClearChild(CJob& child);
  void ClearChildren();
  int GetChildCount() const;
  bool IsFailed() const;
  void FailJob();
  void BreakDependencies();
  void BreakImmediateDependencies();

  inline EJobClass GetClass() const { return mClass; }

protected:
  void ClearMeAsParent(CJob& child);
  void ClearMeAsChild(CJob& parent);
  int IncWaitDep();
  int DecWaitDep();
  int IncChildCompleteCount();
  void DecChildrenWaitDep(CJobManager& manager);
  void NotifyParents(CJobManager& manager);

  EJobClass mClass;
  int mWaitingFor;
  int mChildrenCompleted;
  rstl::vector< rstl::weak_ptr< CJob > > mParents;
  rstl::vector< rstl::strong_ptr< CJob > > mChildren;
  bool mComplete;
  bool mFailed;
};
CHECK_SIZEOF(CJob, 0x40);

} // namespace NJobSystem
