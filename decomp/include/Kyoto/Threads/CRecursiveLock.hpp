#pragma once

#include "Kyoto/Threads/CSemaphore.hpp"
#include "Kyoto/Threads/CThreadId.hpp"
#include "types.h"

// A mutex that only asks the system for help when two threads want it at once.
class CRecursiveLock {
public:
  CRecursiveLock();
  ~CRecursiveLock();

  void Lock();
  void Unlock();

private:
  int mWanted; // how often it is held and waited for
  int mDepth;  // how often its owner has it
  CThreadId mOwner;
  CSemaphore mSemaphore;
};
CHECK_SIZEOF(CRecursiveLock, 0x38);
