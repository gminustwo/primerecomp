#include "Kyoto/Threads/CRecursiveLock.hpp"

#include "Kyoto/Threads/CThread.hpp"

CRecursiveLock::CRecursiveLock() : mWanted(0), mDepth(0), mSemaphore(0) {}

CRecursiveLock::~CRecursiveLock() {}

void CRecursiveLock::Lock() {
  const CThreadId id = CThread::GetCurrentThreadId();
  if (__atomic_add_fetch(&mWanted, 1, __ATOMIC_ACQ_REL) > 1 && !(id == mOwner)) {
    mSemaphore.Lock();
  }
  mOwner = id;
  ++mDepth;
}

void CRecursiveLock::Unlock() {
  if (--mDepth != 0) {
    __atomic_sub_fetch(&mWanted, 1, __ATOMIC_ACQ_REL);
    return;
  }
  mOwner = CThreadId();
  if (__atomic_sub_fetch(&mWanted, 1, __ATOMIC_ACQ_REL) > 0) {
    mSemaphore.Unlock();
  }
}
