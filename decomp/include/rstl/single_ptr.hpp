#pragma once

#include "types.h"

namespace rstl {
namespace single_ptr_details {
struct default_traits {
  template < typename T >
  void delete_ptr(T* ptr) const {
    delete ptr;
  }
};
} // namespace single_ptr_details

// For objects in memory that goes all at once: they are destroyed, but not freed.
struct no_delete_single_threaded_sp_traits {
  template < typename T >
  void delete_ptr(T* ptr) const {
    ptr->~T();
  }
};

// One owner, deleted with it.
template < typename T, typename Traits = single_ptr_details::default_traits >
class single_ptr {
public:
  inline single_ptr() : mPtr(nullptr) {}
  inline explicit single_ptr(T* ptr) : mPtr(ptr) {}
  inline single_ptr(single_ptr&& other) : mPtr(other.release()) {}
  inline ~single_ptr() { reset(); }

  inline single_ptr& operator=(single_ptr&& other) {
    reset(other.release());
    return *this;
  }
  inline single_ptr& operator=(T* ptr) {
    reset(ptr);
    return *this;
  }

  inline void reset(T* ptr = nullptr) {
    T* old = mPtr;
    if (old == ptr) {
      return;
    }
    mPtr = ptr;
    if (old != nullptr) {
      Traits().delete_ptr(old);
    }
  }
  inline T* release() {
    T* ptr = mPtr;
    mPtr = nullptr;
    return ptr;
  }
  inline T* get() const { return mPtr; }
  inline T* operator->() const { return mPtr; }
  inline T& operator*() const { return *mPtr; }

private:
  single_ptr(const single_ptr&) = delete;
  single_ptr& operator=(const single_ptr&) = delete;

  T* mPtr;
};

} // namespace rstl
