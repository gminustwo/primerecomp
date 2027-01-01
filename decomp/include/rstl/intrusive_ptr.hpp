#pragma once

#include "types.h"

namespace rstl {

// A shared object that counts its owners itself; Counter knows how.
template < typename T, typename Counter = T >
class intrusive_ptr {
public:
  inline intrusive_ptr() : mPtr(nullptr) {}
  inline intrusive_ptr(T* ptr) : mPtr(ptr) { add_ref(); }
  inline intrusive_ptr(const intrusive_ptr& other) : mPtr(other.mPtr) { add_ref(); }
  inline intrusive_ptr(intrusive_ptr&& other) {
    T* ptr = other.mPtr;
    other.mPtr = nullptr;
    mPtr = ptr;
  }
  inline ~intrusive_ptr() { drop(); }

  inline intrusive_ptr& operator=(const intrusive_ptr& other) {
    if (mPtr != other.mPtr) {
      drop();
      mPtr = other.mPtr;
      add_ref();
    }
    return *this;
  }

  // The name is a guess.
  inline void reset(T* ptr) {
    if (ptr != nullptr) {
      Counter::intrusive_add_ref(ptr);
    }
    drop();
    mPtr = ptr;
  }

  // The names of these two are guesses. Unlike reset, it keeps what it has already.
  inline void assign(T* ptr) {
    if (mPtr != ptr) {
      drop();
      mPtr = ptr;
      add_ref();
    }
  }
  inline void take(intrusive_ptr& other) {
    if (this != &other) {
      drop();
      T* ptr = other.mPtr;
      other.mPtr = nullptr;
      mPtr = ptr;
    }
  }

  inline T* get() const { return mPtr; }
  inline T* operator->() const { return mPtr; }
  inline T& operator*() const { return *mPtr; }

private:
  inline void add_ref() {
    if (mPtr != nullptr) {
      Counter::intrusive_add_ref(mPtr);
    }
  }
  inline void drop() {
    if (mPtr != nullptr) {
      Counter::intrusive_dec_ref(mPtr);
      mPtr = nullptr;
    }
  }

  T* mPtr;
};

} // namespace rstl
