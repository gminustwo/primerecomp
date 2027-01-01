#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "types.h"

// Hands out ids: each has a place in a table and tells how often the place was taken. The names of the fields are guesses.
template < typename TId, uint N >
class CValueVersionIdManagerProxy {
public:
  CValueVersionIdManagerProxy() : mLock(32) {
    __builtin_memset(static_cast< void* >(mVersions), 0, sizeof(mVersions) + sizeof(mNext) + sizeof(mFirst));
    mLast = N - 1;
    for (ulong i = 0; i < mLast; ++i) {
      mNext[i] = uint(i + 1);
    }
    mNext[mLast] = N;
  }

  TId AllocateValueVersionId();
  void DeallocateValueVersionId(TId id);
  // The same place with a new version. Only for an id in use: otherwise the result has all bits set.
  TId IncrementUniqueIdVersion(TId id);

private:
  inline bool InUse(uint i) const { return mNext[i] == N && mLast != i; }

  CSpinLock mLock;
  ushort mVersions[N];
  uint mNext[N]; // the free places in a row. N: in use, or the last
  uint mFirst;
  uint mLast;
};

template < typename TId, uint N >
TId CValueVersionIdManagerProxy< TId, N >::AllocateValueVersionId() {
  mLock.Lock();
  uint place = mFirst;
  mFirst = mNext[place];
  mNext[place] = N;
  if (place == mLast) {
    mLast = N;
  }
  TId id(place | uint(++mVersions[place]) << 16);
  mLock.Unlock();
  return id;
}

template < typename TId, uint N >
void CValueVersionIdManagerProxy< TId, N >::DeallocateValueVersionId(TId id) {
  mLock.Lock();
  uint place = id.Value();
  if (InUse(place)) {
    if (mFirst == N) {
      mFirst = place;
    }
    if (mLast != N) {
      mNext[mLast] = place;
    }
    mLast = place;
  }
  mLock.Unlock();
}

template < typename TId, uint N >
TId CValueVersionIdManagerProxy< TId, N >::IncrementUniqueIdVersion(TId id) {
  mLock.Lock();
  uint place = id.Value();
  uint result = ~0u;
  if (InUse(place)) {
    uint version = id.Version() + 1u;
    mVersions[place] = ushort(version);
    result = place | version << 16;
  }
  mLock.Unlock();
  return TId(result);
}
