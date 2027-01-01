#include "Kyoto/Threads/CJobProcessor.hpp"

#include "Kyoto/Threads/CThreadLocalStorageValues.hpp"

namespace NJobSystem {

CJobProcessor::CJobProcessor(const rstl::ncrc_ptr< CJobManager >& manager, const rstl::string& name,
                             CThread::ERunHint hint, CThread::EPriority priority)
: mManager(manager)
, mStopEvent(CMultiWaitSynchronizationEvent::kS_Cleared, CMultiWaitSynchronizationEvent::kM_Automatic)
, mRunning(true) {
  mEvent.AddEvent(mManager->CheckJobsEvent());
  mEvent.AddEvent(mStopEvent);
  mThread.Run(name, StaticThreadMain, this, hint);
  mThread.SetPriority(priority);
}

int CJobProcessor::StaticThreadMain(void* self) {
  static_cast< CJobProcessor* >(self)->ThreadMain();
  return 0;
}

CJobProcessor::~CJobProcessor() {
  mRunning = false;
  __atomic_thread_fence(__ATOMIC_SEQ_CST);
  mStopEvent.Signal();
  mThread.Join();
}

bool CJobProcessor::SetThreadPriority(CThread::EPriority priority) { return mThread.SetPriority(priority); }

void CJobProcessor::ThreadMain() {
  CThreadLocalStorageValues::InitializeThreadValues();
  mManager->Process(TJobClasses(0xf), mEvent, mRunning);
  CThreadLocalStorageValues::ShutdownThreadValues();
}

} // namespace NJobSystem
