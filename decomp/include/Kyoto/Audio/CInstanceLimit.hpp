#pragma once

#include "types.h"

namespace NAxal {

// How many of a kind of sound may play at once. The voices of the sound share one.
class alignas(8) CInstanceLimit { // at 0x10 of its block with the count
public:
  inline explicit CInstanceLimit(int limit) : mLimit(limit), mCount(0) {}

  inline int GetLimit() const { return mLimit; } // 0 for as many as there are
  inline void ResetCount() { mCount = 0; }
  // False when there are enough already.
  inline bool AddInstance() {
    if (mLimit != 0 && mCount >= mLimit) {
      return false;
    }
    ++mCount;
    return true;
  }

private:
  int mLimit;
  int mCount;
};

} // namespace NAxal
