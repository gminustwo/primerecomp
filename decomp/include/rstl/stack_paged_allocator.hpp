#pragma once

#include "types.h"

namespace rstl {

// Hands out memory from pages, one after the other. Nothing is given back on its own: all of it goes with the
// allocator. The first word of a page points to the one before.
template < typename Alloc, ulong Align >
class stack_paged_allocator : private Alloc {
public:
  explicit stack_paged_allocator(ulong pageSize, const Alloc& alloc = Alloc())
  : Alloc(alloc), mPage(nullptr), mPageSize(pageSize), mOffset(pageSize) {}
  ~stack_paged_allocator() { deallocate_all_pages(); }

  void deallocate_all_pages() {
    for (uchar* page = mPage; page != nullptr;) {
      uchar* const old = page;
      page = *reinterpret_cast< uchar** >(page);
      Alloc::deallocate(old);
    }
    mPage = nullptr;
    mOffset = mPageSize;
  }

  // Starts over, with pages of that size.
  inline void reset(ulong pageSize) {
    deallocate_all_pages();
    mPageSize = pageSize;
    mOffset = pageSize;
  }

  template < typename T >
  inline void allocate(T*& out, ulong count) {
    out = static_cast< T* >(allocate_bytes(count * sizeof(T)));
  }

private:
  // Pages get bigger for what doesn't fit into one, and stay so.
  inline void* allocate_bytes(ulong size) {
    if (size == 0) {
      return nullptr;
    }
    if (mPageSize < mOffset + size + (Align - 1)) {
      const ulong needed = size + (2 * Align - 1);
      if (mPageSize < needed) {
        mPageSize = needed;
      }
      uchar* page;
      Alloc::allocate(page, mPageSize);
      if (page == nullptr) {
        return nullptr;
      }
      *reinterpret_cast< uchar** >(page) = mPage;
      mPage = page;
      mOffset = Align;
    }
    uchar* const result =
        reinterpret_cast< uchar* >((reinterpret_cast< ulong >(mPage) + mOffset + (Align - 1)) & ~(Align - 1));
    mOffset = ulong(result - mPage) + size;
    return result;
  }

  uchar* mPage;
  ulong mPageSize;
  ulong mOffset;
};

} // namespace rstl
