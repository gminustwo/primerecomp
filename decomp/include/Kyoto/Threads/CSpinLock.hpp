#pragma once

#include "types.h"

class CSpinLock {
public:
  CSpinLock(int spins);
  ~CSpinLock();

  bool TryLock();
  void Unlock();
  static void PauseLock();
  static void YieldLock();
  static void SleepLock();

  // Always inlined; the name is a guess.
  inline void Lock() {
    for (int i = 0; !TryLock(); ++i) {
      if (mSpins == 0) {
        if (uint(i) >> 4 >= 625) {
          YieldLock();
        }
      } else if (i < mSpins >> 2) {
        // just try again
      } else if (i < mSpins >> 1) {
        PauseLock();
      } else if (i < mSpins) {
        YieldLock();
      } else {
        SleepLock();
      }
    }
  }

private:
  int mSpins; // tries before the thread gives way
  int mLocked;
};
CHECK_SIZEOF(CSpinLock, 0x8);
