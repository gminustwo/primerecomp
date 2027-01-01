#pragma once

#include "types.h"

namespace rstl {

// The allocator of a container, which derives from it. What the flag says is a guess: that it is empty.
template < typename Alloc, bool Empty >
class allocator_container : public Alloc {
public:
  allocator_container() = default;
  inline allocator_container(const Alloc& alloc) : Alloc(alloc) {}

  template < typename T >
  inline void __allocator_allocate(T*& out, ulong count) {
    this->allocate(out, count);
  }
  template < typename T >
  inline void __allocator_deallocate(T* ptr) {
    this->deallocate(ptr);
  }
};

} // namespace rstl
