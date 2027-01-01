#include "Kyoto/CHandleIndexer.hpp"

CHandleIndexer::CHandleIndexer(uint count) : mUsed(count, false) {}

CHandleIndexer::~CHandleIndexer() {}

uint CHandleIndexer::Alloc() {
  const uint count = uint(mUsed.size());
  for (uint i = 0; i < count; ++i) {
    if (!mUsed[i]) {
      mUsed.set(i, true);
      return i;
    }
  }
  mUsed.resize(ulong(count == 0 ? 4 : count * 2), false);
  mUsed.set(count, true);
  return count;
}

void CHandleIndexer::ForceAlloc(uint handle) {
  if (mUsed.size() <= handle) {
    mUsed.resize(ulong(handle + 1), false);
  }
  mUsed.set(handle, true);
}

void CHandleIndexer::Free(uint handle) {
  if (handle < mUsed.size()) {
    mUsed.set(handle, false);
  }
}
