#pragma once

#include "Kyoto/Threads/CSpinLock.hpp"
#include "rstl/construct.hpp"
#include "rstl/new.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

namespace rstl {
template < typename T >
class strong_ptr;
template < typename T >
class weak_ptr;

namespace detail {

// The counters behind a shared_ptr and its weak_ptrs. The functions' names are the game's.
class control_base {
public:
  inline control_base() : mLock(32), mWeakCount(1), mStrongCount(1) {}
  virtual ~control_base();
  virtual void destroy_data() = 0;

  control_base* AddWeakNode();
  control_base* AddStrongNode();
  // Null when the object is already gone.
  control_base* AddStrongNodeCheckNull() {
    mLock.Lock();
    control_base* result = nullptr;
    if (mStrongCount >= 1) {
      ++mStrongCount;
      ++mWeakCount;
      result = this;
    }
    mLock.Unlock();
    return result;
  }
  // Whether nobody needs the counters anymore. Always inlined, as the next two; the names are guesses.
  inline bool ReleaseWeakNode() {
    mLock.Lock();
    if (--mWeakCount == 0) {
      return true;
    }
    mLock.Unlock();
    return false;
  }

  // Whether the last strong one went; then it is still locked.
  inline bool ReleaseStrongNode() {
    mLock.Lock();
    if (--mStrongCount == 0) {
      return true;
    }
    mLock.Unlock();
    return false;
  }
  inline void Unlock() { mLock.Unlock(); }

private:
  CSpinLock mLock;
  int mWeakCount; // with the strong ones
  int mStrongCount;
};
CHECK_SIZEOF(control_base, 0x18);

class control_null : public control_base {
public:
  inline ~control_null() override {}
  void destroy_data() override;
};
extern control_null sNull; // what an empty one counts on

// With the object inside.
template < typename T >
class control_emplace : public control_base {
public:
  template < typename... Args >
  inline explicit control_emplace(Args&&... args) {
    mObject.emplace(rstl::forward< Args >(args)...);
  }
  ~control_emplace() override { mObject.clear(); }
  void destroy_data() override { mObject.clear(); }

  inline T* get_object() { return &*mObject; }

private:
  optional_object< T, false > mObject;
};

// For an object that was made before it.
template < typename T >
class control_default : public control_base {
public:
  inline explicit control_default(T* object) : mObject(object) {}
  ~control_default() override {}
  void destroy_data() override {
    delete mObject;
    mObject = nullptr;
  }

private:
  T* mObject;
};

// What strong_ptr and weak_ptr have in common.
template < typename T >
class shared_ptr_base {
public:
  void ReleaseControlInternal() {
    if (mControl->ReleaseWeakNode()) {
      delete mControl;
      mControl = nullptr;
    }
  }

protected:
  inline shared_ptr_base(control_base* control, T* ptr) : mControl(control), mPtr(ptr) {}

  control_base* mControl;
  T* mPtr;

  template < typename U >
  friend class rstl::strong_ptr;
  template < typename U >
  friend class rstl::weak_ptr;
};

} // namespace detail

// Shares the object: it goes with the last of these.
template < typename T >
class strong_ptr : public detail::shared_ptr_base< T > {
  typedef detail::shared_ptr_base< T > base;

public:
  inline strong_ptr() : base(detail::sNull.AddStrongNode(), nullptr) {}
  // Takes over the count that a new block has.
  inline strong_ptr(detail::control_base* control, T* ptr) : base(control, ptr) {}
  inline explicit strong_ptr(T* ptr) : base(NEW detail::control_default< T >(ptr), ptr) {}
  inline strong_ptr(const strong_ptr& other) : base(other.mControl->AddStrongNode(), other.mPtr) {}
  inline strong_ptr(strong_ptr&& other) : base(other.mControl, other.mPtr) { other.forget(); }
  template < typename U >
  inline strong_ptr(strong_ptr< U >&& other) : base(other.mControl, other.mPtr) {
    other.forget();
  }
  template < typename U >
  inline strong_ptr(const strong_ptr< U >& other) : base(other.mControl->AddStrongNode(), other.mPtr) {}
  // Empty when the object is already gone.
  inline explicit strong_ptr(const weak_ptr< T >& other)
  : base(other.mControl->AddStrongNodeCheckNull(), other.mPtr) {
    if (this->mControl == nullptr) {
      forget();
    }
  }
  ~strong_ptr() { ReleaseStrongInternal(); }

