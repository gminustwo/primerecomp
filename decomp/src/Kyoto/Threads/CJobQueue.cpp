#include "Kyoto/Threads/CJob.hpp"

#include "boost/lockfree/queue.hpp"
#include "rstl/new.hpp"

namespace NJobSystem {

CJobQueue::CJobQueue() : mQueue(NEW TQueue()) { CHECK_SIZEOF(TQueue, 0x10104); }

CJobQueue::~CJobQueue() {
  TQueue* queue = mQueue;
  if (queue != nullptr) {
    mQueue = nullptr;
    delete queue;
  }
}

void CJobQueue::Push(CJob* job) { mQueue->push(job); }

CJob* CJobQueue::Pop() {
  CJob* job;
  return mQueue->pop(job) ? job : nullptr;
}

} // namespace NJobSystem
