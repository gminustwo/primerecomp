#pragma once

#include "rstl/construct.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

namespace rstl {

// The one who made the object has an ncrc_ptr ("not const"), the others get it as its base. The
// older games have the two as well; that this one derives is from there.
template < typename T >
class ncrc_ptr : public rc_ptr< T > {
  typedef rc_ptr< T > base;

public:
  inline ncrc_ptr() {}
  inline explicit ncrc_ptr(T* ptr) : base(ptr) {}
  inline ncrc_ptr(T* ptr, rc_ptr_private::rc_ptr_control_block_base* control) : base(ptr, control) {}
  inline ncrc_ptr(const ncrc_ptr& other) : base(other) {}
  inline ncrc_ptr(ncrc_ptr&& other) : base(rstl::move(static_cast< base& >(other))) {}
  template < typename U >
  inline ncrc_ptr(const ncrc_ptr< U >& other) : base(static_cast< const rc_ptr< U >& >(other)) {}
  template < typename U >
  inline ncrc_ptr(ncrc_ptr< U >&& other)
  : base(rstl::move(static_cast< rc_ptr< U >& >(other))) {}
  inline explicit ncrc_ptr(const base& other) : base(other) {}
  // Another view of what other points to, on the same count.
  template < typename U >
  inline ncrc_ptr(const ncrc_ptr< U >& other, T* ptr)
  : base(static_cast< const rc_ptr< U >& >(other), ptr) {}

  inline ncrc_ptr& operator=(const ncrc_ptr& other) {
    base::operator=(other);
    return *this;
  }
  inline ncrc_ptr& operator=(ncrc_ptr&& other) {
    base::operator=(rstl::move(static_cast< base& >(other)));
    return *this;
  }
  inline T* operator->() const { return this->mPtr; }
};

template < typename T, typename... Args >
ncrc_ptr< T > make_ncrc_ptr(Args&&... args) {
  auto* block =
      NEW rc_ptr_private::rc_ptr_emplace_control_block< T >(1, rstl::forward< Args >(args)...);
  return ncrc_ptr< T >(block->get_object(), block);
}

// The name is a guess.
template < typename T, typename... Args >
inline rc_ptr< T > make_rc_ptr(Args&&... args) {
  auto* block =
      NEW rc_ptr_private::rc_ptr_emplace_control_block< T >(1, rstl::forward< Args >(args)...);
  return rc_ptr< T >(block->get_object(), block);
}

template < typename T, typename Alloc, typename... Args >
ncrc_ptr< T > allocate_ncrc_ptr(const Alloc& alloc, Args&&... args) {
  typedef rc_ptr_private::rc_ptr_allocator_control_block< T, Alloc > block_type;
  Alloc own(alloc);
  block_type* block;
  own.allocate(block, 1);
  ::new (static_cast< void* >(block))
      block_type(1, rstl::move(own), rstl::forward< Args >(args)...);
  return ncrc_ptr< T >(block->get_object(), block);
}

} // namespace rstl
