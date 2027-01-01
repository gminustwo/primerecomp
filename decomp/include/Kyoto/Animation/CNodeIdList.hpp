#pragma once

#include "types.h"

// The ids of an animation graph's nodes. Their count and the room for them are in the memory before them.
class CNodeIdList {
public:
  inline CNodeIdList() : mIds(nullptr) {}
  ~CNodeIdList();
  CNodeIdList& operator=(int* ids); // now owns them

  // Without any memory yet this makes room, but the count stays 0.
  void resize(int count);
  void reserve(int capacity);
  int* release();

  // The game inlines these; the names are guesses.
  inline int* data() const { return mIds; }
  inline int size() const { return mIds != nullptr ? mIds[kCount] : 0; }
  inline void clear() {
    if (mIds != nullptr) {
      mIds[kCount] = 0;
    }
  }
  inline void push_back(int id) {
    if (mIds == nullptr) {
      reserve(4);
    } else if (mIds[kCount] >= mIds[kCapacity]) {
      reserve(mIds[kCount] + 1);
    }
    const int count = mIds[kCount];
    mIds[count] = id;
    mIds[kCount] = count + 1;
  }

private:
  enum { kCount = -2, kCapacity = -1 };

  int* mIds;
};
