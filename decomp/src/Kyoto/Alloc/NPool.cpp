#include "Kyoto/Alloc/NPool.hpp"

#include "Kyoto/Threads/CThread.hpp"

namespace NPool {

bool try_lock(volatile uint* lock) { return __atomic_exchange_n(lock, 1u, __ATOMIC_ACQ_REL) == 0; }

int try_lock_set(int n, int* order, volatile uint* locks) {
  for (int i = 0; i < n; ++i) {
    const int idx = order[i];
    if (try_lock(&locks[idx])) {
      return idx;
    }
  }
  return -1;
}

void unlock(volatile uint* lock) { __atomic_exchange_n(lock, 0u, __ATOMIC_ACQ_REL); }

int count_avail(int n, const int* counts) {
  int result = 0;
  for (int i = 0; i < n; ++i) {
    if (counts[i] != 0) {
      ++result;
    }
  }
  return result;
}

int sort_largest(int n, int* order, const volatile int* counts) {
  int result = 0;
  for (int i = 0; i < n; ++i) {
    const int count = counts[i];
    if (count == 0) {
      continue;
    }
    int at = result;
    while (at > 0 && count > counts[order[at - 1]]) {
      order[at] = order[at - 1];
      --at;
    }
    order[at] = i;
    ++result;
  }
  return result;
}

void sort_smallest(int n, int* order, const volatile int* counts) {
  order[0] = 0;
  for (int i = 1; i < n; ++i) {
    const int count = counts[i];
    int at = i;
    while (at > 0 && count < counts[order[at - 1]]) {
      order[at] = order[at - 1];
      --at;
    }
    order[at] = i;
  }
}

int try_lock_by_largest_spin_if_avail(int n, int* order, const volatile int* counts,
                                      volatile uint* locks, int spins) {
  do {
    const int avail = sort_largest(n, order, counts);
    if (avail == 0) {
      return -1;
    }
    const int idx = try_lock_set(avail, order, locks);
    if (idx >= 0) {
      if (counts[idx] > 0) {
        return idx;
      }
      unlock(&locks[idx]);
    }
  } while (--spins > 0);
  return -1;
}

int lock_smallest_no_fail(int n, int* order, const volatile int* counts, volatile uint* locks,
                          int spins) {
  while (true) {
    int left = spins;
    do {
      sort_smallest(n, order, counts);
      const int idx = try_lock_set(n, order, locks);
      if (idx >= 0) {
        return idx;
      }
    } while (--left > 0);
    CThread::YieldCurrentThread();
  }
}

} // namespace NPool
