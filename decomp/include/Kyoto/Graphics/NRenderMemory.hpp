#pragma once

#include "rstl/reference_allocator.hpp"
#include "rstl/stack_paged_allocator.hpp"
#include "types.h"

// The memory for what is only needed while a picture is made: 32 pages of 64 KB, and the usual heap when they are used
// up or too small.
namespace NRenderMemory {

void initialize();
void shutdown();

void* alloc_page();
void free_page(void* page);
bool owns_page(void* page);
void* alloc_mem(ulong size);
void free_mem(void* ptr);
ulong max_size();

class render_paged_allocator {
public:
  template < typename T >
  static inline void allocate(T*& out, ulong count) {
    out = static_cast< T* >(alloc_mem(count * sizeof(T)));
  }
  template < typename T >
  static inline void deallocate(T* ptr) {
    free_mem(ptr);
  }
};

// The names are guesses.
typedef rstl::stack_paged_allocator< render_paged_allocator, 8 > TAllocator;
typedef rstl::reference_allocator< TAllocator > TReferenceAllocator;
CHECK_SIZEOF(TAllocator, 0x18);
CHECK_SIZEOF(TReferenceAllocator, 0x8);

} // namespace NRenderMemory
