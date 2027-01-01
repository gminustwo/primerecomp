#pragma once

#include "rstl/vector.hpp"
#include "types.h"

// Hands out the numbers of a range.
class CGraphicsHandleIndexer_NVN {
public:
  static const uint kInvalidId = ~0u;

  inline CGraphicsHandleIndexer_NVN() : mFirst(0), mCount(0), mWord(0), mNumTaken(0) {}
  CGraphicsHandleIndexer_NVN(uint first, uint count);

  uint AllocId(); // kInvalidId when all are taken
  void FreeId(uint id);
  bool IsAllocated(uint id) const;

  inline uint GetFirst() const { return mFirst; }
  inline uint GetCount() const { return mCount; }
  inline uint GetNumTaken() const { return mNumTaken; }

private:
  uint mFirst;
  uint mCount;
  uint mWord; // the last one that had a free number
  rstl::vector< uint > mTaken;
  uint mNumTaken;
};
CHECK_SIZEOF(CGraphicsHandleIndexer_NVN, 0x28);
