#pragma once

#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/red_black_tree.hpp"
#include "types.h"

// Some of an area's regions: bits for the area's own ones, numbers for the dynamic ones. The game inlines it; the names are guesses.
class CPFRegionIdSet {
public:
  typedef rstl::fixed_allocator< 1024, 32 > TAllocator;
  typedef rstl::red_black_tree< int, int, false, rstl::identity< int, true >, rstl::less< int >, TAllocator > TIds;

  inline CPFRegionIdSet() : mDynamicIds(TAllocator(mMemory)) { ClearBits(); }

  inline void Clear() {
    ClearBits();
    mDynamicIds.clear();
  }
  inline void Add(int id) {
    if (id >= 0) {
      mBits[id / 32] |= 1u << (id & 31);
    } else {
      mDynamicIds.insert(id);
    }
  }
  inline void Remove(int id) {
    if (id >= 0) {
      mBits[id / 32] &= ~(1u << (id & 31));
    } else {
      mDynamicIds.erase(id);
    }
  }
  inline bool Test(int id) const {
    if (id >= 0) {
      return (mBits[id / 32] >> (id & 31)) & 1;
    }
    return mDynamicIds.find(id) != mDynamicIds.end();
  }

private:
  inline void ClearBits() { __builtin_memset(mBits, 0, sizeof(mBits)); }

  uint mBits[256];
  TIds mDynamicIds;
  TAllocator::memory mMemory;
};
CHECK_SIZEOF(CPFRegionIdSet, 0xa430);

// The regions a search has yet to look at, the cheapest first.
class CPFRegionOpenList {
public:
  CPFRegionOpenList();

  void Clear();
  void Push(CPFRegion* region);
  CPFRegion* Pop(); // null when it is empty
  void Pop(CPFRegion* region);
  bool Test(CPFRegion* region);

private:
  inline void Unlink(CPFRegion* region);

  CPFRegionIdSet mIds;
  CPFRegion mRegion; // the ring's beginning and end
  CPFRegionData mRegionData;
};
CHECK_SIZEOF(CPFRegionOpenList, 0xa520);
