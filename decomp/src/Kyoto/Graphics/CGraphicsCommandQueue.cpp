#include "Kyoto/Graphics/CGraphicsCommandQueue.hpp"

#include "Kyoto/Threads/CThread.hpp"

CGraphicsCommandQueue::CGraphicsCommandQueue() : mEnd(0), mFirst(0) {}

inline void CGraphicsCommandQueue::Drop() {
  const uint first = __atomic_load_n(&mFirst, __ATOMIC_ACQUIRE);
  CGraphicsCommand* const command = mCommands[first];
  if (command != nullptr) {
    mCommands[first] = nullptr;
    delete command;
  }
  __atomic_store_n(&mFirst, (__atomic_load_n(&mFirst, __ATOMIC_ACQUIRE) + 1) & kMask, __ATOMIC_RELEASE);
}

CGraphicsCommandQueue::~CGraphicsCommandQueue() {
  while (!IsEmpty()) {
    Drop();
  }
}

rstl::single_ptr< CGraphicsCommand > CGraphicsCommandQueue::PopCommand() {
  if (IsEmpty()) {
    return rstl::single_ptr< CGraphicsCommand >();
  }
  const uint first = __atomic_load_n(&mFirst, __ATOMIC_ACQUIRE);
  rstl::single_ptr< CGraphicsCommand > command(mCommands[first]);
  mCommands[first] = nullptr;
  Drop();
  return command;
}

void CGraphicsCommandQueue::PushCommand(rstl::single_ptr< CGraphicsCommand >&& command) {
  while (IsFull()) {
    CThread::YieldCurrentThread();
  }
  mCommands[__atomic_load_n(&mEnd, __ATOMIC_ACQUIRE)] = command.release();
  __atomic_store_n(&mEnd, (__atomic_load_n(&mEnd, __ATOMIC_ACQUIRE) + 1) & kMask, __ATOMIC_RELEASE);
}
