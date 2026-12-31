#include "Kyoto/Threads/CSpinLock.hpp"

#include "Kyoto/Threads/CThread.hpp"

CSpinLock::CSpinLock(int spins) : mSpins(spins), mLocked(0) {}

CSpinLock::~CSpinLock() {}

bool CSpinLock::TryLock() {
  int free = 0;
  return __atomic_compare_exchange_n(&mLocked, &free, 1, true, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE);
}

void CSpinLock::Unlock() { __atomic_store_n(&mLocked, 0, __ATOMIC_RELEASE); }

void CSpinLock::PauseLock() { CThread::PauseCurrentThread(); }

void CSpinLock::YieldLock() { CThread::YieldCurrentThread(); }

void CSpinLock::SleepLock() { CThread::SleepCurrentThread(1); }
