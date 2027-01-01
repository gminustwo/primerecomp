#pragma once

#include "types.h"

namespace rstl {

// Copying one hands the object over, so the flag changes in const ones too.
template < typename T >
class auto_ptr {
public:
  inline auto_ptr() : mOwns(false), mPtr(nullptr) {}
  inline explicit auto_ptr(T* ptr) : mOwns(ptr != nullptr), mPtr(ptr) {}
  inline auto_ptr(T* ptr, bool owns) : mOwns(owns), mPtr(ptr) {}
  inline auto_ptr(const auto_ptr& other) : mOwns(other.mOwns), mPtr(other.mPtr) {
    other.mOwns = false;
  }
  ~auto_ptr() {
    if (mOwns) {
      delete mPtr;
    }
  }
  inline auto_ptr& operator=(const auto_ptr& other) {
    if (this != &other) {
      if (mOwns) {
        delete mPtr;
      }
      mOwns = other.mOwns;
      mPtr = other.mPtr;
      other.mOwns = false;
    }
    return *this;
  }

  inline T* get() const { return mPtr; }
  inline T* operator->() const { return mPtr; }
  inline T& operator*() const { return *mPtr; }
  inline bool owns() const { return mOwns; }
  inline T* release() const {
    mOwns = false;
    return mPtr;
  }

private:
  mutable bool mOwns;
  T* mPtr;
};
CHECK_SIZEOF(auto_ptr< int >, 0x10);

} // namespace rstl
