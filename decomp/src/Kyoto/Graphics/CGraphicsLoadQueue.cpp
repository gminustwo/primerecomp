#include "Kyoto/Graphics/CGraphicsLoadQueue.hpp"

CGraphicsLoadQueue::CGraphicsLoadQueue() : mEnd(0), mFirst(0) {}

inline void CGraphicsLoadQueue::Drop() {
  const uint first = __atomic_load_n(&mFirst, __ATOMIC_ACQUIRE);
  IGraphicsLoadQueueCommand* const command = mCommands[first];
  if (command != nullptr) {
    mCommands[first] = nullptr;
    delete command;
  }
  __atomic_store_n(&mFirst, (__atomic_load_n(&mFirst, __ATOMIC_ACQUIRE) + 1) & kMask, __ATOMIC_RELEASE);
}

CGraphicsLoadQueue::~CGraphicsLoadQueue() {
  while (!IsEmpty()) {
    Drop();
  }
}

rstl::single_ptr< IGraphicsLoadQueueCommand > CGraphicsLoadQueue::PopCommand() {
  if (IsEmpty()) {
    return rstl::single_ptr< IGraphicsLoadQueueCommand >();
  }
  const uint first = __atomic_load_n(&mFirst, __ATOMIC_ACQUIRE);
  rstl::single_ptr< IGraphicsLoadQueueCommand > command(mCommands[first]);
  mCommands[first] = nullptr;
  Drop();
  return command;
}

IGraphicsLoadQueueCommand* CGraphicsLoadQueue::TopCommand() {
  return IsEmpty() ? nullptr : mCommands[__atomic_load_n(&mFirst, __ATOMIC_ACQUIRE)];
}

void CGraphicsLoadQueue::PushCommand(rstl::single_ptr< IGraphicsLoadQueueCommand >&& command) {
  mCommands[__atomic_load_n(&mEnd, __ATOMIC_ACQUIRE)] = command.release();
  __atomic_store_n(&mEnd, (__atomic_load_n(&mEnd, __ATOMIC_ACQUIRE) + 1) & kMask, __ATOMIC_RELEASE);
}
