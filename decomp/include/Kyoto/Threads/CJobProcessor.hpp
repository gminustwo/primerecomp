#pragma once

#include "Kyoto/Threads/CJob.hpp"
#include "Kyoto/Threads/CSynchronizationEvent.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

namespace NJobSystem {

// A thread that works on a manager's jobs.
class CJobProcessor {
public:
  CJobProcessor(const rstl::ncrc_ptr< CJobManager >& manager, const rstl::string& name, CThread::ERunHint hint,
                CThread::EPriority priority);
  ~CJobProcessor();

  bool SetThreadPriority(CThread::EPriority priority);

private:
  static int StaticThreadMain(void* self);
  void ThreadMain();

  rstl::ncrc_ptr< CJobManager > mManager;
  CMultiWaitSynchronizationEvent mStopEvent;
  CMultiWaitEvent mEvent; // the manager's or that one
  uchar xd0_[0x20];
  CThread mThread;
  volatile bool mRunning;
};
CHECK_SIZEOF(CJobProcessor, 0x150);

} // namespace NJobSystem
