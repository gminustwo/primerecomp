#pragma once

#include "Collision/CCollisionInfoMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// The collisions of one update; those there is no room for are dropped.
class CCollisionInfoListMP1 {
public:
  inline CCollisionInfoListMP1() {}

  inline int GetCount() const { return mInfos.size(); }
  inline const CCollisionInfoMP1& GetItem(int i) const { return mInfos[i]; }
  inline CCollisionInfoMP1& Item(int i) { return mInfos[i]; }
  inline void Add(const CCollisionInfoMP1& info) {
    if (mInfos.size() != mInfos.capacity()) {
      mInfos.push_back(info);
    }
  }
  inline bool IsFull() const { return mInfos.size() == mInfos.capacity(); }
  inline void Clear() { mInfos.clear(); }

private:
  rstl::reserved_vector< CCollisionInfoMP1, 32 > mInfos;
};
CHECK_SIZEOF(CCollisionInfoListMP1, 0xc08);
