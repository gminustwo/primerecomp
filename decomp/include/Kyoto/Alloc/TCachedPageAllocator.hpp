#pragma once

#include "Kyoto/Threads/CMutex.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Keeps the pages it gets back for the next who needs one, on any thread. The names of the fields are guesses.
template < typename Alloc >
class TCachedPageAllocator : private Alloc {
public:
  explicit TCachedPageAllocator(ulong pageSize) : mMutex(CMutex::kR_No), mPageSize(pageSize) {}
  ~TCachedPageAllocator() {
    for (uchar* page : mPages) {
      Alloc::deallocate(page);
    }
    mPages.clear();
  }

  // All pages have the same size, whatever is asked for.
  template < typename T >
  void allocate(T*& out, ulong count) {
    mMutex.Lock();
    if (mPages.empty()) {
      T* page;
      Alloc::allocate(page, mPageSize);
      Store(page);
    }
    out = mPages.back();
    mPages.pop_back();
    mMutex.Unlock();
  }
  template < typename T >
  void deallocate(T* page) {
    mMutex.Lock();
    Store(page);
    mMutex.Unlock();
  }

private:
  inline void Store(uchar* page) {
    rstl::reserve_by_doubling(mPages, ulong(long(mPages.size()) + 1), 1);
    mPages.push_back(page);
  }

  CMutex mMutex;
  rstl::vector< uchar*, Alloc > mPages;
  ulong mPageSize;
};

// Lets others get their pages from one. The name is a guess.
template < typename Alloc >
class TCachedPageAllocatorReference {
public:
  inline TCachedPageAllocatorReference(TCachedPageAllocator< Alloc >& pages) : mPages(&pages) {}

  template < typename T >
  inline void allocate(T*& out, ulong count) {
    mPages->allocate(out, count);
  }
  template < typename T >
  inline void deallocate(T* page) {
    mPages->deallocate(page);
  }

private:
  TCachedPageAllocator< Alloc >* mPages;
};
