#pragma once

#include "types.h"

// The small pools' locks. Work is spread over a few bins, each with a lock and a count of what it
// holds: taking prefers full bins, giving back prefers empty ones.
namespace NPool {

bool try_lock(volatile uint* lock);
int try_lock_set(int n, int* order, volatile uint* locks); // which one it got, or -1
void unlock(volatile uint* lock);
int count_avail(int n, const int* counts);
int sort_largest(int n, int* order, const volatile int* counts); // how many aren't empty
void sort_smallest(int n, int* order, const volatile int* counts);
int try_lock_by_largest_spin_if_avail(int n, int* order, const volatile int* counts,
                                      volatile uint* locks, int spins);
int lock_smallest_no_fail(int n, int* order, const volatile int* counts, volatile uint* locks,
                          int spins);

template < int N >
struct SLockSet {
  SLockSet() : mCounts(), mLocks() {
    for (int i = 0; i < N; ++i) {
      mCounts[i] = 0;
      mLocks[i] = 0;
    }
  }

  bool TryLockIdx(int idx) { return try_lock(&mLocks[idx]); }
  void Unlock(int idx) { unlock(&mLocks[idx]); }
  int TryLockByLargestSpinIfAvail(int spins) {
    int order[N];
    return try_lock_by_largest_spin_if_avail(N, order, mCounts, mLocks, spins);
  }
  int LockSmallestNoFail(int spins) {
    int order[N];
    return lock_smallest_no_fail(N, order, mCounts, mLocks, spins);
  }

  volatile int mCounts[N];
  volatile uint mLocks[N];
};

} // namespace NPool
