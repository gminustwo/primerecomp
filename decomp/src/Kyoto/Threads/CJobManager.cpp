#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Threads/CJob.hpp"

namespace NJobSystem {

CJobManager::CJobManager()
: mQueues(), mCheckJobsEvent(CMultiWaitSynchronizationEvent::kS_Cleared, CMultiWaitSynchronizationEvent::kM_Automatic) {}

CJobManager::~CJobManager() {}

void CJobManager::Enqueue(CJob& job) {
  EnqueueInternal(job);
  SignalCheckJobsEvent();
}

void CJobManager::EnqueueInternal(CJob& job) { mQueues[job.GetClass()].Push(&job); }

void CJobManager::SignalCheckJobsEvent() { mCheckJobsEvent.Signal(); }

void CJobManager::EnqueueNoSignal(CJob& job) { EnqueueInternal(job); }

void CJobManager::EnqueueFrameDelayed(CJob& job) { mFrameDelayed.Push(&job); }

void CJobManager::ResetAndEnqueue(CJob& job) {
  job.PerformReset();
  Enqueue(job);
}

void CJobManager::Process(TJobClasses classes, CMultiWaitEvent& event, volatile bool& running) {
  rstl::reserved_vector< CJobQueue*, kClasses > queues;
  ConstructJobQueueVecForClassMask(queues, classes);
  CStopwatch stopwatch;
  const int maxTries = 10;
  int tries = maxTries;
  while (running) {
    for (CJobQueue* queue : queues) {
      if (CJob* job = queue->Pop()) {
        HandleJob(*job);
        tries = maxTries;
      }
    }
    if (--tries == 0) {
      // the frame may take long: a job that waits for the next one must not wait forever
      if (stopwatch.GetElapsedTime() >= 0.04f) {
        stopwatch.Reset();
        OnFrameEnd();
      }
      event.TimedWaitAny(40);
      tries = maxTries;
    }
  }
}

void CJobManager::ConstructJobQueueVecForClassMask(rstl::reserved_vector< CJobQueue*, kClasses >& queues,
                                                   TJobClasses classes) {
  for (int i = 0; i < kClasses; ++i) {
    if (classes.Has(EJobClass(i))) {
      queues.push_back(&mQueues[i]);
    }
  }
}

void CJobManager::HandleJob(CJob& job) {
  switch (job.PerformJob()) {
  case kJR_Failed:
    job.FailJob();
  case kJR_Done:
    job.PostPerformJob(*this);
    break;
  case kJR_Again:
    Enqueue(job);
    break;
  case kJR_ResetAndAgain:
    EnqueueFrameDelayed(job);
    break;
  }
}

void CJobManager::OnFrameEnd() {
  while (CJob* job = mFrameDelayed.Pop()) {
    EnqueueNoSignal(*job);
  }
  SignalCheckJobsEvent();
}

void CJobManager::ProcessUntilJobComplete(CJob& job, TJobClasses classes) {
  rstl::reserved_vector< CJobQueue*, kClasses > queues;
  ConstructJobQueueVecForClassMask(queues, classes);
  while (!job.IsComplete()) {
    for (CJobQueue* queue : queues) {
      if (CJob* next = queue->Pop()) {
        HandleJob(*next);
      }
    }
  }
}

void CJobManager::ProcessOneJob(TJobClasses classes) {
  rstl::reserved_vector< CJobQueue*, kClasses > queues;
  ConstructJobQueueVecForClassMask(queues, classes);
  for (CJobQueue* queue : queues) {
    if (CJob* job = queue->Pop()) {
      HandleJob(*job);
      return;
    }
  }
}

CMultiWaitSynchronizationEvent& CJobManager::CheckJobsEvent() { return mCheckJobsEvent; }

} // namespace NJobSystem