  inline strong_ptr& operator=(const strong_ptr& other) {
    if (this->mControl != other.mControl) {
      ReleaseStrongInternal();
      this->mControl = other.mControl->AddStrongNode();
      this->mPtr = other.mPtr;
    }
    return *this;
  }

  // One of the same type is copied, also when it is about to go (CCharRender::EnableModelIdx), others are moved.
  inline strong_ptr& operator=(strong_ptr&& other) { return *this = static_cast< const strong_ptr& >(other); }
  template < typename U >
  inline strong_ptr& operator=(strong_ptr< U >&& other) {
    if (this->mControl != other.mControl) {
      ReleaseStrongInternal();
      this->mControl = other.mControl;
      this->mPtr = other.mPtr;
      other.forget();
    }
    return *this;
  }

  // The game moves one of the same type in some places too. The name is a guess.
  inline strong_ptr& take(strong_ptr&& other) {
    if (this->mControl != other.mControl) {
      ReleaseStrongInternal();
      this->mControl = other.mControl;
      this->mPtr = other.mPtr;
      other.forget();
    }
    return *this;
  }

  void ReleaseStrongInternal() {
    if (this->mControl->ReleaseStrongNode()) {
      this->mPtr = nullptr;
      this->mControl->Unlock();
      this->mControl->destroy_data();
    }
    this->ReleaseControlInternal();
  }

  inline void reset() {
    ReleaseStrongInternal();
    forget();
  }

  inline T* get() const { return this->mPtr; }
  inline T* operator->() const { return this->mPtr; }
  inline T& operator*() const { return *this->mPtr; }

private:
  // Someone else has what it counted.
  inline void forget() {
    this->mControl = detail::sNull.AddStrongNode();
    this->mPtr = nullptr;
  }

  template < typename U >
  friend class strong_ptr;
};

// The object that strong_ptrs share, without owning it; enable_shared_from_this holds one.
template < typename T >
class weak_ptr : public detail::shared_ptr_base< T > {
  typedef detail::shared_ptr_base< T > base;

public:
  inline weak_ptr() : base(detail::sNull.AddWeakNode(), nullptr) {}
  inline weak_ptr(const strong_ptr< T >& other) : base(other.mControl->AddWeakNode(), other.mPtr) {}
  inline weak_ptr(const weak_ptr& other) : base(other.mControl->AddWeakNode(), other.mPtr) {}
  inline weak_ptr(weak_ptr&& other) : base(other.mControl, other.mPtr) { other.mControl = detail::sNull.AddWeakNode(); other.mPtr = nullptr; }
  inline ~weak_ptr() { this->ReleaseControlInternal(); }

  inline weak_ptr& operator=(const strong_ptr< T >& other) {
    if (this->mControl != other.mControl) {
      this->ReleaseControlInternal();
      this->mControl = other.mControl->AddWeakNode();
      this->mPtr = other.mPtr;
    }
    return *this;
  }

  inline weak_ptr& operator=(const weak_ptr& other) {
    if (this->mControl != other.mControl) {
      this->ReleaseControlInternal();
      this->mControl = other.mControl->AddWeakNode();
      this->mPtr = other.mPtr;
    }
    return *this;
  }
  inline weak_ptr& operator=(weak_ptr&& other) {
    if (this->mControl != other.mControl) {
      this->ReleaseControlInternal();
      this->mControl = other.mControl;
      this->mPtr = other.mPtr;
      other.mControl = detail::sNull.AddWeakNode();
      other.mPtr = nullptr;
    }
    return *this;
  }

  // The names are guesses.
  inline strong_ptr< T > lock() const { return strong_ptr< T >(*this); }
  inline void reset() {
    this->ReleaseControlInternal();
    this->mControl = detail::sNull.AddWeakNode();
    this->mPtr = nullptr;
  }
};

// The name is a guess.
template < typename T, typename U, typename... Args >
inline strong_ptr< T > make_strong(Args&&... args) {
  detail::control_emplace< U >* block = NEW detail::control_emplace< U >(rstl::forward< Args >(args)...);
  return strong_ptr< T >(block, block->get_object());
}

} // namespace rstl
